#include "BossFallFlow.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossFallConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/LayerFloors.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>

using namespace RyoEngine;

//BossFallFlowのうち、プレイヤーがばねで飛んで足元を崩しながら追いかけ、ボスが起き上がるまでの段階と、使う計算
namespace App
{
	//水平な向きをパーツのボスの向きの度数にする
	float BossFallFlow::ToYawDeg(const Vector3& direction)
	{
		return std::atan2(direction.x, direction.z) * (180.0f / std::numbers::pi_v<float>);
	}

	//ボスが落ちる前に立っていた層で、層を進めたあとは上の層
	Floor* BossFallFlow::GetTopFloor(LayerFloors& floors) const
	{
		if (isAdvanced_)
		{
			return floors.GetUpper();
		}
		return &floors.GetCurrent();
	}

	//ボスが落ちる前に立っていた層のタイルを透かす
	void BossFallFlow::SetTopFade(LayerFloors& floors, float alpha) const
	{
		Floor* top = GetTopFloor(floors);
		if (top != nullptr)
		{
			top->SetFade(alpha);
		}
	}

	//ためてから飛んでいく間に、プレイヤーへ寄る映し方へ近づける
	void BossFallFlow::FocusPlayer(float deltaTime, const Vector3& feet, StageCamera& camera)
	{
		if (!isPlayerZoomStarted_)
		{
			isPlayerZoomStarted_ = true;
			playerZoomTimer_ = 0.0f;
			camera_.Cut(camera);
		}
		playerZoomTimer_ += deltaTime;
		const Vector3 focus = feet + Vector3{ 0.0f, BossFallConfig::kDiveFocusHeight, 0.0f };
		camera_.Focus(camera, focus, BossFallConfig::kDiveZoomOrthoSize, playerZoomTimer_ / BossFallConfig::kSpringFocusTime);
	}

	//上の層の床を全部、飛び立った足場から1マス離れるごとに遅らせて崩す予定にする
	//前から崩す予定だった床も、それより遅くならないように合わせ直し、着地までに割れきるようにする
	void BossFallFlow::CollapseTop(LayerFloors& floors, const Vector3& takeoff) const
	{
		Floor* top = GetTopFloor(floors);
		if (top == nullptr)
		{
			return;
		}
		const float cellSize = std::max(top->GetTileSizeX(), 0.001f);
		for (int32_t z = 0; z < top->GetDepth(); ++z)
		{
			for (int32_t x = 0; x < top->GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (!top->IsSolid(cell))
				{
					continue;
				}
				const Vector3 center = top->GetCellCenter(cell);
				const float steps = std::hypot(center.x - takeoff.x, center.z - takeoff.z) / cellSize;
				const float delay = std::min(steps * BossFallConfig::kTopCollapseStep, BossFallConfig::kTopCollapseMax);
				if (top->ScheduleCollapse(cell, delay))
				{
					continue;
				}
				const FloorTile& tile = top->GetTile(cell);
				if (!tile.isIsolated && tile.remaining > delay)
				{
					top->SyncCollapse(cell, delay);
				}
			}
		}
	}

	//足場ごとぐっと沈んでボヨン！と飛び立ったら上の層を足元から崩し、くるくる回りながら下の層の着地点へ尻もちで着く。その間カメラはプレイヤーへ寄ってついていく
	void BossFallFlow::UpdateDive(float deltaTime, LayerFloors& floors, Player& player, const Boss& boss, StageCamera& camera, GameDirection& direction)
	{
		const PlayerSpring::Event event = spring_.Update(deltaTime, player);
		Floor* top = GetTopFloor(floors);

		//ボヨン！と足場がはねて、そこから上の層がガラガラ崩れ始める
		if (event == PlayerSpring::Event::Launched)
		{
			if (top != nullptr)
			{
				const Cell takeoff = top->GetCellAt(spring_.GetTakeoff());
				if (top->Contains(takeoff))
				{
					top->Jiggle(takeoff, BossFallConfig::kSpringJiggle);
				}
			}
			direction.Shake(BossFallConfig::kSpringShake);
			CollapseTop(floors, spring_.GetTakeoff());
			RyoEngine::Audio::PlaySE(SoundConfig::kTileFall, SoundConfig::kSeVolume);
		}

		//上の層の床が崩れて落ちていくのを進める
		if (top != nullptr)
		{
			top->Tick(deltaTime);
		}
		FocusPlayer(deltaTime, spring_.GetPosition(), camera);
		if (event != PlayerSpring::Event::Landed)
		{
			return;
		}

		//どすんと尻もちをついて、ボスの方を向く
		player.SetFacingDirection(boss.GetPosition() - playerLanding_);
		Floor& lower = floors.GetCurrent();
		lower.Jiggle(lower.GetCellAt(playerLanding_), BossFallConfig::kLandJiggle);
		player.PlayLandingParticles();
		direction.Shake(BossFallConfig::kLandShake);
		SetTopFade(floors, BossFallConfig::kTileFadeAlpha);
		SetStage(Stage::Land);
	}

	//寄ったまま尻もちを少し見せて、消えた上の層をもう描かないようにしてから、ボスの起き上がりへ
	//見せている間も上の層の崩れを進めて、割れている途中のまま止まらないようにする
	void BossFallFlow::UpdateLand(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera)
	{
		Floor* top = GetTopFloor(floors);
		if (top != nullptr)
		{
			top->Tick(deltaTime);
		}
		const Vector3 focus = player.GetPosition() + Vector3{ 0.0f, BossFallConfig::kDiveFocusHeight, 0.0f };
		camera_.Focus(camera, focus, BossFallConfig::kDiveZoomOrthoSize, 1.0f);
		if (stageTimer_ < BossFallConfig::kLandPause)
		{
			return;
		}
		floors.ReleaseUpper();
		camera_.Cut(camera);
		SetStage(Stage::GetUp);
	}

	//ボスが起き上がりながらカメラが下の層のいつもの映し方へ戻り、倒しきったら倒れたまま
	void BossFallFlow::UpdateGetUp(LayerFloors& floors, Boss& boss, StageCamera& camera, Result& result)
	{
		//落下のダメージが入ったあとで、起き上がるか倒れたままか決める
		if (!isGetUpDecided_)
		{
			isGetUpDecided_ = true;
			isBossStaysDown_ = boss.IsDefeated() || boss.GetPhaseController().GetPhase().isSeated;
			if (!isBossStaysDown_)
			{
				//起き上がったあとの待機と同じく、プレイヤーの方を向いて起き上がる
				show_.BeginGetUp(ToYawDeg(playerLanding_ - boss.GetPosition()));
			}
		}
		camera_.Normal(camera, floors.GetCurrent().GetHeight(), stageTimer_ / BossFallConfig::kReturnTime);

		//起き上がりきったらいつものボスに戻す
		if (!isBossStaysDown_ && !isBossRevealed_ && show_.IsGetUpFinished())
		{
			isBossRevealed_ = true;
			boss.SetFade(1.0f);
			show_.Hide();
		}
		const bool isBossDone = isBossStaysDown_ || isBossRevealed_;
		//プレイヤーが尻もちから立ち上がるのも待つ
		if (stageTimer_ < BossFallConfig::kReturnTime || !isBossDone || spring_.IsActive())
		{
			return;
		}
		camera_.Finish(camera, floors.GetCurrent().GetHeight());
		RestoreTime();
		result.isFinished = true;
		phase_ = GamePhase::Battle;
	}
}
