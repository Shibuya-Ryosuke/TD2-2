#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <vector>
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;

	//いちばん大きい島より小さい島を、ボスがいなくても切り離された所から順に崩す
	class IslandCollapse
	{
	public:
		//小さい島を崩す予定にして、予定にできたマスの数を返す
		static int32_t Schedule(Floor& floor);

	private:
		//切り離されていない床を上下左右のつながりで島に分ける
		static void FindIslands(const Floor& floor, std::vector<std::vector<Cell>>& islands);
		//今穴になったばかりのマスのとなりから順に、1つの島を崩す予定にする
		static int32_t ScheduleIsland(Floor& floor, const std::vector<Cell>& island);
		//床があって切り離されていないか
		static bool IsLand(const Floor& floor, const Cell& cell);
		//今のフレームで穴になったばかりか
		static bool IsJustOpened(const Floor& floor, const Cell& cell);
	};
}
