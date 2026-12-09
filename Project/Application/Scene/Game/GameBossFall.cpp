#include "Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossFallConfig.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/PlayerConfig.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include "SpawnPlanner.h"
#include "StuckCheck.h"
#include "../../Config/FloorConfig.h"
#include "TimeLimitTable.h"
#include "../Clear/RankingTable.h"
#include <algorithm>
#include <cmath>
#include <imgui.h>
#include <vector>

using namespace RyoEngine;

//Gameのうちボスが下の層へ落ちていく流れと、詰んだプレイヤーの島が落ちる流れ
namespace App
{
	//ボスを落とす流れを進める
	void Game::UpdateBossFall(float deltaTime)
	{
		const BossFallFlow::Result result = bossFall_.Update(deltaTime, floors_, *player_, *boss_, *camera_, direction_);
		//落下ダメージの瞬間に、コーティングがカキーンと光ってかけらを散らす
		if (result.bossDamage > 0)
		{
			OnFallKakiin(boss_->GetPhaseController().GetIndex());
		}
		DamageBoss(result.bossDamage);
		phase_ = bossFall_.GetPhase();
		if (result.isArrived)
		{
			OnArrivedBelow();
		}
		if (result.isFinished)
		{
			FinishBossFall();
		}
	}

	//詰んだらプレイヤーの島を切り離して揺らし始め、ボスも同じ島にいるならプレイヤーの足元だけにする
	void Game::BeginStuckFall(StuckTalk::Line line)
	{
		LandPlayer();
		boss_->Stop();
		Floor& floor = floors_.GetCurrent();
		const Cell playerCell = GetPlayerCell();
		//外周に突起が出ている形態は、詰みの判定と同じく突起のマスを足場にしないで、プレイヤーの島を集める
		std::vector<Cell> perimeterCells;
		if (boss_->GetPhaseController().GetPhase().hasPerimeterSpikes)
		{
			for (const Cell& cell : boss_->GetFloorSpikes().GetBlockingCells())
			{
				if (floor.IsPerimeter(cell))
				{
					perimeterCells.push_back(cell);
				}
			}
		}
		std::vector<Cell> region;
		StuckCheck::CollectRegion(floor, playerCell, false, region, perimeterCells);
		for (const Cell& cell : region)
		{
			if (cell == floor.GetCellAt(boss_->GetPosition()))
			{
				region = { playerCell };
				break;
			}
		}
		floor.IsolateRegion(region);
		stuckTimer_ = FloorConfig::kEscapeDelay;
		phase_ = GamePhase::StuckShake;

		//ボスはプレイヤーのそばに居座らないように、切り離した島とプレイヤーのまわりをよけた、いちばん近い足場へ跳びのく
		std::vector<Cell> avoid = region;
		const int32_t keep = DirectionConfig::kStuckBossKeepAway;
		for (int32_t dz = -keep; dz <= keep; ++dz)
		{
			for (int32_t dx = -keep; dx <= keep; ++dx)
			{
				avoid.push_back(playerCell + Cell{ dx, dz });
			}
		}
		const bool avoidPerimeter = boss_->GetPhaseController().GetPhase().hasPerimeterSpikes;
		stuckBossFrom_ = boss_->GetPosition();
		stuckBossTo_ = SpawnPlanner::FindStandAvoiding(floor, stuckBossFrom_, avoid, avoidPerimeter);
		stuckBossHopTimer_ = -1.0f;
		if (floor.GetCellAt(stuckBossTo_) != floor.GetCellAt(stuckBossFrom_))
		{
			stuckBossHopTimer_ = 0.0f;
		}
		//揺れている間は詰みの理由に合うセリフを出す
		stuckTalk_.Show(line);
	}

