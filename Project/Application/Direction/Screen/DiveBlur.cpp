#include "DiveBlur.h"
#include "../../Config/DiveBlurConfig.h"
#include <RyoEngine.h>
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//シーンが変わると消えるのでシーンごとに用意して、くっきり残す丸の場所と大きさを渡しておく
	void DiveBlur::Initialize()
	{
		effect_ = PostEffectManager::Add(ShaderManager::LoadPostEffect(DiveBlurConfig::kShader));
		PostEffectManager::SetEnabled(effect_, false);
		PostEffectManager::SetParam(effect_, 1, DiveBlurConfig::kCenterX);
		PostEffectManager::SetParam(effect_, 2, DiveBlurConfig::kCenterY);
		PostEffectManager::SetParam(effect_, 3, DiveBlurConfig::kRadius);
		PostEffectManager::SetParam(effect_, 4, DiveBlurConfig::kClearRadius);
		PostEffectManager::SetParam(effect_, 5, DiveBlurConfig::kSoftWidth);
		strength_ = 0.0f;
	}

	//飛びこんで落ちている間は強く、着地したら弱くしていく
	void DiveBlur::Update(bool isDiving)
	{
		const float deltaTime = GetDeltaTime();
		if (isDiving)
		{
			strength_ = std::min(strength_ + deltaTime / DiveBlurConfig::kRise, 1.0f);
		}
		else
		{
			strength_ = std::max(strength_ - deltaTime / DiveBlurConfig::kFade, 0.0f);
		}

		//出ていない間は重くならないように止める
		PostEffectManager::SetEnabled(effect_, strength_ > 0.0f);
		PostEffectManager::SetParam(effect_, 0, strength_);
	}
}
