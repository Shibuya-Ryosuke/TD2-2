#include "BossFacing.h"
#include "../../Config/BossFaceConfig.h"
#include "../../Object/Boss/Boss.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//今プレイヤーの方を向く場面か。歩く間と突進と地面パンチはボスが決めた向きのまま
	bool BossFacing::ShouldFacePlayer(const Boss& boss) const
	{
		if (boss.GetRush().IsActive() || boss.GetGroundPunch().IsActive())
		{
			return false;
		}
		if (boss.GetStamp().IsActive() || boss.GetSpearVolley().IsActive() || boss.GetCenterJump().IsActive()
			|| boss.GetMissile().IsActive() || boss.GetSpike().IsActive())
		{
			return true;
		}
		//マスを移動していなければ待機なのでプレイヤーの方を向く
		return boss.GetJumpProgress() < 0.0f;
	}

	//向きたい向きを決めて、いちばん近い回り方でくるっと回す。見えていない間はすぐ向ける
	void BossFacing::Update(const Boss& boss, float deltaTime, bool isSnap)
	{
		float goal = boss.GetYawDeg();
		if (ShouldFacePlayer(boss))
		{
			const Vector3 toPlayer = target_ - boss.GetPosition();
			if (std::hypot(toPlayer.x, toPlayer.z) > BossFaceConfig::kNearDistance)
			{
				goal = std::atan2(toPlayer.x, toPlayer.z) * 180.0f / std::numbers::pi_v<float>;
			}
		}
		if (!isStarted_ || isSnap)
		{
			isStarted_ = true;
			yawDeg_ = goal;
			return;
		}

		//差を-180から180にして、回る速さで近づける
		float diff = std::remainder(goal - yawDeg_, 360.0f);
		const float step = BossFaceConfig::kTurnSpeed * deltaTime;
		diff = std::clamp(diff, -step, step);
		yawDeg_ = std::remainder(yawDeg_ + diff, 360.0f);
	}
}
