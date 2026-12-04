#include "Game.h"
#include "../../Camera/StageCamera.h"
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
		//壊した数で決まった怒りの倍率で落下ダメージが変わる
		bossFall_.BeginDrop(floors_, *player_, *boss_, *camera_, anger_.GetDamageRate());
		phase_ = bossFall_.GetPhase();
	}

	//ボスが下の層に着いたらハートを少し回復して、ボスを置き直してプレイヤーが尻もちをつく所を決める
	void Game::OnArrivedBelow()
	{
		health_.Heal(PlayerConfig::kDescentHeal);
		health_.ClearInvincible();
		const Floor& floor = floors_.GetCurrent();
		const Vector3 bossPosition = SpawnPlanner::FindBossPosition(floor, boss_->GetPosition());
		battle_.Reset();
		boss_->SetActive(true);
		boss_->Place(floor, bossPosition);
		bossFall_.SetPlayerLanding(SpawnPlanner::FindPlayerPosition(floor, bossPosition));
	}

	//ボスが起き上がりきったら次の戦闘へ。倒しきったらボスのやられ演出からクリアへ
	void Game::FinishBossFall()
	{
		if (boss_->IsDefeated())
		{
			boss_->SetActive(false);
			isCleared_ = true;
			bossDefeat_.Start(bossFall_.GetBossFeet(), *player_, floors_);
			bossFall_.HideBoss();
			return;
		}
		StartBattle();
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
		const bool canDefeat = phase_ == GamePhase::Battle && !isCleared_ && !isGameOver_ && !transition_.IsBusy();
		if (!canDefeat)
		{
			ImGui::Text("戦闘中だけ押せるよ");
		}
		else if (ImGui::Button("今すぐボスを撃破"))
		{
			//ボスを止めて隠し、プレイヤーを今いる床に立たせて、やられ演出を始める
			boss_->Stop();
			boss_->SetActive(false);
			bossFall_.HideBoss();
			LandPlayer();
			isCleared_ = true;
			bossDefeat_.Start(boss_->GetPosition(), *player_, floors_);
		}
		ImGui::End();
#endif
	}
}
