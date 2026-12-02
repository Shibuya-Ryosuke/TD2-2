#include "TitleIntro.h"
#include "../Showcase/ShowcasePoses.h"
#include "../../Config/TitleConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//最初から始める
	void TitleIntro::Initialize()
	{
		timer_ = 0.0f;
		fadeStart_ = -1.0f;
		fadeTime_ = TitleConfig::kIntroFadeTime;
	}

	//スキップで進んで、門を越えたら暗くなり始める
	void TitleIntro::Update(float deltaTime)
	{
		timer_ += deltaTime;
		if (fadeStart_ < 0.0f && GetFeet().z >= TitleConfig::kIntroGateZ)
		{
			fadeStart_ = timer_;
			fadeTime_ = TitleConfig::kIntroFadeTime;
		}
	}

	//まだ暗くなっていなければ、短い時間で真っ黒にする
	void TitleIntro::Skip()
	{
		if (fadeStart_ >= 0.0f)
		{
			return;
		}
		fadeStart_ = timer_;
		fadeTime_ = TitleConfig::kSkipFadeTime;
	}

	//同じ速さでお城の方へ進んだ足元
	Vector3 TitleIntro::GetFeet() const
	{
		const float walk = std::min(timer_ / TitleConfig::kIntroWalkTime, 1.0f);
		return TitleConfig::kIntroStart + Vector3{ 0.0f, 0.0f, TitleConfig::kIntroWalkDistance * walk };
	}

	//お城の方を向いてスキップし、門の先まで来たら呼吸で止まる
	RigPose TitleIntro::MakePose(Vector3& feet, float& yaw) const
	{
		feet = GetFeet();
		yaw = 0.0f;
		if (timer_ < TitleConfig::kIntroWalkTime)
		{
			return ShowcasePoses::SkipPose(timer_, false);
		}
		return ShowcasePoses::BreathePose(timer_, false);
	}

	//プレイヤーの背中の少し上から、お城の門の上を見上げる
	void TitleIntro::MakeCamera(Vector3& eye, Vector3& target) const
	{
		Vector3 feet = GetFeet();
		feet.y = 0.0f;
		eye = feet + TitleConfig::kIntroEyeOffset;
		target = TitleConfig::kIntroTarget;
	}

	//暗くなり始めてからの割合
	float TitleIntro::GetFadeAlpha() const
	{
		if (fadeStart_ < 0.0f)
		{
			return 0.0f;
		}
		return std::clamp((timer_ - fadeStart_) / fadeTime_, 0.0f, 1.0f);
	}

	//真っ黒になってから少し待ち終わったか
	bool TitleIntro::IsFinished() const
	{
		return fadeStart_ >= 0.0f && timer_ - fadeStart_ >= fadeTime_ + TitleConfig::kIntroHoldTime;
	}
}
