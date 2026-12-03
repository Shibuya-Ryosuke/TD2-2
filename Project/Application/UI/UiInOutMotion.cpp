#include "UiInOutMotion.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//動きの値をParamEditorの今のグループの中に出す
	void UiInOutMotion::RegisterParams()
	{
		ParamEditor::BeginGroup("出てくる・飛んでいく動き");
		ParamEditor::RegisterValue("次の部品が遅れる秒数", &stagger_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("上からおりてくる長さ", &dropHeight_, 1.0f, 0.0f, 3000.0f);
		ParamEditor::RegisterValue("おりて着くまでの秒数", &dropTime_, 0.01f, 0.01f, 5.0f);
		ParamEditor::RegisterValue("着いたときにつぶれる割合", &jellyPower_, 0.01f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("ぽよんぽよんが収まる速さ", &jellyFade_, 0.1f, 0.0f, 50.0f);
		ParamEditor::RegisterValue("ぽよんぽよんの速さ", &jellyWave_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("選べるようになるまでの秒数", &readyTime_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("飛ぶ前にためる秒数", &pullTime_, 0.01f, 0.01f, 5.0f);
		ParamEditor::RegisterValue("ためるときに右へずれる長さ", &pullDistance_, 0.5f, 0.0f, 500.0f);
		ParamEditor::RegisterValue("ためるときに横につぶれる割合", &pullSquash_, 0.01f, 0.0f, 1.0f);
		ParamEditor::RegisterValue("左へ飛んで出ていく秒数", &flyTime_, 0.01f, 0.01f, 5.0f);
		ParamEditor::RegisterValue("左へ飛ぶ長さ", &flyDistance_, 1.0f, 0.0f, 5000.0f);
		ParamEditor::RegisterValue("飛ぶときに横へのびる割合", &flyStretch_, 0.01f, 0.0f, 3.0f);
		ParamEditor::RegisterValue("飛びながらぷるぷるする速さ", &flyWobble_, 0.1f, 0.0f, 100.0f);
		ParamEditor::EndGroup();
	}

	//出ていない所へ戻す
	void UiInOutMotion::Reset(int32_t itemCount)
	{
		state_ = State::Hidden;
		timer_ = 0.0f;
		itemCount_ = std::max(1, itemCount);
	}

	//まだ出ていなければ、上から出てくるのを始める
	void UiInOutMotion::Appear()
	{
		if (state_ != State::Hidden)
		{
			return;
		}
		state_ = State::Appear;
		timer_ = 0.0f;
	}

	//出ていれば、左へ飛んでいくのを始める
	void UiInOutMotion::Leave()
	{
		if (state_ != State::Appear)
		{
			return;
		}
		state_ = State::Leave;
		timer_ = 0.0f;
	}

	//動きを進めて、いちばん遅れて動く部品まで飛んでいったら終わる
	void UiInOutMotion::Update(float deltaTime)
	{
		timer_ += deltaTime;
		const float lastStart = stagger_ * static_cast<float>(itemCount_ - 1);
		if (state_ == State::Leave && timer_ >= lastStart + pullTime_ + flyTime_)
		{
			state_ = State::Gone;
		}
	}

	//出てきて選べるか
	bool UiInOutMotion::IsReady() const
	{
		return state_ == State::Appear && timer_ >= readyTime_;
	}

	//index番目の部品が上からおりて着いたか
	bool UiInOutMotion::HasLanded(int32_t index) const
	{
		if (state_ == State::Leave || state_ == State::Gone)
		{
			return true;
		}
		if (state_ != State::Appear)
		{
			return false;
		}
		return timer_ - stagger_ * static_cast<float>(index) >= dropTime_;
	}

	//描くか
	bool UiInOutMotion::IsVisible() const
	{
		return state_ == State::Appear || state_ == State::Leave;
	}

	//上から速くなりながらおりてきて、着いたら縦につぶれて横にふくらみ、ぽよんぽよんと戻る
	void UiInOutMotion::MakeAppear(float time, Vector2& offset, Vector2& scale) const
	{
		if (time < dropTime_)
		{
			const float t = std::max(time / dropTime_, 0.0f);
			offset = { 0.0f, -dropHeight_ * (1.0f - t * t) };
			scale = { 0.9f, 1.1f };
			return;
		}
		const float after = time - dropTime_;
		const float jelly = jellyPower_ * std::exp(-after * jellyFade_) * std::cos(after * jellyWave_);
		offset = { 0.0f, 0.0f };
		scale = { 1.0f + jelly, 1.0f - jelly };
	}

	//右へぎゅっとためて横につぶれ、それから左へ速くなりながら横にびよーんとのびて、縦にぷるぷるしながら飛んでいく
	void UiInOutMotion::MakeLeave(float time, Vector2& offset, Vector2& scale) const
	{
		if (time < pullTime_)
		{
			const float t = std::sin(std::max(time / pullTime_, 0.0f) * std::numbers::pi_v<float> * 0.5f);
			offset = { pullDistance_ * t, 0.0f };
			scale = { 1.0f - pullSquash_ * t, 1.0f + pullSquash_ * t };
			return;
		}
		const float t = std::min((time - pullTime_) / flyTime_, 1.0f);
		const float stretch = flyStretch_ * std::sin(t * std::numbers::pi_v<float>);
		const float wobble = 0.1f * std::sin(time * flyWobble_) * (1.0f - t);
		offset = { pullDistance_ * (1.0f - t) - flyDistance_ * t * t, 0.0f };
		scale = { 1.0f + stretch, 1.0f - stretch * 0.4f + wobble };
	}

	//index番目の部品は少し遅れて動く
	void UiInOutMotion::Make(int32_t index, Vector2& offset, Vector2& scale) const
	{
		const float time = timer_ - stagger_ * static_cast<float>(index);
		offset = { 0.0f, 0.0f };
		scale = { 1.0f, 1.0f };
		if (state_ == State::Appear)
		{
			if (time < 0.0f)
			{
				offset = { 0.0f, -dropHeight_ };
				return;
			}
			MakeAppear(time, offset, scale);
		}
		else if (state_ == State::Leave)
		{
			if (time < 0.0f)
			{
				return;
			}
			MakeLeave(time, offset, scale);
		}
	}
}
