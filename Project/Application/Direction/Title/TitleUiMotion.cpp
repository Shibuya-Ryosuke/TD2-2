#include "TitleUiMotion.h"
#include "../../Config/TitleConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//出ていない所へ戻す
	void TitleUiMotion::Reset()
	{
		state_ = State::Hidden;
		timer_ = 0.0f;
	}

	//まだ出ていなければ、上から出てくるのを始める
	void TitleUiMotion::Appear()
	{
		if (state_ != State::Hidden)
		{
			return;
		}
		state_ = State::Appear;
		timer_ = 0.0f;
	}

	//出ていれば、左へ飛んでいくのを始める
	void TitleUiMotion::Leave()
	{
		if (state_ != State::Appear)
		{
			return;
		}
		state_ = State::Leave;
		timer_ = 0.0f;
	}

	//動きを進めて、2つとも飛んでいったら終わる
	void TitleUiMotion::Update(float deltaTime)
	{
		using namespace TitleConfig;
		timer_ += deltaTime;
		if (state_ == State::Leave && timer_ >= kUiStagger + kUiPullTime + kUiFlyTime)
		{
			state_ = State::Gone;
		}
	}

	//出てきてボタンを選べるか
	bool TitleUiMotion::IsReady() const
	{
		return state_ == State::Appear && timer_ >= TitleConfig::kUiReadyTime;
	}

	//描くか
	bool TitleUiMotion::IsVisible() const
	{
		return state_ == State::Appear || state_ == State::Leave;
	}

	//上から速くなりながらおりてきて、着いたら縦につぶれて横にふくらみ、ぽよんぽよんと戻る
	void TitleUiMotion::MakeAppear(float time, Vector2& offset, Vector2& scale) const
	{
		using namespace TitleConfig;
		if (time < kUiDropTime)
		{
			const float t = std::max(time / kUiDropTime, 0.0f);
			offset = { 0.0f, -kUiDropHeight * (1.0f - t * t) };
			scale = { 0.9f, 1.1f };
			return;
		}
		const float after = time - kUiDropTime;
		const float jelly = kUiJellyPower * std::exp(-after * kUiJellyFade) * std::cos(after * kUiJellyWave);
		offset = { 0.0f, 0.0f };
		scale = { 1.0f + jelly, 1.0f - jelly };
	}

	//右へぎゅっとためて横につぶれ、それから左へ速くなりながら横にびよーんとのびて、縦にぷるぷるしながら飛んでいく
	void TitleUiMotion::MakeLeave(float time, Vector2& offset, Vector2& scale) const
	{
		using namespace TitleConfig;
		if (time < kUiPullTime)
		{
			const float t = std::sin(std::max(time / kUiPullTime, 0.0f) * std::numbers::pi_v<float> * 0.5f);
			offset = { kUiPullDistance * t, 0.0f };
			scale = { 1.0f - kUiPullSquash * t, 1.0f + kUiPullSquash * t };
			return;
		}
		const float t = std::min((time - kUiPullTime) / kUiFlyTime, 1.0f);
		const float stretch = kUiFlyStretch * std::sin(t * std::numbers::pi_v<float>);
		const float wobble = 0.1f * std::sin(time * kUiFlyWobble) * (1.0f - t);
		offset = { kUiPullDistance * (1.0f - t) - kUiFlyDistance * t * t, 0.0f };
		scale = { 1.0f + stretch, 1.0f - stretch * 0.4f + wobble };
	}

	//index番目のボタンは少し遅れて動く
	void TitleUiMotion::Make(int32_t index, Vector2& offset, Vector2& scale) const
	{
		const float time = timer_ - TitleConfig::kUiStagger * static_cast<float>(index);
		offset = { 0.0f, 0.0f };
		scale = { 1.0f, 1.0f };
		if (state_ == State::Appear)
		{
			if (time < 0.0f)
			{
				offset = { 0.0f, -TitleConfig::kUiDropHeight };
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
