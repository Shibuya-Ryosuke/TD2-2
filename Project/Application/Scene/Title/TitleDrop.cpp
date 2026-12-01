#include "TitleDrop.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "TitlePoses.h"
#include "../Showcase/ShowcasePoses.h"
#include "../../Config/ShowcaseConfig.h"
#include "../../Config/TitleConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kRadToDeg = 180.0f / std::numbers::pi_v<float>; //ラジアンから度へ

		//流れの区切りの秒数
		constexpr float kWalkStart = TitleConfig::kTurnTime;
		constexpr float kSlipStart = kWalkStart + TitleConfig::kWalkTime;
		constexpr float kFallStart = kSlipStart + TitleConfig::kSlipTime;
		constexpr float kDropStart = kSlipStart + TitleConfig::kSlipTime * TitleConfig::kSlipDropRatio;

		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float c = std::clamp(t, 0.0f, 1.0f);
			return c * c * (3.0f - 2.0f * c);
		}

		//aからbへ近いほうに回る度
		float TurnBetween(float a, float b, float t)
		{
			const float delta = std::fmod(b - a + 540.0f, 360.0f) - 180.0f;
			return a + delta * t;
		}
	}

	//プレイヤーを作って、お城へ歩く向きを決める
	void TitleDrop::Initialize()
	{
		rig_.Initialize();

		//待つときはカメラの方から少しお城の方を向いて、歩くときはお城へまっすぐ
		feet_ = TitleConfig::kPlayer;
		const Vector3 toEye = TitleConfig::kEye - feet_;
		idleYaw_ = std::atan2(toEye.x, toEye.z) * kRadToDeg - TitleConfig::kIdleFaceTurn;
		Vector3 toward = TitleConfig::kCastle.position - feet_;
		toward.y = 0.0f;
		walkDirection_ = Normalize(toward);
		walkYaw_ = std::atan2(walkDirection_.x, walkDirection_.z) * kRadToDeg;

		timer_ = 0.0f;
		startTimer_ = 0.0f;
		playerVelocityY_ = 0.0f;
		isStarted_ = false;
		Update(0.0f);
	}

	//お城へ歩き始める
	void TitleDrop::Start()
	{
		if (isStarted_)
		{
			return;
		}
		isStarted_ = true;
		startTimer_ = 0.0f;
	}

	//頭から落ち始める秒数
	float TitleDrop::GetFallStartTime()
	{
		return kFallStart;
	}

	//今の流れの姿勢で、呼吸、ぴょんとお城を向く、スキップ、つるっ、頭から落ちて前回りで仰向けになり足ぱたぱた
	RigPose TitleDrop::MakePose(float& yaw) const
	{
		yaw = walkYaw_;
		const float time = startTimer_;
		if (!isStarted_)
		{
			yaw = idleYaw_;
			return ShowcasePoses::BreathePose(timer_, false);
		}

		//うれしそうにぴょんと跳ねながらお城の方を向く
		if (time < kWalkStart)
		{
			const float t = Smooth(time / TitleConfig::kTurnTime);
			yaw = TurnBetween(idleYaw_, walkYaw_, t);
			RigPose pose = LerpPose(ShowcasePoses::BreathePose(timer_, false), ShowcasePoses::SkipPose(0.0f, false), t);
			pose.bob += 0.35f * std::sin(t * std::numbers::pi_v<float>);
			return pose;
		}
		if (time < kSlipStart)
		{
			return ShowcasePoses::SkipPose(time - kWalkStart, false);
		}

		//ふちで前の足がつるっとすべって、前へつんのめる
		if (time < kFallStart)
		{
			return LerpPose(ShowcasePoses::SkipPose(kSlipStart - kWalkStart, false), TitlePoses::SlipPose(timer_), Smooth((time - kSlipStart) / (TitleConfig::kSlipTime * 0.5f)));
		}

		//頭から落ちて、少ししたら頭を下へ前回りにくるっと回って、仰向けで足をぱたぱたさせる
		const float flipStart = kFallStart + TitleConfig::kFlipDelay;
		if (time < flipStart)
		{
			return LerpPose(TitlePoses::SlipPose(timer_), TitlePoses::HeadFirstPose(timer_), Smooth((time - kFallStart) / TitleConfig::kHeadFirstTime));
		}
		RigPose supine = TitlePoses::SupinePose(timer_);
		supine.bodyTilt -= 360.0f;
		return LerpPose(TitlePoses::HeadFirstPose(timer_), supine, Smooth((time - flipStart) / TitleConfig::kFlipTime));
	}

	//歩く、すべる、落ちる足元
	void TitleDrop::UpdateFeet(float deltaTime)
	{
		const float time = startTimer_;
		const Vector3 start = TitleConfig::kPlayer;
		if (time < kWalkStart)
		{
			feet_ = start;
			return;
		}

		//スキップで同じ速さで進んで、ふちでつるっとすべる間に前へ出てふちの外へ
		const float walk = std::min((time - kWalkStart) / TitleConfig::kWalkTime, 1.0f);
		const float slip = std::clamp((time - kSlipStart) / TitleConfig::kSlipTime, 0.0f, 1.0f);
		const float distance = TitleConfig::kWalkDistance * walk + TitleConfig::kSlipSlide * (1.0f - (1.0f - slip) * (1.0f - slip));
		const float y = feet_.y;
		feet_ = start + walkDirection_ * distance;
		feet_.y = y;

		//すべり始めて少ししたら、目で追える速さまでで落ちていく
		if (time >= kDropStart)
		{
			playerVelocityY_ = std::max(playerVelocityY_ - TitleConfig::kPlayerGravity * deltaTime, -TitleConfig::kPlayerMaxFallSpeed);
			feet_.y += playerVelocityY_ * deltaTime;
		}
	}

	//呼吸か、スタートしてから落ちるまでを1フレーム進める
	void TitleDrop::Update(float deltaTime)
	{
		timer_ += deltaTime;
		if (isStarted_)
		{
			const float before = startTimer_;
			startTimer_ += deltaTime;
			if (before < kFallStart && startTimer_ >= kFallStart)
			{
				Audio::PlaySE(SoundConfig::kPlayerFall, SoundConfig::kSeVolume);
			}
			UpdateFeet(deltaTime);
		}
		float yaw = 0.0f;
		const RigPose pose = MakePose(yaw);
		rig_.Apply(pose, feet_, yaw, ShowcaseConfig::kPlayerScale);
	}

	//プレイヤーを描く
	void TitleDrop::Draw()
	{
		rig_.Draw();
	}
}