	//島を揺らして、時間が来たら穴にしてプレイヤーごと落とす
	void Game::UpdateStuckFall(float deltaTime)
	{
		Floor& floor = floors_.GetCurrent();
		//ボスは山なりに跳びのいて、着いたら足場をぽよんと揺らす
		if (stuckBossHopTimer_ >= 0.0f)
		{
			stuckBossHopTimer_ += deltaTime;
			const float t = std::clamp(stuckBossHopTimer_ / DirectionConfig::kStuckBossHopTime, 0.0f, 1.0f);
			Vector3 position = stuckBossFrom_ + (stuckBossTo_ - stuckBossFrom_) * t;
			position.y += 4.0f * DirectionConfig::kStuckBossHopHeight * t * (1.0f - t);
			boss_->SetPosition(position);
			if (t >= 1.0f)
			{
				boss_->SetPosition(stuckBossTo_);
				floor.Jiggle(floor.GetCellAt(stuckBossTo_), DirectionConfig::kJiggleBossPower);
				stuckBossHopTimer_ = -1.0f;
			}
		}
		stuckTimer_ -= deltaTime;
		if (stuckTimer_ > 0.0f)
		{
			floor.Shake(FloorConfig::kEscapeDelay - stuckTimer_, FloorConfig::kShakeDistance, FloorConfig::kShakeFrequency);
			return;
		}
		floor.Release();
		//落ち始めたらひとりごとをはじけさせて消す
		stuckTalk_.Burst();
		//時間切れで落ちるときだけハートを減らし、詰んで落ちるときは減らさない。HPが1なら尻もちでやられる
		const bool hasDamage = isTimeUpFall_;
		if (isTimeUpFall_)
		{
			bossTalk_.HideNow();
		}
		isTimeUpFall_ = false;
		FailFall(hasDamage);
	}

	//層ごとの制限時間を進める。時間切れになったらtrue
	bool Game::UpdateTimeLimit(float deltaTime)
	{
		//層が変わったら、その層の秒数で最初から数える
		const int32_t layer = floors_.GetLayer();
		if (layer != timerLayer_)
		{
			timerLayer_ = layer;
			timeLimit_ = TimeLimitTable::GetSeconds(layer);
			timeLeft_ = timeLimit_;
		}
		//制限時間のない層は数えない
		if (timeLimit_ <= 0.0f)
		{
			return false;
		}
		timeLeft_ = std::max(0.0f, timeLeft_ - deltaTime);
		return timeLeft_ <= 0.0f;
	}

	//時間切れなのでその層の床を全部揺らし始める
	void Game::BeginTimeUpFall()
	{
		boss_->Stop();
		LandPlayer();
		Floor& floor = floors_.GetCurrent();
		//残っている床のマスを全部集めて切り離す
		std::vector<Cell> region;
		for (size_t i = 0; i < floor.GetTileCount(); ++i)
		{
			const Cell cell = floor.ToCell(i);
			if (floor.IsSolid(cell))
			{
				region.push_back(cell);
			}
		}
		floor.IsolateRegion(region);
		//詰んだときと同じ揺れから落ちる流れを使う
		stuckTimer_ = FloorConfig::kEscapeDelay;
		isTimeUpFall_ = true;
		bossTalk_.ShowTimeUp();
		//同じ層に戻ってきたときにまた数え直せるように、数えている層を忘れる
		timerLayer_ = -100;
		phase_ = GamePhase::StuckShake;
	}

	//ボスが下の層へ落ち始める
	void Game::BeginBossDrop()
	{
		//ボスを止める
		boss_->Stop();
		//落ち始めたときの残り時間を使い、怒りの倍率をかけた落下ダメージに足す
		const int32_t timeDamageBonus = TimeLimitTable::GetFallDamageBonus(timeLeft_, timeLimit_);
		bossFall_.BeginDrop(floors_, *player_, *boss_, *camera_, anger_.GetDamageRate(), timeDamageBonus);
		phase_ = bossFall_.GetPhase();
	}

	//ボスが下の層に着いたらハートを少し回復して、ボスを置き直してプレイヤーが尻もちをつく所を決める
	void Game::OnArrivedBelow()
	{
		health_.Heal(PlayerConfig::kDescentHeal);
		health_.ClearInvincible();
		const Floor& floor = floors_.GetCurrent();
		const BossPhaseData& bossPhase = boss_->GetPhaseController().GetPhase();
		const Vector3 bossPosition = bossPhase.isSeated ? bossFall_.GetBossFeet() : SpawnPlanner::FindBossPosition(floor, boss_->GetPosition());
		battle_.Reset();
		boss_->SetActive(true);
		boss_->Place(floor, bossPosition);
		const bool avoidPerimeter = bossPhase.hasPerimeterSpikes;
		Vector3 playerLanding = SpawnPlanner::FindPlayerPosition(floor, bossPosition, avoidPerimeter);
		//座りこむ形態では、ボスがまん中へ歩く道とまん中のマスをよけてプレイヤーを着地させる
		if (bossPhase.isSeated)
		{
			playerLanding = SpawnPlanner::FindStandAvoiding(floor, playerLanding, GetSeatPath(bossPosition), avoidPerimeter);
		}
		bossFall_.SetPlayerLanding(playerLanding, avoidPerimeter);
	}

