#include "SpearVolley.h"
#include <algorithm>

using namespace RyoEngine;

namespace App {
	//今の形態の一斉射撃の値で槍を並べて始める
	void SpearVolley::Start(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning) {
		(void)bossPos; // ボスはその場から動かない

		LockOnSpears::Settings settings{};
		settings.count = tuning.volleySpearCount;
		settings.distance = tuning.volleySpearDistance;
		settings.orbitSpeed = tuning.volleyOrbitSpeed;
		settings.interval = tuning.volleyInterval;
		settings.speed = tuning.volleySpeed;
		settings.blinkTime = tuning.volleyBlinkTime;
		settings.reflectDamage = tuning.volleyReflectDamage;
		settings.isVolley = true;
		spears_.Start(target, std::min(floor.GetTileSizeX(), floor.GetTileSizeZ()), settings);

		// 予告はなく、すぐ槍を並べ始める。コンボの途中なら硬直は1フレームで終わらせる
		recoveryTime_ = skipRecovery_ ? 0.0f : tuning.volleyRecovery;
		skipRecovery_ = false;
		phase_ = AttackPhase::Attack;
	}

	int32_t SpearVolley::Update(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		(void)floor;
		int32_t damage = 0;

		switch (phase_) {
		case AttackPhase::Attack:
			damage = spears_.Update(target, bossPos, guard_, tuning.damage, deltaTime);
			// 槍が全部終わったら硬直へ
			if (!spears_.IsActive()) {
				phase_ = AttackPhase::Recovery;
			}
			break;

		case AttackPhase::Recovery:
			TimeDecrease(recoveryTime_, AttackPhase::None);
			break;

		default:
			break;
		}
		return damage;
	}

	//槍を全部消してやめる
	void SpearVolley::Cancel() {
		AttackBase::Cancel();
		spears_.Cancel();
	}
}
