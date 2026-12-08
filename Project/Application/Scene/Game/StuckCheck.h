#pragma once
#include <vector>
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;

	//プレイヤーが上下左右に動けなくなったか、ボスの島とプレイヤーの島が別れたかを調べる
	class StuckCheck
	{
	public:
		//詰んだわけ
		enum class Reason
		{
			None, //まだ戦える
			NoMove, //上下左右どこにも動けない
			Separated, //ボスの島とプレイヤーの島が上下左右でつながっていない
		};

		//崩れる予定のマスがあるとまだ形が決まらないのでtrue
		static bool IsSettling(const Floor& floor);
		//突起のない、足場として使えるマスが1つ以下か
		static bool HasAtMostOneOpenCell(const Floor& floor, const std::vector<Cell>& blockedCells);

		//プレイヤーのマスとボスのマスで詰んだわけを調べる。ボスのジャンプやスタンプで来られるかは見ない
		static Reason Find(const Floor& floor, const Cell& playerCell, const Cell& bossCell);

		//startから崩れる予定のない床の上をたどって行けるマスをregionに入れ、canJumpならボスが越えられる穴も越える
		static void CollectRegion(const Floor& floor, const Cell& start, bool canJump, std::vector<Cell>& region);

	private:
		//今床があって崩れる予定もないか
		static bool IsLasting(const Floor& floor, const Cell& cell);
		//cellがcellsの中にあるか
		static bool Contains(const std::vector<Cell>& cells, const Cell& cell);
	};
}