	//ボスが起き上がりきったら次の戦闘へ。倒しきったらボスのやられ演出からクリアへ
	void Game::FinishBossFall()
	{
		if (boss_->IsDefeated())
		{
			BeginBossDefeat(bossFall_.GetBossFeet());
		}
		else if (boss_->GetPhaseController().GetPhase().isSeated)
		{
			BeginSeatedBoss(true);
		}
		else
		{
			StartBattle();
		}
	}

	//ボスが中央に座りこんだら、プレイヤーが攻撃できるようにする
	void Game::BeginSeatedBoss(bool keepFallPose)
	{
		if (phase_ == GamePhase::BokobokoTalk)
		{
			EndBokobokoTalk();
		}
		//座りこむ層はボスを倒す層なので、エディタで途中から試すときもお城にする
		floors_.SetFinalLayer(floors_.GetLayer());
		Floor& floor = floors_.GetCurrent();
		if (!keepFallPose)
		{
			//途中の層から試すときも、中央まで行ける足場を用意する
			floor.Reset();
			const Vector3 center = floor.GetCellCenter({ floor.GetWidth() / 2, floor.GetDepth() / 2 });
			boss_->Place(floor, center);
			bossFall_.BeginSeated(center, *camera_);
			Vector3 stand = SpawnPlanner::FindNearestStand(floor, player_->GetPosition());
			if (floor.GetCellAt(stand) == floor.GetCellAt(center))
			{
				stand = SpawnPlanner::FindPlayerPosition(floor, center);
			}
			player_->Land(stand);
			player_->SetFacingDirection(center - stand);
		}
		boss_->Stop();
		boss_->SetActive(false);
		player_->SetBlockedCells({ floor.GetCellAt(boss_->GetPosition()) });
		anger_.Reset();
		beatShow_.ResetHits();
		phase_ = GamePhase::SeatedBoss;
		//コーティングが残っていれば、タコ殴りの前にパリーンと剥がす
		if (coat_.IsCoated())
		{
			BeginCoatBreak();
		}
		else
		{
			StartSeatWalk();
		}
	}

	//床のまん中の足元
	Vector3 Game::GetSeatCenter() const
	{
		const Floor& floor = floors_.GetCurrent();
		return floor.GetCellCenter({ floor.GetWidth() / 2, floor.GetDepth() / 2 });
	}

	//fromから床のまん中まで歩くときに通るマス
	std::vector<Cell> Game::GetSeatPath(const Vector3& from) const
	{
		const Floor& floor = floors_.GetCurrent();
		const Vector3 center = GetSeatCenter();
		std::vector<Cell> path{};
		const int32_t steps = 24;
		for (int32_t i = 0; i <= steps; ++i)
		{
			const float t = static_cast<float>(i) / static_cast<float>(steps);
			const Cell cell = floor.GetCellAt(from + (center - from) * t);
			if (std::find(path.begin(), path.end(), cell) == path.end())
			{
				path.push_back(cell);
			}
		}
		return path;
	}

	//落ちた所がまん中でなければ、ぜぇぜぇまん中へ歩かせてから座りこませる。まん中ならそのままうなだれる
	void Game::StartSeatWalk()
	{
		const Vector3 feet = bossFall_.GetBossFeet();
		const Vector3 center = GetSeatCenter();
		const float dx = center.x - feet.x;
		const float dz = center.z - feet.z;
		if (dx * dx + dz * dz < BossFallConfig::kTrudgeMinDistance * BossFallConfig::kTrudgeMinDistance)
		{
			bossFall_.SetSeatedBowed(true);
			BeginBokobokoTalk();
			return;
		}
		//1マスごとにゆっくり時間をかけて、遠いほど長くつらそうに歩く
		using namespace BossFallConfig;
		const float tiles = std::sqrt(dx * dx + dz * dz) / floors_.GetCurrent().GetTileSizeX();
		const float walkTime = std::clamp(tiles * kTrudgeSecondsPerTile, kTrudgeMinWalkTime, kTrudgeMaxWalkTime);
		bossFall_.WalkSeated(center, walkTime);
	}

