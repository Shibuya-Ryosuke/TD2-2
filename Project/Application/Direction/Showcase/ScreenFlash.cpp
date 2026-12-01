#include "ScreenFlash.h"
#include "../../Config/ShowcaseFxConfig.h"
#include <RyoEngine.h>
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//シーンが変わると消えるのでシーンごとに用意する
	void ScreenFlash::Initialize()
	{
		effect_ = PostEffectManager::Add(ShaderManager::LoadPostEffect(ShowcaseFxConfig::kFlashShader));
		PostEffectManager::SetEnabled(effect_, false);
		timer_ = -1.0f;
	}

	//パッと光らせる
	void ScreenFlash::Play()
	{
		timer_ = 0.0f;
		PostEffectManager::SetEnabled(effect_, true);
	}

	//一瞬でまっ白になってから、すっと消していく
	void ScreenFlash::Update(float deltaTime)
	{
		using namespace ShowcaseFxConfig;
		if (timer_ < 0.0f)
		{
			return;
		}
		timer_ += deltaTime;

		float strength = 1.0f;
		if (timer_ < kFlashRise)
		{
			strength = timer_ / kFlashRise;
		}
		else
		{
			const float fade = std::clamp((timer_ - kFlashRise) / (kFlashTime - kFlashRise), 0.0f, 1.0f);
			strength = (1.0f - fade) * (1.0f - fade);
		}
		PostEffectManager::SetParam(effect_, 0, strength);
		PostEffectManager::SetParam(effect_, 1, timer_);

		//消えきったら重くならないように止める
		if (timer_ >= kFlashTime)
		{
			timer_ = -1.0f;
			PostEffectManager::SetEnabled(effect_, false);
		}
	}
}
