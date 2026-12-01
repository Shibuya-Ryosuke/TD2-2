#include "ClearShow.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float c = std::clamp(t, 0.0f, 1.0f);
			return c * c * (3.0f - 2.0f * c);
		}

		//aからbへtだけ近づけた位置
		Vector3 Mix(const Vector3& a, const Vector3& b, float t)
		{
			return a + (b - a) * t;
		}
	}

	//スキップは引き、構えは後ろからお城まで一直線、当たったら寄り、飛んでいくのを見送り、ギャルピースは後ろにお城、爆発が落ち着いたら少し引く
	void ClearShow::GetShot(Vector3& eye, Vector3& target) const
	{
		using namespace ClearConfig;
		const float blend = kShotBlendTime;
		eye = kWalkEye;
		target = kWalkTarget;

		//構えたらゴルフ中継のように後ろから
		const float golf = Smooth((timer_ - kAddressStart) / blend);
		eye = Mix(eye, kGolfEye, golf);
		target = Mix(target, kGolfTarget, golf);

		//当たった瞬間にぐっと寄る
		if (timer_ >= kImpact)
		{
			const float seeOff = Smooth((timer_ - kImpact - kSlowTime) / blend);
			eye = Mix(kImpactEye, kGolfEye, seeOff);
			target = Mix(kImpactTarget, Mix(kGolfTarget, boss_.GetFlightCenter(), kLaunchLook), seeOff);
		}

		//回り始めたらギャルピースと後ろのお城を一緒に映す
		const float gal = Smooth((timer_ - kSpinStart) / blend);
		eye = Mix(eye, kGalEye, gal);
		target = Mix(target, kGalTarget, gal);

		//爆発が落ち着いてきたら、飛び散る積み木が見えるように少し引く
		if (blastTime_ >= 0.0f)
		{
			const float pull = Smooth((timer_ - blastTime_ - kPullDelay) / (blend * 2.0f));
			eye = Mix(eye, kAfterEye, pull);
			target = Mix(target, kAfterTarget, pull);
		}

		//当たったときと爆発したときに揺らす
		if (shake_ > 0.0f)
		{
			const float power = shake_ / shakeTime_ * shakePower_;
			const float time = shake_ * 60.0f;
			const Vector3 offset = { std::sin(time * 1.3f) * power, std::cos(time * 1.7f) * power, 0.0f };
			eye = eye + offset;
			target = target + offset;
		}
	}
}
