#include "Game.h"
#include "../../Config/BossConfig.h"
#include "../../Config/LayerConfig.h"
#include "SpawnPlanner.h"
#include "../../Camera/StageCamera.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

//Gameのうちゲームの始まりと穴に落ちたときの流れ
namespace App
{
	//1層目のいつもの所に見えないボスを置き、その反対の手前へプレイヤーを雲の上から落とし始めて、ボスの登場を用意する
	void Game::StartOpening()
	{
		floors_.Start(0);
		floors_.EnsureBelow();
		const Floor& floor = floors_.GetCurrent();
		camera_->SetFloorHeight(floor.GetHeight());
		battle_.Reset();
		health_.ClearInvincible();
		const Vector3 spawn = LayerFloors::GetSpawnPosition(floor, LayerConfig::kBossSpawnX, LayerConfig::kBossSpawnZ);
		const Vector3 bossPosition = SpawnPlanner::FindBossPosition(floor, spawn);
		const Vector3 landing = SpawnPlanner::FindPlayerPosition(floor, bossPosition);
		boss_->Place(floor, bossPosition);
		boss_->SetActive(false);
		player_->Place(landing);
		const Vector3 toPlayer = landing - bossPosition;
		const float yawDeg = std::atan2(toPlayer.x, toPlayer.z) * (180.0f / std::numbers::pi_v<float>);
		opening_.Begin(*player_, landing, bossPosition, yawDeg, *camera_);
		anger_.Reset();
		phase_ = GamePhase::Opening;
	}

	//ボスが登場しきったら、プレイヤーの方を向いたゲームのボスを出してボス戦を始める
	void Game::UpdateOpening(float deltaTime)
	{
		if (!opening_.Update(deltaTime, floors_.GetCurrent(), *player_, *camera_, direction_))
		{
			return;
		}
		boss_->SetActive(true);
		boss_->Face(player_->GetPosition() - boss_->GetPosition());
		StartBattle();
	}

	//穴に落ちて下の層へ行く流れを進めて、ボスが降りてきたら少し無敵で再開
	void Game::UpdatePlayerFall(float deltaTime)
	{
		if (!playerFall_.Update(deltaTime, floors_, *player_, *boss_, *camera_, direction_))
		{
			return;
		}
		camera_->ResetShot();
		battle_.Reset();
		health_.StartInvincible();
		StartBattle();
	}
}
