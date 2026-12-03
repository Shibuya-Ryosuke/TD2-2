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
