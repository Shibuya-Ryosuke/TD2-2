#include "TitleLogo.h"
#include "../Config/TitleLogoConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//画像を読み込んで、位置と動きをParamEditorに出す
	void TitleLogo::Initialize()
	{
		using namespace TitleLogoConfig;
		sprite_.SetScale(kScale);
		sprite_.Load(kTexture, kPosition);
		time_ = 0.0f;
		floatHeight_ = kFloatHeight;
		floatSpeed_ = kFloatSpeed;
		swayAngle_ = kSwayAngle;
		swaySpeed_ = kSwaySpeed;
		hopInterval_ = kHopInterval;
		hopTime_ = kHopTime;
		hopHeight_ = kHopHeight;
		hopSquash_ = kHopSquash;

		ParamEditor::BeginGroup("タイトルロゴ");
		sprite_.RegisterParams("ロゴの絵");
		ParamEditor::RegisterValue("ふわふわする長さ", &floatHeight_, 0.1f, 0.0f, 200.0f);
		ParamEditor::RegisterValue("1秒にふわふわする回数", &floatSpeed_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("ゆらゆら傾く角度", &swayAngle_, 0.001f, 0.0f, 0.5f);
		ParamEditor::RegisterValue("1秒にゆらゆらする回数", &swaySpeed_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("ぴょこんの間の秒数", &hopInterval_, 0.01f, 0.5f, 30.0f);
		ParamEditor::RegisterValue("ぴょこんの秒数", &hopTime_, 0.01f, 0.05f, 2.0f);
		ParamEditor::RegisterValue("ぴょこんの高さ", &hopHeight_, 0.1f, 0.0f, 300.0f);
		ParamEditor::RegisterValue("ぴょこんでつぶれる割合", &hopSquash_, 0.001f, 0.0f, 0.5f);
		ParamEditor::EndGroup();
	}

	//はじめると同じ0番目の動きで出てきてはけていき、出てきてからはふわふわとぴょこんを重ねる
	void TitleLogo::Update(const UiInOutMotion& motion, float deltaTime)
	{
		Vector2 offset{};
		Vector2 stretch{};
		motion.Make(0, offset, stretch);
		Vector2 idleOffset{};
		Vector2 idleStretch = { 1.0f, 1.0f };
		float tilt = 0.0f;
		//上からおりて着いてから、ふわふわを始める。はけていく間もそのまま続けて、急に止まらないようにする
		const bool isAppeared = motion.GetState() == UiInOutMotion::State::Appear && motion.HasLanded(0);
		if (isAppeared || motion.GetState() == UiInOutMotion::State::Leave)
		{
			time_ += deltaTime;
			MakeIdle(idleOffset, idleStretch, tilt);
		}
		else if (motion.GetState() == UiInOutMotion::State::Hidden)
		{
			time_ = 0.0f;
		}
		sprite_.SetOffset(offset + idleOffset);
		sprite_.SetStretch({ stretch.x * idleStretch.x, stretch.y * idleStretch.y });
		sprite_.SetRotateOffset(tilt);
		sprite_.Update();
	}

	//ふわふわとぴょこんのずらしと伸び縮みと傾き
	void TitleLogo::MakeIdle(Vector2& offset, Vector2& stretch, float& tilt) const
	{
		using namespace TitleLogoConfig;
		const float pi2 = std::numbers::pi_v<float> * 2.0f;
		//ふわふわ上下して、ゆらゆら左右に傾く。着いた所から始まるようにsinを0からにする
		offset.y = -std::sin(time_ * floatSpeed_ * pi2) * floatHeight_;
		tilt = std::sin(time_ * swaySpeed_ * pi2) * swayAngle_;

		//ぴょこんは、ためて縮み、跳ねて縦にのび、着いたらぷるんぷるんして収まる
		const float cycle = std::fmod(time_, hopInterval_);
		const float hopStart = hopInterval_ - hopTime_;
		float squash = 0.0f;
		if (cycle >= hopStart)
		{
			const float t = (cycle - hopStart) / hopTime_;
			offset.y -= std::sin(t * std::numbers::pi_v<float>) * hopHeight_;
			if (t < 0.2f)
			{
				squash = hopSquash_ * std::sin(t / 0.2f * std::numbers::pi_v<float>);
			}
			else
			{
				squash = -hopSquash_ * 0.6f * std::sin((t - 0.2f) / 0.8f * std::numbers::pi_v<float>);
			}
		}
		else if (time_ > hopInterval_)
		{
			//前のぴょこんで着いてからのぷるんぷるん
			squash = hopSquash_ * std::exp(-cycle * kJellyFade) * std::cos(cycle * kJellyWave);
		}
		stretch = { 1.0f + squash, 1.0f - squash };
	}

	//はじめるとやめると同じで、出てくる前とはけたあとは描かない
	void TitleLogo::Draw(const UiInOutMotion& motion)
	{
		if (!motion.IsVisible())
		{
			return;
		}
		sprite_.Draw();
	}
}
