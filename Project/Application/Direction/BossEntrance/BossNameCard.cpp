#include "BossNameCard.h"
#include "../../Config/OpeningConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//画面と同じ大きさの絵から名前の所だけ切り出して、もとの絵と同じ所に置く
	void BossNameCard::Initialize()
	{
		using namespace OpeningConfig;
		center_ = (kNameLeftTop + kNameRightBottom) * 0.5f;
		sprite_.Load(kNameTexture, center_, Anchor::Center);
		sprite_.SetCrop(kNameLeftTop, kNameRightBottom);
		isShown_ = false;
		alpha_ = 0.0f;
		sprite_.SetAlpha(0.0f);
	}

	//ドン！と出す
	void BossNameCard::Show()
	{
		isShown_ = true;
		timer_ = 0.0f;
		alpha_ = 1.0f;
	}

	//ふわっと消し始める
	void BossNameCard::Hide()
	{
		isShown_ = false;
	}

	//すぐに消す
	void BossNameCard::HideNow()
	{
		isShown_ = false;
		alpha_ = 0.0f;
	}

	//大きい所からバンと少し小さく縮み、そこからばねのようにぷるんと元の大きさに収まって、出た瞬間だけ揺れる
	void BossNameCard::Update(float deltaTime)
	{
		using namespace OpeningConfig;
		timer_ += deltaTime;
		if (!isShown_)
		{
			alpha_ = std::max(alpha_ - deltaTime / kNameFadeTime, 0.0f);
		}
		float scale = 1.0f;
		float squash = 0.0f;
		if (timer_ < kNameSlamTime)
		{
			const float t = timer_ / kNameSlamTime;
			scale = kNameStartScale + (1.0f - kNameSquash - kNameStartScale) * t * t;
		}
		else
		{
			const float after = timer_ - kNameSlamTime;
			const float spring = std::exp(-kNameSpringDamping * after) * std::cos(kNameSpringSpeed * after);
			scale = 1.0f - kNameSquash * spring;
			squash = kNameSquash * spring;
		}
		const float shakeFade = std::exp(-kNameSpringDamping * timer_);
		const Vector2 shake = { std::sin(timer_ * 90.0f) * kNameShake * shakeFade, std::cos(timer_ * 77.0f) * kNameShake * shakeFade };
		sprite_.SetScaleRate(scale);
		sprite_.SetStretch({ 1.0f + squash, 1.0f - squash });
		sprite_.SetOffset(shake);
		sprite_.SetAlpha(alpha_);
		sprite_.Update();
	}

	//見えているときだけ描く
	void BossNameCard::Draw()
	{
		if (alpha_ <= 0.0f)
		{
			return;
		}
		sprite_.Draw();
	}
}
