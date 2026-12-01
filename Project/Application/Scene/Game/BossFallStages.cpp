#include "BossFallFlow.h"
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

	//穴のとなりにある立てるマスのうちfromにいちばん近いものと、そのとなりの穴のマスのまん中を探す
	bool BossFallFlow::FindDiveEdge(const Floor& floor, const Vector3& from, Vector3& edge, Vector3& hole)
	{
		const std::array<Cell, 4> directions = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };
		float best = std::numeric_limits<float>::infinity();
		bool isFound = false;
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (!floor.IsSolid(cell))
				{
					continue;
				}
				for (const Cell& direction : directions)
				{
					const Cell next = cell + direction;
					if (!floor.Contains(next) || floor.IsSolid(next))
					{
						continue;
					}
					const Vector3 center = floor.GetCellCenter(cell);
					const float distance = std::hypot(center.x - from.x, center.z - from.z);
					if (distance < best)
					{
						best = distance;
						isFound = true;
						edge = center;
						hole = floor.GetCellCenter(next);
					}
				}
			}
		}
		return isFound;
	}

	//ボスが落ちた穴の上下左右の立てるマスのうち、fromにいちばん近いものを探す
	bool BossFallFlow::FindChaseEdge(const Floor& floor, const Vector3& from, const Cell& bossHole, Vector3& edge, Vector3& hole)
	{
		if (!floor.Contains(bossHole) || floor.IsSolid(bossHole))
		{
			return false;
		}
		const std::array<Cell, 4> directions = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };
		float best = std::numeric_limits<float>::infinity();
		bool isFound = false;
		for (const Cell& direction : directions)
		{
			const Cell cell = bossHole + direction;
			if (!floor.IsSolid(cell))
			{
				continue;
			}
			const Vector3 center = floor.GetCellCenter(cell);
			const float distance = std::hypot(center.x - from.x, center.z - from.z);
			if (distance < best)
			{
				best = distance;
				isFound = true;
				edge = center;
			}
		}
		hole = floor.GetCellCenter(bossHole);
		return isFound;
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

	//引いた映し方のままボスを追いかけて穴のふちまで進み、ためる間にプレイヤーへ寄り始め、ためきったら飛びこむ
	void BossFallFlow::UpdateHop(float deltaTime, Player& player, StageCamera& camera)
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
		dive_.Begin(player.GetPosition(), diveHole_, playerLanding_, player);
		SetStage(Stage::Dive);
	}

	//えいっと飛びこむ間にカメラがプレイヤーへ寄って上の層のタイルが透けて消えていき、寄ったまま下の層の着地点まで落ちる
	void BossFallFlow::UpdateDive(float deltaTime, LayerFloors& floors, Player& player, const Boss& boss, StageCamera& camera, GameDirection& direction)
	{
		const bool isLanded = dive_.Update(deltaTime, player);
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
			isBossStaysDown_ = boss.IsDefeated();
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
