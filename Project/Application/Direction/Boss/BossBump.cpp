#include "BossBump.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/BossRigConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり止まる進み具合
		float EaseOut(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return 1.0f - (1.0f - clamped) * (1.0f - clamped);
		}
	}

	//白い積み木にピンクをかけて、ぷっくり角丸のシェーダーをつける
	void BossBump::Initialize()
	{
		using namespace BossBeatConfig;
		model_ = Tsumiki::Create();
		model_->SetTex(kBumpTexture);
		model_->SetShader(ShaderManager::Load(kBumpShader));
		model_->SetCastShadow(false);
		model_->SetColor(kBumpColor);
		head_ = nullptr;
		Reset();
	}

	//たんこぶをなくす
	void BossBump::Reset()
	{
		count_ = 0;
		shownGrow_ = 0.0f;
		fromGrow_ = 0.0f;
		growTimer_ = -1.0f;
		isVisible_ = false;
	}

	//叩かれてぷくっと大きくなり始める
	void BossBump::Grow()
	{
		++count_;
		fromGrow_ = shownGrow_;
		growTimer_ = 0.0f;
	}

	//首の関節にくっつけ、ぷくっと育てながらぷるんと縦横につぶして、頭のてっぺんから右ななめ上へ少しうめて置く
	void BossBump::Update(float deltaTime, WorldTransform* head, bool isVisible)
	{
		using namespace BossBeatConfig;
		isVisible_ = isVisible && count_ > 0 && head != nullptr;
		if (!isVisible_)
		{
			return;
		}
		if (head != head_)
		{
			model_->SetParent(head);
			head_ = head;
		}
		const float target = static_cast<float>(count_ - 1);
		float jiggle = 0.0f;
		shownGrow_ = target;
		if (growTimer_ >= 0.0f)
		{
			growTimer_ += deltaTime;
			shownGrow_ = fromGrow_ + (target - fromGrow_) * EaseOut(growTimer_ / kBumpGrowTime);
			jiggle = kBumpJiggle * std::exp(-kBumpJiggleDamping * growTimer_) * std::sin(kBumpJiggleSpeed * growTimer_);
		}

		//首の関節はボスの倍率がかかっているので、倍率で割った長さで置く
		const float scale = BossRigConfig::kScale;
		const float height = (kBumpFirstHeight + kBumpGrowHeight * shownGrow_) / scale * (1.0f - jiggle);
		const float width = (kBumpFirstWidth + kBumpGrowWidth * shownGrow_) / scale * (1.0f + jiggle * 0.5f);

		//頭のてっぺんの少し右を根もとにして、そこから倒した向きへ伸ばす。Zで回すと上向きはXのマイナスへ倒れる
		const float tilt = kBumpTiltDeg * (std::numbers::pi_v<float> / 180.0f);
		const Vector3 root = { -kBumpSideOffset, kHeadTop, 0.0f };
		const Vector3 along = { -std::sin(tilt), std::cos(tilt), 0.0f };
		const Vector3 center = root + along * (height * (0.5f - kBumpSink));
		Tsumiki::Place(*model_, center, { width, height, width }, { 0.0f, 0.0f, kBumpTiltDeg });
	}

	//首の動きを入れた行列にしてから描く
	void BossBump::Draw()
	{
		if (!isVisible_)
		{
			return;
		}
		model_->TransferMatrix();
		model_->Draw();
	}
}
