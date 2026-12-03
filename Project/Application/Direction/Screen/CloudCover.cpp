#include "CloudCover.h"
#include "../../Config/FallInConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//画面いっぱいの白い板を用意してalphaの濃さから始める
	void CloudCover::Initialize(float alpha)
	{
		const float width = static_cast<float>(DirectXCommon::GetGameWidth());
		const float height = static_cast<float>(DirectXCommon::GetGameHeight());
		sprite_.LoadWhite({ width * 0.5f, height * 0.5f }, { width, height }, FallInConfig::kCloudColor);
		alpha_ = std::clamp(alpha, 0.0f, 1.0f);
		isIn_ = false;
	}

	//白くおおい始める
	void CloudCover::FadeIn()
	{
		isIn_ = true;
	}

	//晴らし始める
	void CloudCover::FadeOut()
	{
		isIn_ = false;
	}

	//濃さをすぐにalphaにする
	void CloudCover::SetAlpha(float alpha)
	{
		alpha_ = std::clamp(alpha, 0.0f, 1.0f);
		sprite_.SetAlpha(alpha_);
		sprite_.Update();
	}

	//おおっていく途中なら濃く、晴らす途中ならうすくする
	void CloudCover::Update(float deltaTime)
	{
		if (isIn_)
		{
			alpha_ = std::min(alpha_ + deltaTime / FallInConfig::kCoverInTime, 1.0f);
		}
		else
		{
			alpha_ = std::max(alpha_ - deltaTime / FallInConfig::kCoverOutTime, 0.0f);
		}
		sprite_.SetAlpha(alpha_);
		sprite_.Update();
	}

	//見えているときだけ描く
	void CloudCover::Draw()
	{
		if (alpha_ <= 0.0f)
		{
			return;
		}
		sprite_.Draw();
	}
}
