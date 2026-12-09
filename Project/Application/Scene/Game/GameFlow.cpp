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
	//1層目のいつもの所に見えないボスを置き、プレイヤーを空から落としてチュートリアルを始める
	void Game::StartOpening()
	{
		floors_.Start(0);
		floors_.EnsureBelow();
		const Floor& floor = floors_.GetCurrent();
		camera_->SetFloorHeight(floor.GetHeight());
		battle_.Reset();
		health_.ClearInvincible();
		const Vector3 spawn = LayerFloors::GetSpawnPosition(floor, LayerConfig::kBossSpawnX, LayerConfig::kBossSpawnZ);
		boss_->Place(floor, SpawnPlanner::FindBossPosition(floor, spawn));
		boss_->SetActive(false);
		tutorial_.Begin(*player_, floor, *camera_, opening_.GetTalk());
		anger_.Reset();
		phase_ = GamePhase::Opening;
	}

	//チュートリアルを進め、終わったらボスを登場させ、登場しきったらプレイヤーの方を向いたゲームのボスを出してボス戦を始める
	void Game::UpdateOpening(float deltaTime)
	{
		if (tutorial_.IsActive())
		{
			if (tutorial_.Update(deltaTime, floors_.GetCurrent(), *player_, action_, *camera_, direction_, uiCommand_))
			{
				BeginEntrance();
			}
			return;
		}
		if (!opening_.Update(deltaTime, floors_.GetCurrent(), *player_, *camera_, direction_))
		{
			return;
		}
		boss_->SetActive(true);
		boss_->Face(player_->GetPosition() - boss_->GetPosition());
		StartBattle();
		//登場の会話で怒ったまま戦闘を始め、湯気をプシューと吐いてだんだん収める
		steam_.StartCooldown();
	}

	//プレイヤーがボスの降りるマスかそのとなりにいたら、ボスから離れた所へどかしてからボスを登場させる
	void Game::BeginEntrance()
	{
		const Floor& floor = floors_.GetCurrent();
		const Vector3 bossPosition = boss_->GetPosition();
		Vector3 landing = player_->GetPosition();
		const Cell playerCell = floor.GetCellAt(landing);
		const Cell bossCell = floor.GetCellAt(bossPosition);
		const bool isNear = std::abs(playerCell.x - bossCell.x) <= 1 && std::abs(playerCell.z - bossCell.z) <= 1;
		if (isNear)
		{
			landing = SpawnPlanner::FindPlayerPosition(floor, bossPosition);
		}
		const Vector3 toPlayer = landing - bossPosition;
		const float yawDeg = std::atan2(toPlayer.x, toPlayer.z) * (180.0f / std::numbers::pi_v<float>);
		opening_.Begin(*player_, landing, bossPosition, yawDeg);
	}

	//登場かやられのムービーで使っている遠近法のカメラで、使っていなければnullptr
	const Camera* Game::GetMovieCamera() const
	{
		const Camera* perspective = opening_.GetPerspective();
		if (perspective == nullptr)
		{
			perspective = bossDefeat_.GetPerspective();
		}
		return perspective;
	}

	//空と雲を今のカメラに合わせる。登場の遠近法のカメラの間は空だけそのカメラに合わせる
	void Game::UpdateSky()
	{
		const Camera* perspective = GetMovieCamera();
		if (perspective != nullptr)
		{
			sky_.UpdatePerspective(*perspective);
			return;
		}
		sky_.Update(*camera_);
		clouds_.Update(*camera_);
	}

	//空と、登場の遠近法のカメラでなければ雲を描く。雲はいつものカメラから見た所に置いてあるので
	void Game::DrawSky()
	{
		sky_.Draw();
		if (opening_.GetPerspective() == nullptr && bossDefeat_.GetPerspective() == nullptr)
		{
			clouds_.Draw();
		}
	}

	//穴に落ちて下の層へ行く流れを進めて、ボスが降りてきたら少し無敵で再開
	void Game::UpdatePlayerFall(float deltaTime)
	{
		const bool isResumed = playerFall_.Update(deltaTime, floors_, *player_, *boss_, *camera_, direction_);
		//HPがなくなる落ち方は、尻もちをついた瞬間にダメージを入れ、少し見せてからやられ演出へ
		if (playerFall_.ConsumeFatalLanding())
		{
			health_.Damage(PlayerConfig::kFallDamage);
		}
		if (playerFall_.IsFatalDone())
		{
			isSitDefeat_ = true;
			Defeat();
			return;
		}
		if (!isResumed)
		{
			return;
		}
		camera_->ResetShot();
		battle_.Reset();
		health_.StartInvincible();
		StartBattle();
	}
}
