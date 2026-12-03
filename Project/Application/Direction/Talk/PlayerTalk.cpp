#include "PlayerTalk.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Input/GameInput.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//0から1を、行きすぎてから戻るように変える
		float PopOut(float progress)
		{
			const float t = std::clamp(progress, 0.0f, 1.0f) - 1.0f;
			const float back = TalkConfig::kPopOvershoot;
			return 1.0f + (back + 1.0f) * t * t * t + back * t * t;
		}

		//描いてある所のまん中
		Vector2 GetCenter(const TalkConfig::TalkImage& image)
		{
			return (image.leftTop + image.rightBottom) * 0.5f;
		}
	}

	//ふきだしと「Aボタンでつぎ」と全部のセリフの絵を読む
	void PlayerTalk::Initialize()
	{
		center_ = GetCenter(TalkConfig::kBase);
		LoadImage(base_, TalkConfig::kBase);
		LoadImage(pressA_, TalkConfig::kPressA);
		for (size_t i = 0; i < lines_.size(); ++i)
		{
			LoadImage(lines_[i], TalkConfig::kLines[i]);
		}
		state_ = State::Hidden;
	}

	//絵を読んで、描いてある所だけ切り出して、もとの絵と同じ所に置く
	void PlayerTalk::LoadImage(UiSprite& sprite, const TalkConfig::TalkImage& image) const
	{
		sprite.Load(image.path, GetCenter(image), Anchor::Center);
		sprite.SetCrop(image.leftTop, image.rightBottom);
		sprite.SetAlpha(0.0f);
	}

	//first番目からcount個のセリフを読み始める
	void PlayerTalk::Begin(size_t first, size_t count)
	{
		line_ = std::min(first, lines_.size() - 1);
		last_ = std::min(first + std::max(count, static_cast<size_t>(1)) - 1, lines_.size() - 1);
		lineTimer_ = 0.0f;
		SetState(State::Open);
	}

	//ふきだしを変える
	void PlayerTalk::SetState(State state)
	{
		state_ = state;
		timer_ = 0.0f;
	}

	//ぽよんと出たらAを待ち、Aで次のセリフへ、最後ならしゅっと消す
	bool PlayerTalk::Update(float deltaTime)
	{
		using namespace TalkConfig;
		if (state_ == State::Hidden)
		{
			return false;
		}
		timer_ += deltaTime;
		lineTimer_ += deltaTime;
		if (state_ == State::Open && timer_ >= kPopTime)
		{
			SetState(State::Show);
		}
		else if (state_ == State::Show && lineTimer_ >= kInputDelay && GameInput::IsEnterTriggered())
		{
			Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
			if (line_ < last_)
			{
				++line_;
				lineTimer_ = 0.0f;
			}
			else
			{
				SetState(State::Close);
			}
		}
		else if (state_ == State::Close && timer_ >= kCloseTime)
		{
			SetState(State::Hidden);
			return true;
		}
		return false;
	}

	//絵をふきだしのまん中を中心にscaleの大きさにして、濃さalphaで置く
	void PlayerTalk::Place(UiSprite& sprite, const TalkConfig::TalkImage& image, float scale, float alpha, const Vector2& offset) const
	{
		const Vector2 fromCenter = GetCenter(image) - center_;
		sprite.SetScaleRate(scale);
		sprite.SetOffset(fromCenter * (scale - 1.0f) + offset);
		sprite.SetAlpha(alpha);
		sprite.Update();
	}

	//ふきだしと今のセリフと「Aボタンでつぎ」を描く
	void PlayerTalk::Draw()
	{
		using namespace TalkConfig;
		if (state_ == State::Hidden)
		{
			return;
		}
		//ふきだし全体の大きさ。出るときはぽよん、消えるときはしゅっと小さく
		float scale = 1.0f;
		float alpha = 1.0f;
		if (state_ == State::Open)
		{
			scale = std::max(PopOut(timer_ / kPopTime), 0.0f);
		}
		else if (state_ == State::Close)
		{
			const float t = std::clamp(timer_ / kCloseTime, 0.0f, 1.0f);
			scale = 1.0f - 0.3f * t;
			alpha = 1.0f - t;
		}
		Place(base_, kBase, scale, alpha, { 0.0f, 0.0f });
		base_.Draw();

		//セリフが変わったら、文字だけぷるんとふくらんで戻る
		const float bounceT = std::clamp(lineTimer_ / kLineBounceTime, 0.0f, 1.0f);
		const float bounce = kLineBounce * std::sin(bounceT * 3.14159265f) * (1.0f - bounceT);
		Place(lines_[line_], kLines[line_], scale * (1.0f + bounce), alpha, { 0.0f, 0.0f });
		lines_[line_].Draw();

		//「Aボタンでつぎ」はいつも出して、ふわふわ上下させる
		const Vector2 bob = { 0.0f, std::sin(lineTimer_ * kPressBobSpeed) * kPressBob };
		Place(pressA_, kPressA, scale, alpha, bob);
		pressA_.Draw();
	}
}
