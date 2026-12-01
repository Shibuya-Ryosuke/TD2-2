#include "IslandCollapse.h"
#include "../../Config/FloorConfig.h"
#include "../../Stage/Floor/Floor.h"
#include <cmath>

namespace App
{
	namespace
	{
		//奥、右、手前、左のとなりの4マス
		constexpr Cell kDirections[4] = { { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 } };

		//向きからハートの向きの角度にする
		float HeartAngle(const Cell& direction)
		{
			return std::atan2(static_cast<float>(direction.x), static_cast<float>(direction.z));
		}
	}

	//小さい島を崩す予定にする
	int32_t IslandCollapse::Schedule(Floor& floor)
	{
		std::vector<std::vector<Cell>> islands;
		FindIslands(floor, islands);

		//いちばん大きい島の大きさ
		size_t largest = 0;
		for (const std::vector<Cell>& island : islands)
		{
			if (island.size() > largest)
			{
				largest = island.size();
			}
		}

		//同じ大きさなら両方残して、小さい島だけ崩す
		int32_t count = 0;
		for (const std::vector<Cell>& island : islands)
		{
			if (island.size() < largest)
			{
				count += ScheduleIsland(floor, island);
			}
		}
		return count;
	}

	//島に分ける
	void IslandCollapse::FindIslands(const Floor& floor, std::vector<std::vector<Cell>>& islands)
	{
		islands.clear();
		std::vector<bool> isVisited(floor.GetTileCount(), false);
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell start = { x, z };
				if (!IsLand(floor, start) || isVisited[floor.ToIndex(start)])
				{
					continue;
				}

				//島を待ち行列にして幅優先でたどる
				std::vector<Cell> island;
				island.push_back(start);
				isVisited[floor.ToIndex(start)] = true;
				for (size_t head = 0; head < island.size(); ++head)
				{
					const Cell current = island[head];
					for (const Cell& direction : kDirections)
					{
						const Cell next = current + direction;
						if (!IsLand(floor, next) || isVisited[floor.ToIndex(next)])
						{
							continue;
						}
						isVisited[floor.ToIndex(next)] = true;
						island.push_back(next);
					}
				}
				islands.push_back(island);
			}
		}
	}

	//1つの島を崩す予定にする
	int32_t IslandCollapse::ScheduleIsland(Floor& floor, const std::vector<Cell>& island)
	{
		//島のマスごとの崩す順番とハートの向き
		std::vector<int32_t> steps(floor.GetTileCount(), -1);
		std::vector<float> angles(floor.GetTileCount(), 0.0f);

		//今穴になったばかりのマスのとなりから始めて、ハートは穴から離れる向きにする
		std::vector<Cell> order;
		for (const Cell& cell : island)
		{
			for (const Cell& direction : kDirections)
			{
				if (IsJustOpened(floor, cell - direction))
				{
					steps[floor.ToIndex(cell)] = 0;
					angles[floor.ToIndex(cell)] = HeartAngle(direction);
					order.push_back(cell);
					break;
				}
			}
		}
		//始める所がなければ全部いっしょに崩す
		if (order.empty())
		{
			int32_t count = 0;
			for (const Cell& cell : island)
			{
				if (floor.ScheduleCollapse(cell, FloorConfig::kCollapseDelay))
				{
					++count;
				}
			}
			return count;
		}

		//となりへ広げるたびに1歩ずつ遅らせる
		for (size_t head = 0; head < order.size(); ++head)
		{
			const Cell current = order[head];
			const int32_t step = steps[floor.ToIndex(current)];
			for (const Cell& direction : kDirections)
			{
				const Cell next = current + direction;
				if (!IsLand(floor, next) || steps[floor.ToIndex(next)] >= 0)
				{
					continue;
				}
				steps[floor.ToIndex(next)] = step + 1;
				angles[floor.ToIndex(next)] = HeartAngle(direction);
				order.push_back(next);
			}
		}

		//崩す予定にする
		int32_t count = 0;
		for (const Cell& cell : order)
		{
			const size_t index = floor.ToIndex(cell);
			const float delay = FloorConfig::kCollapseDelay + static_cast<float>(steps[index]) * FloorConfig::kIslandCollapseStagger;
			if (floor.ScheduleCollapse(cell, delay, angles[index]))
			{
				++count;
			}
		}
		return count;
	}

	//床があって切り離されていないか
	bool IslandCollapse::IsLand(const Floor& floor, const Cell& cell)
	{
		return floor.IsSolid(cell) && !floor.IsIsolated(cell);
	}

	//今のフレームで穴になったばかりか
	bool IslandCollapse::IsJustOpened(const Floor& floor, const Cell& cell)
	{
		if (!floor.IsHole(cell))
		{
			return false;
		}
		const FloorTile& tile = floor.GetTile(cell);
		return tile.isVisible && !tile.isIsolated && tile.fallTime <= 0.0f;
	}
}
