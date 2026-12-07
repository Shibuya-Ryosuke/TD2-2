#include "BossFallFlow.h"
#include "../../Config/DirectionConfig.h"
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

//BossFallFlowのうち、プレイヤーがボスを追いかけて穴へ飛びこみ、ボスが起き上がるまでの段階と、使う計算
namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return clamped * clamped * (3.0f - 2.0f * clamped);
		}
	}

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

	//プレイヤーへ寄る映し方へ、ためる間から飛びこむまでで近づける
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
		camera_.Focus(camera, focus, BossFallConfig::kDiveZoomOrthoSize, playerZoomTimer_ / (BossFallConfig::kCrouchTime + BossFallConfig::kDiveHopTime));
	}

	//引いた映し方のまま着地点の真上まで進み、ためる間にプレイヤーへ寄り始め、ためきったら飛びこむか足元をハンマーで壊し始める
	void BossFallFlow::UpdateHop(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera)
	{
		const bool isReady = hop_.Update(deltaTime, player);
		if (hop_.IsCrouching() || isReady)
		{
			FocusPlayer(deltaTime, player.GetPosition(), camera);
		}
		else
		{
			camera_.Wide(camera, upperHeight_, lowerHeight_, 1.0f);
		}
		if (!isReady)
		{
			return;
		}
		if (!isSmash_)
		{
			BeginDive(floors, player);
			return;
		}

		//足元をハンマーで壊して、当たった瞬間に穴になるようにする
		Floor* top = GetTopFloor(floors);
		if (top != nullptr)
		{
			top->ScheduleCollapse(smashCell_, DirectionConfig::kSwingImpactDelay);
		}
		player.StartSwing();
		smashHoleTimer_ = -1.0f;
		SetStage(Stage::Smash);
	}

	//上の層の崩れる時間を進めて、足元に穴があいたら少し待って落ちる
	void BossFallFlow::UpdateSmash(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera)
	{
		FocusPlayer(deltaTime, player.GetPosition(), camera);
		Floor* top = GetTopFloor(floors);
		if (top == nullptr)
		{
			BeginDive(floors, player);
			return;
		}
		top->Tick(deltaTime);
		if (smashHoleTimer_ < 0.0f && !top->IsSolid(smashCell_))
		{
			smashHoleTimer_ = 0.0f;
		}
		if (smashHoleTimer_ < 0.0f)
		{
			return;
		}
		smashHoleTimer_ += deltaTime;
		if (smashHoleTimer_ >= BossFallConfig::kSmashHoleWait)
		{
			BeginDive(floors, player);
		}
	}

	//着地点を飛びこむ穴の真下にそろえて、今の足元から穴の上へ飛んでまっすぐ落ち始める
	void BossFallFlow::BeginDive(LayerFloors& floors, Player& player)
	{
		const Floor& lower = floors.GetCurrent();
		const Cell below = lower.GetCellAt(diveHole_);
		if (lower.IsSolid(below) && below != lower.GetCellAt(bossLanding_) &&
			(!avoidPerimeterLanding_ || !lower.IsPerimeter(below)))
		{
			playerLanding_ = lower.GetCellCenter(below);
		}
		dive_.Begin(player.GetPosition(), diveHole_, playerLanding_, player);
		SetStage(Stage::Dive);
	}

	//えいっと飛びこむ間にカメラがプレイヤーへ寄って上の層のタイルが透けて消えていき、寄ったまま下の層の着地点まで落ちる
	void BossFallFlow::UpdateDive(float deltaTime, LayerFloors& floors, Player& player, const Boss& boss, StageCamera& camera, GameDirection& direction)
	{
		const bool isLanded = dive_.Update(deltaTime, player);
		//ハンマーで壊したタイルが落ちていくのを進める
		Floor* top = GetTopFloor(floors);
		if (isSmash_ && top != nullptr)
		{
			top->Tick(deltaTime);
		}
		FocusPlayer(deltaTime, dive_.GetPosition(), camera);
		SetTopFade(floors, 1.0f + (BossFallConfig::kTileFadeAlpha - 1.0f) * Smooth(stageTimer_ / BossFallConfig::kDiveFadeTime));
		if (!isLanded)
		{
			return;
		}

		//足からきれいに着地して、ボスの方を向く
		player.Place(playerLanding_);
		player.SetFacingDirection(boss.GetPosition() - playerLanding_);
		Floor& lower = floors.GetCurrent();
		lower.Jiggle(lower.GetCellAt(playerLanding_), BossFallConfig::kLandJiggle);
		player.PlayLandingParticles();
		direction.Shake(BossFallConfig::kLandShake);
		SetTopFade(floors, BossFallConfig::kTileFadeAlpha);
		SetStage(Stage::Land);
	}

	//寄ったまま着地を少し見せて、消えた上の層をもう描かないようにしてから、ボスの起き上がりへ
	void BossFallFlow::UpdateLand(LayerFloors& floors, Player& player, StageCamera& camera)
	{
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
				show_.BeginGetUp(ToYawDeg(boss.GetForward()));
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
		if (stageTimer_ < BossFallConfig::kReturnTime || !isBossDone)
		{
			return;
		}
		camera_.Finish(camera, floors.GetCurrent().GetHeight());
		RestoreTime();
		result.isFinished = true;
		phase_ = GamePhase::Battle;
	}
}
