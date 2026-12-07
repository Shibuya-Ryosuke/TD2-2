#include "EdgeSparkle.h"
#include "../../Config/BossBeatConfig.h"
#include <RyoEngine.h>
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//シーンが変わると消えるのでシーンごとに用意する
	void EdgeSparkle::Initialize()
	{
		effect_ = PostEffectManager::Add(ShaderManager::LoadPostEffect(BossBeatConfig::kEdgeShader));
		PostEffectManager::SetEnabled(effect_, false);
		timer_ = -1.0f;
	}

	//色相と盛り上がりを渡して光らせ始める
	void EdgeSparkle::Play(float hue, float power, float time)
	{
		timer_ = 0.0f;
		time_ = std::max(time, 0.01f);
		PostEffectManager::SetEnabled(effect_, true);
		PostEffectManager::SetParam(effect_, 2, hue);
		PostEffectManager::SetParam(effect_, 3, std::clamp(power, 0.0f, 1.0f));
	}

	//一瞬で光ってから、ふわっと消していく
	void EdgeSparkle::Update(float deltaTime)
	{
		if (timer_ < 0.0f)
		{
			return;
		}
		timer_ += deltaTime;
		const float rest = 1.0f - std::clamp(timer_ / time_, 0.0f, 1.0f);
		PostEffectManager::SetParam(effect_, 0, rest * rest);
		PostEffectManager::SetParam(effect_, 1, timer_);

		//消えきったら重くならないように止める
		if (timer_ >= time_)
		{
			timer_ = -1.0f;
			PostEffectManager::SetEnabled(effect_, false);
		}
	}
}
