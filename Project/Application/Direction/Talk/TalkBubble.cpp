#include "TalkBubble.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Input/GameInput.h"
#include <algorithm>
#include <cmath>
#include <numbers>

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

	//styleのふきだしと「Aボタンでつぎ」と全部のセリフの絵を読み、ずらす値をParamEditorに出す
	void TalkBubble::Initialize(const TalkConfig::TalkStyle& style)
	{
		style_ = &style;
		center_ = GetCenter(style.base);
		LoadImage(base_, style.base);
		LoadImage(pressA_, style.pressA);
		tail_.Load(style.base);
		const size_t count = std::min(style.lineCount, lines_.size());
		for (size_t i = 0; i < count; ++i)
		{
			LoadImage(lines_[i], style.lines[i]);
		}
		if (style.isAngry)
		{
			openTime_ = TalkConfig::kSlamTime;
			lineMoveTime_ = TalkConfig::kShakeTime;
		}
		offset_ = style.offset;
		RegisterParams();
		state_ = State::Hidden;
	}

	//ずらす値をParamEditorに出す
	void TalkBubble::RegisterParams()
	{
		ParamEditor::BeginGroup(style_->paramGroup);
		ParamEditor::RegisterValue("ふきだしの位置のずれ", &offset_, 1.0f, -1000.0f, 1000.0f);
		ParamEditor::RegisterValue("ふきだしの大きさ", &scale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::RegisterValue("セリフの位置のずれ", &lineOffset_, 1.0f, -500.0f, 500.0f);
		ParamEditor::RegisterValue("Aボタンでつぎの位置のずれ", &pressOffset_, 1.0f, -500.0f, 500.0f);
		ParamEditor::RegisterValue("出る秒数", &openTime_, 0.01f, 0.01f, 3.0f);
		ParamEditor::RegisterValue("消える秒数", &closeTime_, 0.01f, 0.01f, 3.0f);
		ParamEditor::RegisterValue("セリフが変わったときに動く秒数", &lineMoveTime_, 0.01f, 0.01f, 3.0f);
		ParamEditor::RegisterValue("Aを受けつけるまでの秒数", &inputDelay_, 0.01f, 0.0f, 3.0f);
		ParamEditor::EndGroup();
	}

	//絵を読んで、描いてある所だけ切り出して、もとの絵と同じ所に置く
	void TalkBubble::LoadImage(UiSprite& sprite, const TalkConfig::TalkImage& image) const
	{
		sprite.Load(image.path, GetCenter(image), Anchor::Center);
		sprite.SetCrop(image.leftTop, image.rightBottom);
		sprite.SetAlpha(0.0f);
	}

	//first番目からcount個のセリフを読み始める
	void TalkBubble::Begin(size_t first, size_t count)
	{
		const size_t lastIndex = std::min(style_->lineCount, lines_.size()) - 1;
		first_ = std::min(first, lastIndex);
		line_ = first_;
		last_ = std::min(first_ + std::max(count, static_cast<size_t>(1)) - 1, lastIndex);
		lineTimer_ = 0.0f;
		placement_.Reset();
		SetState(State::Open);
		PlayLineVoice();
	}

	void TalkBubble::PlayLineVoice() const
	{
		const char* voice = style_->lines[line_].voice;
		if (voice == nullptr)
		{
			voice = style_->defaultVoice;
		}
		if (voice != nullptr)
		{
			Audio::PlaySE(voice, SoundConfig::kSeVolume);
		}
	}

	//話す人の頭の上へふきだしを寄せる
	void TalkBubble::Follow(const Camera& camera, const TalkTarget& speaker, const TalkTarget* other, bool isBelow, float deltaTime)
	{
		if (state_ == State::Hidden)
		{
			return;
		}
		const Vector2 size = (style_->base.rightBottom - style_->base.leftTop) * scale_;
		//下に出すときは、ふきだしの種類ごとに決めた割合だけもう1人の方へ寄せる
		float toward = 0.0f;
		if (isBelow)
		{
			toward = style_->belowToward;
		}
		placement_.Follow(camera, speaker, other, nullptr, size, isBelow, toward, deltaTime);
	}

	//ふきだしを変える
	void TalkBubble::SetState(State state)
	{
		state_ = state;
		timer_ = 0.0f;
	}

	//出たらAを待ち、Aで次のセリフへ、最後ならしゅっと消す
	bool TalkBubble::Update(float deltaTime)
	{
		if (state_ == State::Hidden)
		{
			return false;
		}
		timer_ += deltaTime;
		lineTimer_ += deltaTime;
		//ボスはバンと縮んだあとのぷるんが収まるまで出ている途中にする
		float openEnd = openTime_;
		if (style_->isAngry)
		{
			openEnd += TalkConfig::kSpringSettleTime;
		}
		if (state_ == State::Open && timer_ >= openEnd)
		{
			SetState(State::Show);
		}
		if (state_ != State::Close && lineTimer_ >= inputDelay_ && GameInput::IsEnterTriggered())
		{
			Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
			if (line_ < last_)
			{
				++line_;
				lineTimer_ = 0.0f;
				PlayLineVoice();
			}
			else
			{
				SetState(State::Close);
			}
			return false;
		}
		if (state_ == State::Close && timer_ >= closeTime_)
		{
			SetState(State::Hidden);
			return true;
		}
		return false;
	}

	//出ている途中の大きさ。プレイヤーはぽよん、ボスは大きい所からバンと縮んでぷるん
	float TalkBubble::GetOpenScale() const
	{
		using namespace TalkConfig;
		if (state_ == State::Close)
		{
			const float t = std::clamp(timer_ / closeTime_, 0.0f, 1.0f);
			return 1.0f - 0.3f * t;
		}
		if (state_ != State::Open)
		{
			return 1.0f;
		}
		if (!style_->isAngry)
		{
			return std::max(PopOut(timer_ / openTime_), 0.0f);
		}
		if (timer_ < openTime_)
		{
			const float t = timer_ / openTime_;
			return kSlamStartScale + (1.0f - kSlamSquash - kSlamStartScale) * t * t;
		}
		const float after = timer_ - openTime_;
		return 1.0f - kSlamSquash * std::exp(-kSpringDamping * after) * std::cos(kSpringSpeed * after);
	}

	//ボスのセリフが変わったときと出た瞬間に、だんだん弱まりながらガタガタ揺れる
	Vector2 TalkBubble::GetShake() const
	{
		if (!style_->isAngry)
		{
			return { 0.0f, 0.0f };
		}
		const float t = lineTimer_;
		const float fade = std::max(1.0f - t / lineMoveTime_, 0.0f);
		const float power = TalkConfig::kShake * fade * fade;
		return { std::sin(t * 90.0f) * power, std::cos(t * 77.0f) * power };
	}

	//絵をふきだしのまん中を中心にscaleの大きさにして、moveだけずらし、濃さalphaで置く
	void TalkBubble::Place(UiSprite& sprite, const TalkConfig::TalkImage& image, float scale, float alpha, const Vector2& move) const
	{
		const Vector2 fromCenter = GetCenter(image) - center_;
		sprite.SetScaleRate(scale);
		sprite.SetOffset(fromCenter * (scale - 1.0f) + move);
		sprite.SetAlpha(alpha);
		sprite.Update();
	}

	//ふきだしと今のセリフと「Aボタンでつぎ」を描く
	void TalkBubble::Draw()
	{
		//頭の上の置き場所が決まるまでは描かない
		if (state_ == State::Hidden || !placement_.IsPlaced())
		{
			return;
		}
		const float scale = scale_ * GetOpenScale();
		float alpha = 1.0f;
		if (state_ == State::Close)
		{
			alpha = 1.0f - std::clamp(timer_ / closeTime_, 0.0f, 1.0f);
		}
		//絵の中のふきだしのまん中を、頭の上の置き場所へ動かす
		const Vector2 move = placement_.GetCenter() - center_ + offset_ + GetShake();
		//しっぽの丸を、ふきだしの後ろに話す人へ向けて並べる
		const Vector2 drawnCenter = center_ + move;
		const Vector2 half = (style_->base.rightBottom - style_->base.leftTop) * (scale * 0.5f);
		tail_.Place(drawnCenter, half, placement_.GetSpeakerRect(), alpha);
		tail_.Draw();
		Place(base_, style_->base, scale, alpha, move);
		base_.Draw();

		//プレイヤーはセリフが変わったら文字だけぷるんとふくらんで戻る
		float bounce = 0.0f;
		if (!style_->isAngry)
		{
			const float t = std::clamp(lineTimer_ / lineMoveTime_, 0.0f, 1.0f);
			bounce = TalkConfig::kLineBounce * std::sin(t * std::numbers::pi_v<float>) * (1.0f - t);
		}
		const TalkConfig::TalkImage& line = style_->lines[line_];
		const float lineScale = scale * (1.0f + bounce) * style_->lineScale;
		Vector2 lineMove = move + lineOffset_ * scale;
		if (style_->centerLine)
		{
			lineMove += (center_ - GetCenter(line)) * lineScale;
		}
		Place(lines_[line_], line, lineScale, alpha, lineMove);
		lines_[line_].Draw();

		//「Aボタンでつぎ」はいつも右下に出して、ふわふわ上下させる
		const Vector2 bob = { 0.0f, std::sin(lineTimer_ * TalkConfig::kPressBobSpeed) * TalkConfig::kPressBob };
		Place(pressA_, style_->pressA, scale, alpha, move + pressOffset_ * scale + bob);
		pressA_.Draw();
	}
}
