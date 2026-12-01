#pragma once
#include <RyoEngine.h>
#include "AttackBase.h"
#include "LockOnSpears.h"

namespace App {
	//その場から動かずに、プレイヤーの周りに並べた槍を何本かずつまとめて撃つ一斉射撃
	//1回目は奇数番号、2回目は偶数番号の槍を同時に撃つので、毎回いくつもの方向から飛んでくる
	class SpearVolley : public AttackBase {
	public:
		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override; //当たったらダメージ
		//槍を全部消してやめる
		void Cancel() override;

		//プレイヤーが槍を跳ね返せるか。Updateの前に渡す
		void SetGuard(const LockOnSpears::Guard& guard) { guard_ = guard; }
		//このフレームで跳ね返した槍がボスに当たったダメージ
		int32_t GetReflectedDamageThisTick() const { return spears_.GetReflectedDamageThisTick(); }
		//見た目に使う
		const LockOnSpears& GetSpears() const { return spears_; }

	private:
		LockOnSpears spears_;         // 槍
		LockOnSpears::Guard guard_{}; // プレイヤーが跳ね返せるか
	};
}
