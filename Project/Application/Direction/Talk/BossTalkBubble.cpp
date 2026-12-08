#include "BossTalkBubble.h"
#include "../../Config/TalkConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//絵を読んで描いてある所だけ切り出し、まん中を基準に置けるようにする
		void LoadCropped(UiSprite& sprite, const TalkConfig::TalkImage& image)
		{
			sprite.Load(image.path, { 0.0f, 0.0f }, Anchor::Center);
			sprite.SetCrop(image.leftTop, image.rightBottom);
			sprite.SetAlpha(0.0f);
		}

		//描いてある所のまん中
		Vector2 GetCenter(const TalkConfig::TalkImage& image)
		{
			return (image.leftTop + image.rightBottom) * 0.5f;
		}

		//今出すセリフで、とりあえず「ぼくさまのだいじなおしろを…！ゆるさないぞ！！」
		const TalkConfig::TalkImage& GetLineImage()
		{
			return TalkConfig::kBossLines[2];
		}
	}

	//ふきだしの絵を読み、秒数や大きさをParamEditorに出す
	void BossTalkBubble::Initialize()
	{
		const TalkConfig::TalkImage& image = TalkConfig::kBossBase;
		LoadCropped(base_, image);
		LoadCropped(line_, GetLineImage());
		tail_.Load(image);
		ParamEditor::BeginGroup("ボスのふきだし");
		ParamEditor::RegisterValue("次に出すまでの秒数", &waitTime_, 0.1f, 0.0f, 60.0f);
		ParamEditor::RegisterValue("出しておく秒数", &showTime_, 0.1f, 0.0f, 30.0f);
		ParamEditor::RegisterValue("出る秒数", &openTime_, 0.01f, 0.01f, 2.0f);
		ParamEditor::RegisterValue("消える秒数", &closeTime_, 0.01f, 0.01f, 2.0f);
		ParamEditor::RegisterValue("ふきだしの大きさ", &scale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::RegisterValue("足元から頭までの高さ", &headHeight_, 0.1f, 0.0f, 30.0f);
		ParamEditor::RegisterValue("頭からのずれ", &offset_, 1.0f, -1000.0f, 1000.0f);
		ParamEditor::RegisterValue("セリフの位置のずれ", &lineOffset_, 1.0f, -500.0f, 500.0f);
		ParamEditor::RegisterValue("セリフの大きさ", &lineScale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::EndGroup();
		HideNow();
	}

	//すぐに消して、待つところからやり直す
	void BossTalkBubble::HideNow()
	{
		SetState(State::Wait);
	}

	//ふきだしを変える
	void BossTalkBubble::SetState(State state)
	{
		state_ = state;
		timer_ = 0.0f;
	}

	//3Dの位置をビュープロジェクション行列で映して、画面のピクセルの位置へ変える
	Vector2 BossTalkBubble::ToScreen(const Camera& camera, const Vector3& world)
	{
		const float screenWidth = static_cast<float>(DirectXCommon::GetGameWidth());
		const float screenHeight = static_cast<float>(DirectXCommon::GetGameHeight());
		const Vector3 projected = TransformVector3(world, camera.GetViewProjectionMatrix());
		return { (projected.x * 0.5f + 0.5f) * screenWidth, (0.5f - projected.y * 0.5f) * screenHeight };
	}

	//待つ、出る、出しておく、消えるをくり返す
	void BossTalkBubble::Update(float deltaTime, bool isActive, const Camera& camera, const Vector3& bossFeet)
	{
		//戦っていない間は待つ秒数を数えず、出ていたら消し始める
		if (!isActive)
		{
			if (state_ == State::Open || state_ == State::Show)
			{
				SetState(State::Close);
			}
			if (state_ == State::Wait)
			{
				return;
			}
		}
		timer_ += deltaTime;
		switch (state_)
		{
		case State::Wait:
			if (timer_ >= waitTime_)
			{
				SetState(State::Open);
			}
			break;
		case State::Open:
			if (timer_ >= openTime_)
			{
				SetState(State::Show);
			}
			break;
		case State::Show:
			if (timer_ >= showTime_)
			{
				SetState(State::Close);
			}
			break;
		case State::Close:
			if (timer_ >= closeTime_)
			{
				SetState(State::Wait);
			}
			break;
		}
		if (state_ == State::Wait)
		{
			return;
		}
		//ボスの頭の位置を毎フレーム画面に映して、そこへそのまま付いていく
		Vector3 head = bossFeet;
		head.y += headHeight_;
		headScreen_ = ToScreen(camera, head);
		isPlaced_ = true;
	}

	//出るときは大きい所からバンと縮み、出したあとはぷるんと戻り、消えるときは少し縮む
	float BossTalkBubble::GetScale() const
	{
		using namespace TalkConfig;
		if (state_ == State::Open)
		{
			const float t = std::clamp(timer_ / openTime_, 0.0f, 1.0f);
			return kSlamStartScale + (1.0f - kSlamSquash - kSlamStartScale) * t * t;
		}
		if (state_ == State::Show)
		{
			return 1.0f - kSlamSquash * std::exp(-kSpringDamping * timer_) * std::cos(kSpringSpeed * timer_);
		}
		if (state_ == State::Close)
		{
			const float t = std::clamp(timer_ / closeTime_, 0.0f, 1.0f);
			return 1.0f - 0.3f * t;
		}
		return 1.0f;
	}

	//消えるときだけ薄くなっていく
	float BossTalkBubble::GetAlpha() const
	{
		if (state_ == State::Close)
		{
			return 1.0f - std::clamp(timer_ / closeTime_, 0.0f, 1.0f);
		}
		return 1.0f;
	}

	//出た瞬間に、だんだん弱まりながらガタガタ揺れる
	Vector2 BossTalkBubble::GetShake() const
	{
		float time = 0.0f;
		if (state_ == State::Open)
		{
			time = timer_;
		}
		else if (state_ == State::Show)
		{
			time = openTime_ + timer_;
		}
		else
		{
			return { 0.0f, 0.0f };
		}
		const float fade = std::max(1.0f - time / TalkConfig::kShakeTime, 0.0f);
		const float power = TalkConfig::kShake * fade * fade;
		return { std::sin(time * 90.0f) * power, std::cos(time * 77.0f) * power };
	}

	//しっぽの丸とふきだしとセリフを描く
	void BossTalkBubble::Draw()
	{
		if (state_ == State::Wait || !isPlaced_)
		{
			return;
		}
		const float scale = scale_ * GetScale();
		const float alpha = GetAlpha();
		const Vector2 center = headScreen_ + offset_ + GetShake();
		//しっぽの丸を、ふきだしの後ろにボスの頭へ向けて並べる
		const TalkConfig::TalkImage& image = TalkConfig::kBossBase;
		const UiRect head = { headScreen_, headScreen_ };
		tail_.Place(center, (image.rightBottom - image.leftTop) * (scale * 0.5f), head, alpha);
		tail_.Draw();
		base_.SetScaleRate(scale);
		base_.SetOffset(center);
		base_.SetAlpha(alpha);
		base_.Update();
		base_.Draw();

		//セリフは、もとの絵でのふきだしのまん中からの位置を、ふきだしと同じ大きさで保つ
		const Vector2 fromBase = GetCenter(GetLineImage()) - GetCenter(image);
		line_.SetScaleRate(scale * lineScale_);
		line_.SetOffset(center + (fromBase + lineOffset_) * scale);
		line_.SetAlpha(alpha);
		line_.Update();
		line_.Draw();
	}
}
