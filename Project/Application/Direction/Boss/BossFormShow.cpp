#include "BossFormShow.h"
#include "../../Config/BossFormConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//形態の番号を色の表の中に収める
		size_t ToRimIndex(int32_t phaseIndex)
		{
			const int32_t last = static_cast<int32_t>(BossFormConfig::kRimColors.size()) - 1;
			return static_cast<size_t>(std::clamp(phaseIndex, 0, last));
		}
	}

	//ふちの色をphaseIndexの形態にして、演出していない状態にする
	void BossFormShow::Initialize(int32_t phaseIndex)
	{
		shownPhase_ = phaseIndex;
		nextPhase_ = phaseIndex;
		timer_ = 0.0f;
		spring_ = 0.0f;
		springSpeed_ = 0.0f;
		isActive_ = false;
		isBoinged_ = false;
	}

	//nextPhaseIndexの形態へ変わる演出を始める
	void BossFormShow::Start(int32_t nextPhaseIndex)
	{
		nextPhase_ = nextPhaseIndex;
		timer_ = 0.0f;
		spring_ = 0.0f;
		springSpeed_ = 0.0f;
		isActive_ = true;
		isBoinged_ = false;
	}

	//ぷるぷるからギュッと縮んでボヨン！とのび、ぽよんと戻りながら白さが消えていく
	bool BossFormShow::Update(float deltaTime)
	{
		using namespace BossFormConfig;
		if (!isActive_)
		{
			return false;
		}
		timer_ += deltaTime;

		//ボヨン！の瞬間に縦にのばして、ふちの色を次の形態にする
		bool isBoingNow = false;
		const float boingTime = kShiverTime + kSqueezeTime;
		if (!isBoinged_ && timer_ >= boingTime)
		{
			isBoinged_ = true;
			isBoingNow = true;
			spring_ = kBoingStretch;
			springSpeed_ = 0.0f;
			shownPhase_ = nextPhase_;
		}

		//のびたのがばねのようにぽよんと戻る
		if (isBoinged_)
		{
			const float accel = -kSpringSpeed * kSpringSpeed * spring_ - 2.0f * kSpringDamping * springSpeed_;
			springSpeed_ += accel * deltaTime;
			spring_ += springSpeed_ * deltaTime;
		}

		if (timer_ >= kShowTime)
		{
			isActive_ = false;
			spring_ = 0.0f;
		}
		return isBoingNow;
	}

	//今ボスの体に足す見た目
	BossFormLook BossFormShow::GetLook() const
	{
		using namespace BossFormConfig;
		BossFormLook look;
		const size_t rimIndex = ToRimIndex(shownPhase_);
		look.rim = kRimStrengths[rimIndex];
		look.rimColor = kRimColors[rimIndex];
		if (!isActive_)
		{
			return look;
		}

		//ボヨン！までは、ぷるぷる震えて少しずつ縮みながら白くなり、最後にギュッと縮む
		if (!isBoinged_)
		{
			const float shiver = std::clamp(timer_ / kShiverTime, 0.0f, 1.0f);
			const float squeeze = std::clamp((timer_ - kShiverTime) / kSqueezeTime, 0.0f, 1.0f);
			look.offset = Vector3{ std::sin(timer_ * kShiverSpeed), 0.0f, std::cos(timer_ * kShiverSpeed * 1.3f) } * (kShiverAmount * shiver);
			look.squash = kShiverSquash * shiver + (kSqueezeSquash - kShiverSquash) * squeeze * squeeze;
			look.flash = kShiverFlash * shiver + (kBoingFlash - kShiverFlash) * squeeze;
			return look;
		}

		//ボヨン！のあとはぽよんと戻りながら白さが消える
		const float since = timer_ - (kShiverTime + kSqueezeTime);
		look.squash = spring_;
		look.flash = kBoingFlash * std::clamp(1.0f - since / kFlashFade, 0.0f, 1.0f);
		return look;
	}
}
