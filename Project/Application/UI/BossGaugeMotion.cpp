#include "BossGaugeMotion.h"
#include "../Config/BossGaugeConfig.h"
#include <algorithm>
#include <cmath>

namespace App
{
	//形態が進んだら0まで減らしきり、待って、次の形態のHPを入れる。進んでいなければ本当のHPに少しずつ合わせる
	void BossGaugeMotion::Update(int32_t phaseIndex, float targetRate, float followSpeed, float deltaTime)
	{
		using namespace BossGaugeConfig;
		targetRate = std::clamp(targetRate, 0.0f, 1.0f);
		timer_ += deltaTime;
		popTimer_ += deltaTime;
		//はじめて見たときと、やり直しで形態が戻ったときは、そのまま合わせる
		if (phaseIndex_ < 0 || phaseIndex < phaseIndex_)
		{
			phaseIndex_ = phaseIndex;
			stage_ = Stage::Follow;
			rate_ = targetRate;
			return;
		}
		if (phaseIndex > phaseIndex_)
		{
			phaseIndex_ = phaseIndex;
			stage_ = Stage::Drain;
			timer_ = 0.0f;
		}

		if (stage_ == Stage::Drain)
		{
			const float speed = std::max(followSpeed, kDrainSpeed);
			rate_ = std::max(0.0f, rate_ - speed * deltaTime);
			if (rate_ <= 0.0f)
			{
				stage_ = Stage::Wait;
				timer_ = 0.0f;
			}
			return;
		}
		if (stage_ == Stage::Wait)
		{
			//形態が変わる演出のボヨン！まで0のまま待つ
			if (timer_ >= kRefillWait && !isHold_)
			{
				stage_ = Stage::Refill;
				timer_ = 0.0f;
			}
			return;
		}
		if (stage_ == Stage::Refill)
		{
			//はじめに勢いよく伸びて、最後にゆっくり止まる
			const float t = std::clamp(timer_ / kRefillTime, 0.0f, 1.0f);
			const float eased = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
			rate_ = targetRate * eased;
			if (t >= 1.0f)
			{
				stage_ = Stage::Follow;
				popTimer_ = 0.0f;
			}
			return;
		}

		//ふだんは本当のHPに少しずつ合わせる。速さが0ならすぐに合わせる
		if (followSpeed <= 0.0f)
		{
			rate_ = targetRate;
			return;
		}
		const float step = followSpeed * deltaTime;
		if (rate_ > targetRate)
		{
			rate_ = std::max(targetRate, rate_ - step);
		}
		else
		{
			rate_ = std::min(targetRate, rate_ + step);
		}
	}

	//0まで減らして待っている間は、まだ前の形態を見せていることにして、ボヨン！で伸び始めたら次の形態にする
	int32_t BossGaugeMotion::GetShownPhase() const
	{
		if (phaseIndex_ < 0)
		{
			return 0;
		}
		if (stage_ == Stage::Drain || stage_ == Stage::Wait)
		{
			return std::max(phaseIndex_ - 1, 0);
		}
		return phaseIndex_;
	}

	//満タンになったときのぽよんで、縦にかける倍率
	float BossGaugeMotion::GetPopStretch() const
	{
		using namespace BossGaugeConfig;
		if (popTimer_ >= kPopTime)
		{
			return 1.0f;
		}
		return 1.0f + std::sin(popTimer_ * kPopWave) * std::exp(-popTimer_ * kPopFade) * kPopAmount;
	}
}
