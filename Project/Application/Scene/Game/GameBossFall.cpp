#include "Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossFallConfig.h"
#include "../../Config/PlayerConfig.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include "SpawnPlanner.h"
#include "StuckCheck.h"
#include "../../Config/FloorConfig.h"
#include "TimeLimitTable.h"
#include <algorithm>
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
	void Game::BeginStuckFall()
	{
		LandPlayer();
		boss_->Stop();
		Floor& floor = floors_.GetCurrent();
		const Cell playerCell = GetPlayerCell();
		std::vector<Cell> region;
		StuckCheck::CollectRegion(floor, playerCell, false, region);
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
		//揺れている間はプレイヤーの頭の上に「まずい…どこにもいけない…！」を出す
		stuckTalk_.Show();
	}

	//島を揺らして、時間が来たら穴にしてプレイヤーごと落とす
	void Game::UpdateStuckFall(float deltaTime)
	{
		Floor& floor = floors_.GetCurrent();
		stuckTimer_ -= deltaTime;
		if (stuckTimer_ > 0.0f)
		{
			floor.Shake(FloorConfig::kEscapeDelay - stuckTimer_, FloorConfig::kShakeDistance, FloorConfig::kShakeFrequency);
			return;
		}
		floor.Release();
		//落ち始めたらひとりごとをはじけさせて消す
		stuckTalk_.Burst();
		//時間切れで落ちるときはハートを減らさない
		const bool hasDamage = !isTimeUpFall_;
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
		bossFall_.SetPlayerLanding(SpawnPlanner::FindPlayerPosition(floor, bossPosition, avoidPerimeter), avoidPerimeter);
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

	//中央の尻もち姿勢を残し、プレイヤーだけが動けるようにする
	void Game::BeginSeatedBoss(bool keepFallPose)
	{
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
			bossFall_.SetSeatedBowed(true);
		}
	}

	void Game::UpdateSeatedBoss(float deltaTime)
	{
		if (boss_->IsDefeated())
		{
			BeginBossDefeat(boss_->GetPosition());
			return;
		}

		Floor& floor = floors_.GetCurrent();
		const Cell bossCell = floor.GetCellAt(boss_->GetPosition());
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
		ImGui::End();
#endif
	}
}
