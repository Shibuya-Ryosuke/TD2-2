#include "SkipGuide.h"
#include "../../Config/SkipGuideConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//絵を読みこんで見えなくしておく
	void SkipGuide::Initialize()
	{
		sprite_.Load(SkipGuideConfig::kTexture, { 0.0f, 0.0f }, Anchor::LeftTop);
		isShown_ = false;
		timer_ = 0.0f;
		alpha_ = 0.0f;
		sprite_.SetAlpha(0.0f);
	}

	//出し始める。もう出ていれば何もしない
	void SkipGuide::Show()
	{
		if (isShown_)
		{
			return;
		}
		isShown_ = true;
		timer_ = 0.0f;
	}

	//消し始める
	void SkipGuide::Hide()
	{
		isShown_ = false;
	}

	//少し待ってからふわっと出てゆっくり明滅し、消すときはすっと消える
	void SkipGuide::Update(float deltaTime)
	{
		using namespace SkipGuideConfig;
		if (isShown_)
		{
			timer_ += deltaTime;
			const float fadeIn = std::clamp((timer_ - kDelay) / kFadeInTime, 0.0f, 1.0f);
			const float blink = kBlinkMin + (1.0f - kBlinkMin) * (0.5f + 0.5f * std::cos((timer_ - kDelay - kFadeInTime) * kBlinkSpeed));
			float target = fadeIn;
			if (timer_ > kDelay + kFadeInTime)
			{
				target = blink;
			}
			alpha_ = target;
		}
		else
		{
			alpha_ = std::max(alpha_ - deltaTime / kFadeOutTime, 0.0f);
		}
		sprite_.SetAlpha(alpha_);
		sprite_.Update();
	}

	//見えているときだけ描く
	void SkipGuide::Draw()
	{
		if (alpha_ <= 0.0f)
		{
			return;
		}
		sprite_.Draw();
	}
}
