#pragma once
#include <vector>
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;

	//プレイヤーが壊しすぎてボスを倒せなくなったか、動けなくなったかを調べる
	class StuckCheck
	{
	public:
		//詰んだわけ
		enum class Reason
		{
			None, //まだ戦える
			Unreachable, //ボスとおたがいにたどり着けない
			NoMove, //上下左右どこにも動けない
			NoDrop, //動かないボスの足元を壊せる所へ行けない
		};

		//崩れる予定のマスがあるとまだ形が決まらないのでtrue
		static bool IsSettling(const Floor& floor);

		//プレイヤーのマスとボスのマスと、ボスが動けるか、穴を飛び越えられるかで詰んだわけを調べる
		static Reason Find(const Floor& floor, const Cell& playerCell, const Cell& bossCell, bool canBossMove, bool canBossJump);

		//startから崩れる予定のない床の上をたどって行けるマスをregionに入れ、canJumpならボスが越えられる穴も越える
		static void CollectRegion(const Floor& floor, const Cell& start, bool canJump, std::vector<Cell>& region);

	private:
		//今床があって崩れる予定もないか
		static bool IsLasting(const Floor& floor, const Cell& cell);
		//cellがcellsの中にあるか
		static bool Contains(const std::vector<Cell>& cells, const Cell& cell);
	};
}
