#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <vector>
#include "BossPlan.h"
#include "BossTuning.h"
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;

	//崩れそうなら逃げて、2回に1回近づき、それ以外は攻撃するボスの考え方
	class BossPlanner
	{
	public:
		//次の1回の行動を決める。形態の動き方で向かう先が変わる
		//islandHeadingは島の外周を回るときに進んでいる向きで、回るたびに書きかわる
		static BossPlannedAction Choose(const Floor& floor, const RyoEngine::Vector3& from, const RyoEngine::Vector3& player,
			const BossTuning& tuning, float speed, float elapsed, bool isEvacuating, const RyoEngine::Vector3& evacuationTarget, Cell& islandHeading);

		//足元が崩れそうなときに逃げる先を探す
		static bool TryFindSafetyStep(const Floor& floor, const RyoEngine::Vector3& from, float speed, float elapsed, float margin, RyoEngine::Vector3& destination);

		//targetへ向かう次のマスの真ん中
		//avoidCollapsingがtrueなら、着地するまでに崩れる予定のマスには跳ばない
		static RyoEngine::Vector3 NextStep(const Floor& floor, const RyoEngine::Vector3& from, const RyoEngine::Vector3& target, bool canJump, float speed, float elapsed, float margin, bool avoidCollapsing = true);

		//time秒後にそのマスへ着地できるか
		static bool CanLand(const Floor& floor, const Cell& cell, float time);

	private:
		//time秒後も着地できる床をつながりごとに分ける
		static void StableRegions(const Floor& floor, float time, std::vector<int32_t>& regionOf, std::vector<int32_t>& sizes);
		//2つの位置の横の距離
		static float HorizontalDistance(const RyoEngine::Vector3& a, const RyoEngine::Vector3& b);

		//goalへ向かって1マス動く行動を作る
		static BossPlannedAction MakeMove(const Floor& floor, const RyoEngine::Vector3& from, const RyoEngine::Vector3& goal,
			bool canJump, float speed, float elapsed, float margin, bool avoidCollapsing, bool isEvading);
		//その場で待つ行動を作る
		static BossPlannedAction MakeWait(const RyoEngine::Vector3& from);

		//行けるマスのうち、プレイヤーからいちばん遠いマスの真ん中
		static RyoEngine::Vector3 FindFarthestCell(const Floor& floor, const RyoEngine::Vector3& from, const RyoEngine::Vector3& player, bool canJump, float elapsed);
		//島のふちのマスか。上下左右のどれかに着地できないマスがあればふち
		static bool IsIslandEdge(const Floor& floor, const Cell& cell, float elapsed);
		//歩いて行ける、いちばん近いふちのマスの真ん中。なければfrom
		static RyoEngine::Vector3 FindNearestEdge(const Floor& floor, const RyoEngine::Vector3& from, float elapsed);
		//島の外周を回るときに次に向かう位置。右手で壁を触りながら歩くように、右、まっすぐ、左、後ろの順に試す
		static RyoEngine::Vector3 NextAroundIsland(const Floor& floor, const RyoEngine::Vector3& from, float elapsed, Cell& heading);
	};
}
