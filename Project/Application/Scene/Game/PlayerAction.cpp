#include "PlayerAction.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/FloorConfig.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include "../../Stage/Grid/GridDirection.h"

using namespace RyoEngine;

namespace App
{
	//向きの入力があればいちばん近い上下左右へ、なければ跳ぶ上下左右の向きをまっすぐ向き、ハンマーを出している間は向きを変えない
	void PlayerAction::ApplyLook(const PlayerCommand& command, Player& player) const
	{
		if (player.IsHammerOut())
		{
			return;
		}
		if (command.hasLook)
		{
			const Cell look = GridDirection::FromInput(command.look);
			player.SetFacingDirection({ static_cast<float>(look.x), 0.0f, static_cast<float>(look.z) });
			return;
		}
		if (command.hasMovement)
		{
			const Cell step = GridDirection::FromInput(command.move);
			player.SetFacingDirection({ static_cast<float>(step.x), 0.0f, static_cast<float>(step.z) });
		}
	}

	//床を崩して移動する
	bool PlayerAction::Apply(const PlayerCommand& command, Player& player, Floor& floor, float deltaTime, const Cell* bossTarget)
	{
		//床の上か跳んでいる途中なら、ハンマーが当たるときに立っているマスの正面を崩せる
		const Cell playerCell = GetBaseCell(player, floor);
		bool canBreak = player.IsGrounded() || player.IsJumping();
		//ハンマーを出している間は、しまい終わるまで次を振らない
		const bool isHammerOut = player.IsHammerOut();
		if (player.IsKnockedBack() || !floor.IsSolid(playerCell) || !isBreakEnabled_ || isHammerOut)
		{
			canBreak = false;
		}
		wasBreakSucceeded_ = false;
		wasBreakRejected_ = false;
		wasBossHit_ = false;
		UpdateReject(floor, deltaTime);
		UpdateImpact(player, floor, bossTarget);
		const Cell front = playerCell + player.GetFacing();
		if (command.isBreak && canBreak && bossTarget != nullptr)
		{
			//座りこんだボスのとなりで、ボスに向けてハンマーを振る
			if (front == *bossTarget)
			{
				player.StartSwing();
				impactCell_ = front;
				doesImpactBreak_ = false;
				isBossImpact_ = true;
				isWaitingImpact_ = true;
			}
		}
		else if (command.isBreak && canBreak && (player.IsBlocked(front) || (isLimited_ && !IsTarget(front))))
		{
			//壊せないマスはハンマーがポヨンとはじかれて床がぷるるんと揺れるだけ
			if (rejectTimer_ < 0.0f && floor.IsSolid(front))
			{
				player.StartSwing();
				rejectTimer_ = DirectionConfig::kSwingImpactDelay;
				rejectCell_ = front;
				impactCell_ = front;
				doesImpactBreak_ = false;
				isBossImpact_ = false;
				isWaitingImpact_ = true;
				wasBreakRejected_ = true;
			}
		}
		else if (command.isBreak && canBreak && frontBreak_.TryBreak(floor, playerCell, player.GetFacing()))
		{
			//ハンマーを振り下ろして、当たった瞬間から床が崩れ始める
			player.StartSwing();
			wasBreakSucceeded_ = true;
			impactCell_ = front;
			doesImpactBreak_ = true;
			isBossImpact_ = false;
			isWaitingImpact_ = true;
		}

		//押している間となりのマスへ跳び続け、ハンマーを出している間は今の跳びを終えるだけで次へは跳ばない
		bool hasMovement = command.hasMovement;
		if (player.IsHammerOut())
		{
			hasMovement = false;
		}
		return player.Advance(command.move, hasMovement, floor, deltaTime);
	}

	//壊せるマスをtargetsだけにする
	void PlayerAction::LimitBreakTargets(const std::vector<Cell>& targets)
	{
		targets_ = targets;
		isLimited_ = true;
	}

	//どのマスでも壊せるようにもどす
	void PlayerAction::ClearBreakTargets()
	{
		targets_.clear();
		isLimited_ = false;
	}

	//跳んでいる途中は、ハンマーが当たるときには着いている着地のマスを元にする
	Cell PlayerAction::GetBaseCell(const Player& player, const Floor& floor) const
	{
		if (player.IsJumping())
		{
			return player.GetJumpDestination();
		}
		return floor.GetCellAt(player.GetPosition());
	}

	//壊してよいマスか
	bool PlayerAction::IsTarget(const Cell& cell) const
	{
		for (const Cell& target : targets_)
		{
			if (target == cell)
			{
				return true;
			}
		}
		return false;
	}

	//はじかれたマスにハンマーが当たったらぷるるんと揺らす
	void PlayerAction::UpdateReject(Floor& floor, float deltaTime)
	{
		if (rejectTimer_ < 0.0f)
		{
			return;
		}
		rejectTimer_ -= deltaTime;
		if (rejectTimer_ < 0.0f)
		{
			floor.Jiggle(rejectCell_, DirectionConfig::kBreakRejectJiggle);
		}
	}

	//ハンマーの打撃に合わせて足場からハートを出して崩れ始めをそろえる
	void PlayerAction::UpdateImpact(Player& player, Floor& floor, const Cell* bossTarget)
	{
		if (!isWaitingImpact_ || !player.WasHammerImpact())
		{
			return;
		}
		isWaitingImpact_ = false;
		if (isBossImpact_ || bossTarget != nullptr)
		{
			wasBossHit_ = isBossImpact_ && bossTarget != nullptr && impactCell_ == *bossTarget;
			return;
		}
		if (floor.IsSolid(impactCell_))
		{
			player.BurstHammerHearts(floor.GetCellCenter(impactCell_));
			//ハートと一緒に、当たった足場の上の面から小さい木のかけらをパキッと飛ばす
			player.BurstHammerChips(floor.GetCellCenter(impactCell_));
		}
		if (doesImpactBreak_)
		{
			floor.SyncCollapse(impactCell_, FloorConfig::kCollapseDelay);
		}
	}

	//床に、ハンマーが当たるときに立っているマスの正面の1マスの予告を出す
	void PlayerAction::UpdatePreview(Floor& floor, const Player& player, bool isVisible, const Cell* bossTarget)
	{
		const Cell base = GetBaseCell(player, floor);
		const Cell& facing = player.GetFacing();
		const Cell front = base + facing;
		const bool canTarget = bossTarget != nullptr ? front == *bossTarget : !player.IsBlocked(front);
		frontBreak_.UpdatePreview(floor, base, facing, isVisible && canTarget);
	}
}
