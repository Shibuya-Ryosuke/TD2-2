#include "ChasePath.h"
#include "../../Stage/Floor/Floor.h"
#include <array>
#include <cmath>
#include <deque>
#include <limits>

using namespace RyoEngine;

namespace App
{
	//床があるマスだけを通って、fromから行けるマスまでの1つ前のマスを調べ、真上のマスかそのとなりのうち近い所へつなぐ
	ChasePath ChasePath::Find(const Floor& floor, const Vector3& from, const Vector3& target)
	{
		ChasePath result;
		const std::array<Cell, 4> directions = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };
		const Cell start = floor.GetCellAt(from);
		const Cell goal = floor.GetCellAt(target);
		const size_t count = static_cast<size_t>(floor.GetWidth() * floor.GetDepth());
		std::vector<int32_t> previous(count, -2);
		std::deque<Cell> open;
		if (!floor.Contains(start))
		{
			return result;
		}
		previous[floor.ToIndex(start)] = -1;
		open.push_back(start);
		while (!open.empty())
		{
			const Cell cell = open.front();
			open.pop_front();
			for (const Cell& direction : directions)
			{
				const Cell next = cell + direction;
				if (!floor.IsSolid(next) || previous[floor.ToIndex(next)] != -2)
				{
					continue;
				}
				previous[floor.ToIndex(next)] = static_cast<int32_t>(floor.ToIndex(cell));
				open.push_back(next);
			}
		}

		//行き先を決める。真上が床でたどり着けるならそこ、真上が穴ならたどり着けるとなりのうち道がいちばん短い所
		const auto pathLength = [&](const Cell& cell)
		{
			int32_t length = 0;
			int32_t index = static_cast<int32_t>(floor.ToIndex(cell));
			while (index >= 0 && previous[static_cast<size_t>(index)] >= 0)
			{
				index = previous[static_cast<size_t>(index)];
				++length;
			}
			return length;
		};
		Cell end = start;
		bool isEndFound = false;
		const bool isGoalHole = floor.Contains(goal) && !floor.IsSolid(goal);
		if (floor.Contains(goal) && floor.IsSolid(goal) && previous[floor.ToIndex(goal)] != -2)
		{
			end = goal;
			isEndFound = true;
			result.isSmash = true;
		}
		else if (isGoalHole)
		{
			int32_t best = std::numeric_limits<int32_t>::max();
			for (const Cell& direction : directions)
			{
				const Cell side = goal + direction;
				if (!floor.IsSolid(side) || previous[floor.ToIndex(side)] == -2)
				{
					continue;
				}
				const int32_t length = pathLength(side);
				if (length < best)
				{
					best = length;
					end = side;
					isEndFound = true;
				}
			}
		}

		//どちらもだめなら、行けるマスのうち真上にいちばん近い所でハンマーで壊す
		if (!isEndFound)
		{
			float best = std::numeric_limits<float>::infinity();
			for (size_t i = 0; i < count; ++i)
			{
				if (previous[i] == -2)
				{
					continue;
				}
				const Vector3 center = floor.GetCellCenter(floor.ToCell(i));
				const float distance = std::hypot(center.x - target.x, center.z - target.z);
				if (distance < best)
				{
					best = distance;
					end = floor.ToCell(i);
				}
			}
			result.isSmash = true;
		}

		//行き先から1つ前のマスをたどって、最初の足元の次からの道にする
		std::vector<Vector3> reversed;
		int32_t index = static_cast<int32_t>(floor.ToIndex(end));
		while (index >= 0 && previous[static_cast<size_t>(index)] >= 0)
		{
			reversed.push_back(floor.GetCellCenter(floor.ToCell(static_cast<size_t>(index))));
			index = previous[static_cast<size_t>(index)];
		}
		result.path.assign(reversed.rbegin(), reversed.rend());
		result.smashCell = end;
		result.hole = floor.GetCellCenter(end);
		if (!result.isSmash)
		{
			result.hole = floor.GetCellCenter(goal);
		}
		result.isFound = true;
		return result;
	}
}
