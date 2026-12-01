#include "Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/PlayerConfig.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include "SpawnPlanner.h"
#include "StuckCheck.h"
#include "../../Config/FloorConfig.h"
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
		//[アイテム] アイテムは一旦使わないのでコメントアウト
		// //ボスが落ち始めたら置いてあるアイテムを消して持っているものは持ち越す
		// if (result.isDropStarted)
		// {
			// items_.ClearFieldItem();
		// }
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
		FailFall();
	}

	//ボスが下の層へ落ち始める
	void Game::BeginBossDrop()
	{
		//ボスを止める
		boss_->Stop();
		//[アイテム] 置いてあるアイテムを消して持っているものは持ち越すのでコメントアウト
		// items_.ClearFieldItem();
		//壊した数で決まった怒りの倍率で落下ダメージが変わる
		bossFall_.BeginDrop(floors_, *player_, *boss_, *camera_, anger_.GetDamageRate());
		phase_ = bossFall_.GetPhase();
	}

	//ボスが下の層に着いたらハートを少し回復して、ボスを置き直してプレイヤーが尻もちをつく所を決める
	void Game::OnArrivedBelow()
	{
		//[アイテム] 新しい層でアイテムがまた出るようにするのでコメントアウト
		// items_.ResetForNewLayer();
		health_.Heal(PlayerConfig::kDescentHeal);
		health_.ClearInvincible();
		const Floor& floor = floors_.GetCurrent();
		const Vector3 bossPosition = SpawnPlanner::FindBossPosition(floor, boss_->GetPosition());
		battle_.Reset();
		boss_->SetActive(true);
		boss_->Place(floor, bossPosition);
		bossFall_.SetPlayerLanding(SpawnPlanner::FindPlayerPosition(floor, bossPosition));
	}

	//ボスが起き上がりきったらクリアか次の戦闘へ
	void Game::FinishBossFall()
	{
		if (boss_->IsDefeated())
		{
			boss_->SetActive(false);
			isCleared_ = true;
			clearPose_.Start(*camera_, *player_);
			return;
		}
		StartBattle();
	}
}
