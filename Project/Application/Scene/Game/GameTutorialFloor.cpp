#include "GameTutorial.h"
#include "StuckCheck.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include <algorithm>
#include <cmath>
#include <limits>

using namespace RyoEngine;

//GameTutorialのうち、壊した足場を覚える、立っているか、動けなくなったか、飛ばす先を探すなどの床を調べる所
namespace App
{
	namespace
	{
		//奥、右、手前、左のとなりの4マス
		constexpr Cell kDirections[4] = { { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 } };
	}

	//崩れる予定になったか穴になったマスを、まだ覚えていなければ壊した順に足す
	void GameTutorial::RecordBroken(const Floor& floor)
	{
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				const bool isBroken = floor.IsCollapseScheduled(cell) || (floor.IsHole(cell) && floor.GetTile(cell).isSolidAtStart);
				if (isBroken && std::find(broken_.begin(), broken_.end(), cell) == broken_.end())
				{
					broken_.push_back(cell);
				}
			}
		}
	}

	//プレイヤーが足場の上に立ってハンマーをしまったか
	bool GameTutorial::IsStanding(const Floor& floor, const Player& player) const
	{
		return player.IsGrounded() && !player.IsJumping() && !player.IsHammerOut() && floor.IsSolid(floor.GetCellAt(player.GetPosition()));
	}

	//プレイヤーが立っていて、崩れる予定の足場がなく、穴になった足場が下へ落ちきったか
	bool GameTutorial::IsSettled(const Floor& floor, const Player& player) const
	{
		if (!IsStanding(floor, player))
		{
			return false;
		}
		for (const Cell& cell : broken_)
		{
			//穴になったマスも崩れる予定の残りが0で残るので、床があるときだけ崩れる予定と見る
			const bool isWaiting = floor.IsSolid(cell) && floor.IsCollapseScheduled(cell);
			if (isWaiting || floor.GetTile(cell).isVisible)
			{
				return false;
			}
		}
		return true;
	}

	//今床があって崩れる予定もないか
	bool GameTutorial::IsLasting(const Floor& floor, const Cell& cell) const
	{
		return floor.IsSolid(cell) && !floor.IsCollapseScheduled(cell);
	}

	//上下左右のとなりに、残る床が1つでもあるか
	bool GameTutorial::HasLastingNeighbor(const Floor& floor, const Cell& cell) const
	{
		for (const Cell& direction : kDirections)
		{
			if (IsLasting(floor, cell + direction))
			{
				return true;
			}
		}
		return false;
	}

	//立っていて、崩れる途中の足場がなく、上下左右のどこにも残る床がないので、もう壊せないし動けないか
	bool GameTutorial::IsTrapped(const Floor& floor, const Player& player) const
	{
		if (!IsStanding(floor, player) || StuckCheck::IsSettling(floor))
		{
			return false;
		}
		return !HasLastingNeighbor(floor, floor.GetCellAt(player.GetPosition()));
	}

	//となりに床がある床が残っていて、飛ばせばまだ壊せるか
	bool GameTutorial::CanKeepBreaking(const Floor& floor) const
	{
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (IsLasting(floor, cell) && HasLastingNeighbor(floor, cell))
				{
					return true;
				}
			}
		}
		return false;
	}

	//降ってきた所に床があって、となりにも床があればそこ。なければ、となりに床がある床のうち降ってきた所にいちばん近い所
	//となりに床がある床がどこにもなければ、いちばん近い床
	Vector3 GameTutorial::FindRescueTarget(const Floor& floor) const
	{
		const Cell startCell = floor.GetCellAt(start_);
		if (IsLasting(floor, startCell) && HasLastingNeighbor(floor, startCell))
		{
			return start_;
		}
		Vector3 best = start_;
		Vector3 fallback = start_;
		float bestDistance = std::numeric_limits<float>::infinity();
		float fallbackDistance = std::numeric_limits<float>::infinity();
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (!IsLasting(floor, cell))
				{
					continue;
				}
				const Vector3 center = floor.GetCellCenter(cell);
				const float distance = std::hypot(center.x - start_.x, center.z - start_.z);
				if (distance < fallbackDistance)
				{
					fallbackDistance = distance;
					fallback = center;
				}
				if (distance < bestDistance && HasLastingNeighbor(floor, cell))
				{
					bestDistance = distance;
					best = center;
				}
			}
		}
		if (bestDistance < std::numeric_limits<float>::infinity())
		{
			return best;
		}
		return fallback;
	}
}
