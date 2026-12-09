#include "StuckCheck.h"
#include "../../Config/BossConfig.h"
#include "../../Stage/Floor/Floor.h"

namespace App
{
	namespace
	{
		//奥、右、手前、左のとなりの4マス
		constexpr Cell kDirections[4] = { { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 } };
	}

	//今床があって崩れる予定もないか
	bool StuckCheck::IsLasting(const Floor& floor, const Cell& cell)
	{
		return floor.IsSolid(cell) && !floor.IsCollapseScheduled(cell);
	}

	//cellがcellsの中にあるか
	bool StuckCheck::Contains(const std::vector<Cell>& cells, const Cell& cell)
	{
		for (const Cell& other : cells)
		{
			if (other == cell)
			{
				return true;
			}
		}
		return false;
	}

	//崩れる予定のマスが1つでもあればまだ形が決まっていない
	bool StuckCheck::IsSettling(const Floor& floor)
	{
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (floor.IsSolid(cell) && floor.IsCollapseScheduled(cell))
				{
					return true;
				}
			}
		}
		return false;
	}

	bool StuckCheck::HasAtMostOneOpenCell(const Floor& floor, const std::vector<Cell>& blockedCells)
	{
		int32_t openCount = 0;
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (!IsLasting(floor, cell) || floor.IsIsolated(cell) || Contains(blockedCells, cell))
				{
					continue;
				}
				if (++openCount > 1)
				{
					return false;
				}
			}
		}
		return true;
	}

	//幅優先で行けるマスを全部集める
	void StuckCheck::CollectRegion(const Floor& floor, const Cell& start, bool canJump, std::vector<Cell>& region, const std::vector<Cell>& blockedCells)
	{
		region.clear();
		if (!IsLasting(floor, start))
		{
			return;
		}
		std::vector<bool> isVisited(floor.GetTileCount(), false);
		isVisited[floor.ToIndex(start)] = true;
		region.push_back(start);
		for (size_t head = 0; head < region.size(); ++head)
		{
			const Cell current = region[head];
			for (const Cell& direction : kDirections)
			{
				Cell next = current + direction;
				if (canJump)
				{
					next = floor.JumpLanding(current, direction, BossConfig::kBossJumpGap);
				}
				if (!IsLasting(floor, next) || isVisited[floor.ToIndex(next)] || Contains(blockedCells, next))
				{
					continue;
				}
				isVisited[floor.ToIndex(next)] = true;
				region.push_back(next);
			}
		}
	}

	//上下左右に動けないか、ボスの島とプレイヤーの島が上下左右でつながっていなければ詰み
	StuckCheck::Reason StuckCheck::Find(const Floor& floor, const Cell& playerCell, const Cell& bossCell, const std::vector<Cell>& blockedCells)
	{
		//プレイヤーのまわりに、突起のない残る床がなければ動けない
		bool canStep = false;
		for (const Cell& direction : kDirections)
		{
			const Cell next = playerCell + direction;
			if (IsLasting(floor, next) && !Contains(blockedCells, next))
			{
				canStep = true;
			}
		}
		if (!canStep)
		{
			return Reason::NoMove;
		}

		//プレイヤーの島にボスのマスがなければ島が別れている
		std::vector<Cell> playerRegion;
		CollectRegion(floor, playerCell, false, playerRegion, blockedCells);
		if (!Contains(playerRegion, bossCell))
		{
			return Reason::Separated;
		}
		return Reason::None;
	}
}
