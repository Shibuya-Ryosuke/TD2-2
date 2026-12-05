#include "TutorialGoal.h"
#include "../Config/TutorialGoalConfig.h"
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
			const float back = TutorialGoalConfig::kPopOvershoot;
			return 1.0f + (back + 1.0f) * t * t * t + back * t * t;
		}
	}

	//画像を読み込んで、位置と大きさと動きをParamEditorに出す
	void TutorialGoal::Initialize()
	{
		using namespace TutorialGoalConfig;
		sprite_.Load(kTexture, kPosition);
		sprite_.SetScale(kScale);
		sprite_.SetAlpha(0.0f);
		floatHeight_ = kFloatHeight;
		jellyAmount_ = kJellyAmount;
		state_ = State::Hidden;
		timer_ = 0.0f;
		time_ = 0.0f;
		jellyTimer_ = kJellyTime;
		lastBreakCount_ = 0;

		ParamEditor::BeginGroup("チュートリアルのめあて");
		sprite_.RegisterParams("ゆかをハンマーでたたこうの絵");
		ParamEditor::RegisterValue("ふわふわする長さ", &floatHeight_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("ぷるんの強さ", &jellyAmount_, 0.001f, 0.0f, 0.5f);
		ParamEditor::EndGroup();
	}

	//出すか引っこめるかを決めて、出てくる、ふわふわ、ぷるん、引っこむを重ねる
	void TutorialGoal::Update(bool isShown, int32_t breakCount, float deltaTime)
	{
		using namespace TutorialGoalConfig;
		timer_ += deltaTime;
		time_ += deltaTime;
		jellyTimer_ += deltaTime;
		if (isShown && state_ != State::Show)
		{
			state_ = State::Show;
			timer_ = 0.0f;
			time_ = 0.0f;
			jellyTimer_ = kJellyTime;
		}
		else if (!isShown && state_ == State::Show)
		{
			state_ = State::Hide;
			timer_ = 0.0f;
		}
		else if (state_ == State::Hide && timer_ >= kHideTime)
		{
			state_ = State::Hidden;
		}
		//出ている間に壊した数が増えたらぷるんとさせる
		if (state_ == State::Show && breakCount > lastBreakCount_)
		{
			jellyTimer_ = 0.0f;
		}
		lastBreakCount_ = breakCount;

		Vector2 offset = { 0.0f, 0.0f };
		float scaleRate = 1.0f;
		float alpha = 1.0f;
		if (state_ == State::Show)
		{
			//上から下りてきてぽよんと止まり、そのあとはふわふわ
			const float pop = PopOut(timer_ / kShowTime);
			offset.y = -kShowDrop * (1.0f - pop);
			scaleRate = 0.6f + 0.4f * pop;
			alpha = std::clamp(timer_ / (kShowTime * 0.4f), 0.0f, 1.0f);
			offset.y += std::sin(time_ * kFloatSpeed * 2.0f * std::numbers::pi_v<float>) * floatHeight_;
		}
		else if (state_ == State::Hide)
		{
			//少し縮みながら上へひゅっと引っこむ
			const float t = std::clamp(timer_ / kHideTime, 0.0f, 1.0f);
			offset.y = -kHideRise * t * t;
			scaleRate = 1.0f - 0.2f * t;
			alpha = 1.0f - t;
		}

		//壊すたびに横へ伸びて縦に縮むぷるんぷるん
		Vector2 stretch = { 1.0f, 1.0f };
		if (jellyTimer_ < kJellyTime)
		{
			const float wave = std::cos(jellyTimer_ * kJellyWave) * std::exp(-jellyTimer_ * kJellyFade) * jellyAmount_;
			stretch = { 1.0f + wave, 1.0f - wave };
		}

		sprite_.SetOffset(offset);
		sprite_.SetScaleRate(scaleRate);
		sprite_.SetStretch(stretch);
		sprite_.SetAlpha(alpha);
		sprite_.Update();
	}

	//出ている間と引っこむ途中だけ描く
	void TutorialGoal::Draw()
	{
		if (state_ == State::Hidden)
		{
			return;
		}
		sprite_.Draw();
	}
}
