#include "StuckTalk.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/TalkConfig.h"
#include "../../../Engine/Audio/Audio.h"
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

		//絵を読んで描いてある所だけ切り出し、まん中を基準に置けるようにする
		void LoadCropped(UiSprite& sprite, const TalkConfig::TalkImage& image)
		{
			sprite.Load(image.path, { 0.0f, 0.0f }, Anchor::Center);
			sprite.SetCrop(image.leftTop, image.rightBottom);
			sprite.SetAlpha(0.0f);
		}
	}

	//ふきだしとひとりごとの絵を読み、大きさをParamEditorに出す
	void StuckTalk::Initialize()
	{
		LoadCropped(base_, TalkConfig::kPlayerBase);
		LoadCropped(noMoveLine_, TalkConfig::kStuckLine);
		LoadCropped(separatedLine_, TalkConfig::kStuckSeparatedLine);
		LoadCropped(bokobokoLine_, TalkConfig::kBokobokoLine);
		tail_.Load(TalkConfig::kPlayerBase);
		ParamEditor::BeginGroup("セリフ 詰み");
		ParamEditor::RegisterValue("ふきだしの大きさ", &scale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::EndGroup();
		state_ = State::Hidden;
		timer_ = 0.0f;
	}

	//ぽよんと出し始める
	void StuckTalk::Show(Line line)
	{
		currentLine_ = line;
		state_ = State::Show;
		timer_ = 0.0f;
		placement_.Reset();
		Audio::PlaySE(SoundConfig::kPlayerVoice, SoundConfig::kSeVolume);
	}

	//出ているときだけ、ぱちんとはじけて消し始める
	void StuckTalk::Burst()
	{
		if (state_ != State::Show)
		{
			return;
		}
		state_ = State::Burst;
		timer_ = 0.0f;
	}

	//すぐに消す
	void StuckTalk::HideNow()
	{
		state_ = State::Hidden;
		timer_ = 0.0f;
	}

	//1フレーム進めて、プレイヤーの頭の上へ寄せる
	void StuckTalk::Update(float deltaTime, const StageCamera& camera, const TalkTarget& player, const TalkTarget& boss, const std::vector<UiRect>& ui)
	{
		if (state_ == State::Hidden)
		{
			return;
		}
		timer_ += deltaTime;
		if (state_ == State::Burst && timer_ >= TalkConfig::kStuckBurstTime)
		{
			HideNow();
			return;
		}
		const TalkConfig::TalkImage& image = TalkConfig::kPlayerBase;
		const Vector2 size = (image.rightBottom - image.leftTop) * scale_;
		if (currentLine_ == Line::Bokoboko)
		{
			placement_.PlaceAbove(camera, player, size * GetScale(), TalkConfig::kBokobokoHeadGap);
			return;
		}
		placement_.Follow(camera, player, &boss, &ui, size, false, 0.0f, deltaTime);
	}

	//出るときはぽよん、はじけるときはふくらむ
	float StuckTalk::GetScale() const
	{
		if (state_ == State::Burst)
		{
			const float t = std::clamp(timer_ / TalkConfig::kStuckBurstTime, 0.0f, 1.0f);
			return 1.0f + TalkConfig::kStuckBurstScale * std::sqrt(t);
		}
		return std::max(PopOut(timer_ / TalkConfig::kStuckPopTime), 0.0f);
	}

	//はじけるときだけ消えていく
	float StuckTalk::GetAlpha() const
	{
		if (state_ == State::Burst)
		{
			return 1.0f - std::clamp(timer_ / TalkConfig::kStuckBurstTime, 0.0f, 1.0f);
		}
		return 1.0f;
	}

	//ふきだしと、あせってぷるぷるするひとりごとを描く
	void StuckTalk::Draw()
	{
		if (state_ == State::Hidden || !placement_.IsPlaced())
		{
			return;
		}
		const float scale = scale_ * GetScale();
		const float alpha = GetAlpha();
		const Vector2 center = placement_.GetCenter();
		//しっぽの丸を、ふきだしの後ろにプレイヤーへ向けて並べる
		const TalkConfig::TalkImage& image = TalkConfig::kPlayerBase;
		tail_.Place(center, (image.rightBottom - image.leftTop) * (scale * 0.5f), placement_.GetSpeakerRect(), alpha);
		tail_.Draw();
		base_.SetScaleRate(scale);
		base_.SetOffset(center);
		base_.SetAlpha(alpha);
		base_.Update();
		base_.Draw();

		const bool isBokoboko = currentLine_ == Line::Bokoboko;
		const float shiver = isBokoboko ? 0.0f : TalkConfig::kStuckShiver * std::sin(timer_ * TalkConfig::kStuckShiverSpeed);
		const Vector2 lineCenter = center + Vector2{ shiver, -TalkConfig::kStuckLineRise * scale };
		UiSprite& stuckLine = currentLine_ == Line::Separated ? separatedLine_ : noMoveLine_;
		UiSprite& text = isBokoboko ? bokobokoLine_ : stuckLine;
		text.SetScaleRate(scale);
		text.SetOffset(lineCenter);
		text.SetAlpha(alpha);
		text.Update();
		text.Draw();
	}
}