	void Game::UpdateSeatedBoss(float deltaTime)
	{
		if (boss_->IsDefeated())
		{
			BeginBossDefeat(boss_->GetPosition());
			return;
		}

		//ボスが中央まで歩く間はプレイヤーの操作を止め、着いたときだけセリフを出す
		if (bossFall_.IsSeatedWalking())
		{
			bossFall_.UpdateSeated(deltaTime, *camera_);
			boss_->SetPosition(bossFall_.GetBossFeet());
			if (!bossFall_.IsSeatedWalking())
			{
				BeginBokobokoTalk();
			}
			return;
		}

		Floor& floor = floors_.GetCurrent();
		boss_->SetPosition(bossFall_.GetBossFeet());
		const Cell bossCell = floor.GetCellAt(boss_->GetPosition());
		player_->SetBlockedCells({ bossCell });
		uiCommand_ = GameInput::ReadCommand();
		action_.ApplyLook(uiCommand_, *player_);
		if (action_.Apply(uiCommand_, *player_, floor, GetScaleTime(), &bossCell))
		{
			FailFall();
			return;
		}
		if (action_.WasBossHit())
		{
			const int32_t damage = std::min(boss_->GetHp(), boss_->GetPhaseController().GetPhase().hammerDamage);
			DamageBoss(damage);
			bossFall_.HitSeated(damage);
			//倒しきった1発はスローのフィニッシュ、それまではドパッとはじけさせる
			if (boss_->IsDefeated())
			{
				BeginBeatFinish();
				return;
			}
			OnSeatedHit();
		}
		bossFall_.UpdateSeated(deltaTime, *camera_);
	}

	//座りこんだパーツのボスから、撃破演出のボスに切り替える
	void Game::BeginBossDefeat(const Vector3& feet)
	{
		boss_->Stop();
		boss_->SetActive(false);
		LandPlayer();
		//やられ演出が始まったらクリアタイムを止めて、クリアシーンへ預ける
		RankingTable::SetLastTime(RankingTable::ToTime(clearTime_));
		isCleared_ = true;
		//座りこんだパーツのボスがいれば、その向きのままやられを見せる
		float yawDeg = boss_->GetShownYawDeg();
		if (bossFall_.IsBossShown())
		{
			yawDeg = bossFall_.GetBossYawDeg();
		}
		bossDefeat_.Start(feet, yawDeg, *player_, floors_);
		bossFall_.HideBoss();
		//叩いたときの数字とかけらと粒を残さずに、やられ演出へ入る
		bossFall_.ClearDamage();
		coatChips_.Clear();
		pops_.Clear();
	}

	//演出の始まりで、跳んでいる途中ならその行き先に、そうでなければ今のマスの床の上に向きはそのままで立たせる
	void Game::LandPlayer()
	{
		const Floor& floor = floors_.GetCurrent();
		Vector3 stand = player_->GetPosition();
		if (player_->IsJumping() && floor.IsSolid(player_->GetJumpDestination()))
		{
			stand = floor.GetCellCenter(player_->GetJumpDestination());
		}
		stand.y = floor.GetHeight();
		player_->Land(stand);
	}

	//押したらすぐボスのやられ演出を始めるエディタ。戦闘中だけ押せる
	void Game::DrawDefeatEditor()
	{
#ifdef NRELEASE
		if (!ImGui::Begin("ボスのやられ演出"))
		{
			ImGui::End();
			return;
		}
		const bool canDefeat = (phase_ == GamePhase::Battle || phase_ == GamePhase::SeatedBoss) &&
			!isCleared_ && !isGameOver_ && !transition_.IsBusy();
		if (!canDefeat)
		{
			ImGui::Text("戦闘中だけ押せるよ");
		}
		else if (ImGui::Button("今すぐボスを撃破"))
		{
			BeginBossDefeat(boss_->GetPosition());
		}
		//測っているクリアタイムと、ランキングを空にするボタン
		ImGui::Separator();
		const int32_t time = RankingTable::ToTime(clearTime_);
		ImGui::Text("クリアタイム %d,%02d,%02d", time / 6000, time / 100 % 60, time % 100);
		if (IsCountingClearTime())
		{
			ImGui::Text("数えているよ");
		}
		else
		{
			ImGui::Text("止まっているよ");
		}
		ImGui::Text("ランキングの記録 %d件", static_cast<int32_t>(RankingTable::GetTimes().size()));
		if (ImGui::Button("ランキングを全部消す"))
		{
			RankingTable::ClearAll();
		}
		ImGui::End();
#endif
	}

	//会話のあとの、操作できる戦闘の間だけ数える。チュートリアルと、ボスの形態変化や落下、穴に落ちる、フィニッシュなどの演出の間は数えない
	bool Game::IsCountingClearTime() const
	{
		const bool isPlayable = phase_ == GamePhase::Battle || phase_ == GamePhase::SeatedBoss;
		return isPlayable && !isCleared_ && !isGameOver_ && !floors_.IsTutorial();
	}
}
