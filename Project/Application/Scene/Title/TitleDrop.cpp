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
		constexpr float kStumbleStart = kWalkStart + TitleConfig::kWalkTime;
		constexpr float kFlopStart = kStumbleStart + TitleConfig::kStumbleTime;
		constexpr float kLieStart = kFlopStart + TitleConfig::kFlopTime;
		constexpr float kFadeStart = kLieStart + TitleConfig::kLieTime;
		constexpr float kFallStart = kFadeStart + TitleConfig::kFadeTime * TitleConfig::kFallRatio;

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

	//プレイヤーを作って、雲の道の先へ歩く向きを決める
	void TitleDrop::Initialize()
	{
		rig_.Initialize();

		//待つときはカメラの方から少し道の方を向いて、歩くときは道の先へまっすぐ
		feet_ = TitleConfig::kPlayer;
		const Vector3 toEye = TitleConfig::kEye - feet_;
		idleYaw_ = std::atan2(toEye.x, toEye.z) * kRadToDeg - TitleConfig::kIdleFaceTurn;
		Vector3 toward = TitleConfig::kWalkToward - feet_;
		toward.y = 0.0f;
		walkDirection_ = Normalize(toward);
		walkYaw_ = std::atan2(walkDirection_.x, walkDirection_.z) * kRadToDeg;

		timer_ = 0.0f;
		startTimer_ = 0.0f;
		playerVelocityY_ = 0.0f;
		isStarted_ = false;
		Update(0.0f);
	}

	//雲の道を歩き始める
	void TitleDrop::Start()
	{
		if (isStarted_)
		{
			return;
		}
		isStarted_ = true;
		startTimer_ = 0.0f;
	}

	//雲が薄れ始める秒数
	float TitleDrop::GetFadeStartTime()
	{
		return kFadeStart;
	}

	//落ち始める秒数
	float TitleDrop::GetFallStartTime()
	{
		return kFallStart;
	}

	//ばたっと倒れて雲に穴があく所で、うつ伏せの体のまん中あたり
	Vector3 TitleDrop::GetHoleCenter() const
	{
		const float distance = TitleConfig::kWalkDistance + TitleConfig::kFlopSlide + TitleConfig::kHoleRadius * 0.3f;
		return TitleConfig::kPlayer + walkDirection_ * distance;
	}

	//今の雲の穴の半径で、薄れ始めたらもくもく広がる
	float TitleDrop::GetHoleRadius() const
	{
		if (!isStarted_ || startTimer_ < kFadeStart)
		{
			return 0.0f;
		}
		const float t = std::min((startTimer_ - kFadeStart) / TitleConfig::kFadeTime, 1.0f);
		return TitleConfig::kHoleRadius * (1.0f - (1.0f - t) * (1.0f - t));
	}

	//今の流れの姿勢で、呼吸、ぴょんと道を向く、スキップ、つんのめる、ばたっ、ぱたぱた、頭から落ちて前回りで仰向けになり足ぱたぱた
	RigPose TitleDrop::MakePose(float& yaw) const
	{
		yaw = walkYaw_;
		const float time = startTimer_;
		if (!isStarted_)
		{
			yaw = idleYaw_;
			return ShowcasePoses::BreathePose(timer_, false);
		}

		//うれしそうにぴょんと跳ねながら道の方を向く
		if (time < kWalkStart)
		{
			const float t = Smooth(time / TitleConfig::kTurnTime);
			yaw = TurnBetween(idleYaw_, walkYaw_, t);
			RigPose pose = LerpPose(ShowcasePoses::BreathePose(timer_, false), ShowcasePoses::SkipPose(0.0f, false), t);
			pose.bob += 0.35f * std::sin(t * std::numbers::pi_v<float>);
			return pose;
		}
		if (time < kStumbleStart)
		{
			return ShowcasePoses::SkipPose(time - kWalkStart, false);
		}

		//つま先が引っかかってつんのめり、両手をのばしてばたっ
		if (time < kFlopStart)
		{
			return LerpPose(ShowcasePoses::SkipPose(kStumbleStart - kWalkStart, false), TitlePoses::StumblePose(timer_), Smooth((time - kStumbleStart) / 0.1f));
		}
		if (time < kFallStart)
		{
			const float flop = (time - kFlopStart) / TitleConfig::kFlopTime;
			return LerpPose(TitlePoses::StumblePose(timer_), TitlePoses::PronePose(timer_), std::min(flop * flop, 1.0f));
		}

		//はじめは頭から落ちて、少ししたら頭を下へ前回りにくるっと回って、仰向けで足をぱたぱたさせる
		const float flipStart = kFallStart + TitleConfig::kFlipDelay;
		if (time < flipStart)
		{
			return LerpPose(TitlePoses::PronePose(timer_), TitlePoses::ProneFallPose(timer_), Smooth((time - kFallStart) / 0.15f));
		}
		RigPose supine = TitlePoses::SupinePose(timer_);
		supine.bodyTilt -= 360.0f;
		return LerpPose(TitlePoses::ProneFallPose(timer_), supine, Smooth((time - flipStart) / TitleConfig::kFlipTime));
	}

	//歩く、つんのめる、落ちる足元
	void TitleDrop::UpdateFeet(float deltaTime)
	{
		const float time = startTimer_;
		const Vector3 start = TitleConfig::kPlayer;
		if (time < kWalkStart)
		{
			feet_ = start;
			return;
		}

		//スキップで同じ速さで進んで、つんのめってばたっと倒れる間に少し前へ出る
		const float walk = std::min((time - kWalkStart) / TitleConfig::kWalkTime, 1.0f);
		const float flop = Smooth((time - kStumbleStart) / (TitleConfig::kStumbleTime + TitleConfig::kFlopTime));
		const float distance = TitleConfig::kWalkDistance * walk + TitleConfig::kFlopSlide * flop;
		const float y = feet_.y;
		feet_ = start + walkDirection_ * distance;
		feet_.y = y;

			//あせっている間に床ががたがたし始めて、そのあと床が落ちる
			if (before < TitleConfig::kRumbleTime && startTimer_ >= TitleConfig::kRumbleTime)
			{
				result.isRumbleNow = true;
			}
			if (!isFloorDropped_ && startTimer_ >= TitleConfig::kFloorDropTime)
			{
				isFloorDropped_ = true;
				result.isFloorDropNow = true;
			}

			//少し宙で固まってから、目で追える速さまでで落ちていく
			const float fallStart = TitleConfig::kFloorDropTime + TitleConfig::kPlayerFallDelay;
			if (before < fallStart && startTimer_ >= fallStart)
			{
				Audio::PlaySE(SoundConfig::kPlayerFall, SoundConfig::kSeVolume);
			}
			if (startTimer_ >= fallStart)
			{
				playerVelocityY_ = std::max(playerVelocityY_ - TitleConfig::kPlayerGravity * deltaTime, -TitleConfig::kPlayerMaxFallSpeed);
				feet_.y += playerVelocityY_ * deltaTime;
			}
		//雲の穴が広がってきたら、目で追える速さまでで落ちていく
		if (time >= kFallStart)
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
			startTimer_ += deltaTime;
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
