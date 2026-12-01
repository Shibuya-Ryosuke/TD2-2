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

	//幅優先で行けるマスを全部集める
	void StuckCheck::CollectRegion(const Floor& floor, const Cell& start, bool canJump, std::vector<Cell>& region)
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
				if (!IsLasting(floor, next) || isVisited[floor.ToIndex(next)])
				{
					continue;
				}
				isVisited[floor.ToIndex(next)] = true;
				region.push_back(next);
			}
		}
	}

	//動けない、たどり着けない、動かないボスの足元を壊せない、の順に調べる
	StuckCheck::Reason StuckCheck::Find(const Floor& floor, const Cell& playerCell, const Cell& bossCell, bool canBossMove, bool canBossJump)
	{
		//プレイヤーのまわりに残る床がなければ動けない
		bool canStep = false;
		for (const Cell& direction : kDirections)
		{
			if (IsLasting(floor, playerCell + direction))
			{
				canStep = true;
			}
		}
		if (!canStep)
		{
			return Reason::NoMove;
		}

		//動けるボスは、プレイヤーの所まで来られれば落とすチャンスがある
		if (canBossMove)
		{
			std::vector<Cell> bossRegion;
			CollectRegion(floor, bossCell, canBossJump, bossRegion);
			if (!Contains(bossRegion, playerCell))
			{
				return Reason::Unreachable;
			}
			return Reason::None;
		}

		//動かないボスは、プレイヤーが行ける所のどこかの正面にボスの足元があれば落とせる
		std::vector<Cell> playerRegion;
		CollectRegion(floor, playerCell, false, playerRegion);
		for (const Cell& cell : playerRegion)
		{
			for (const Cell& direction : kDirections)
			{
				if (cell + direction == bossCell)
				{
					return Reason::None;
				}
			}
		}
		return Reason::NoDrop;
	}
}
