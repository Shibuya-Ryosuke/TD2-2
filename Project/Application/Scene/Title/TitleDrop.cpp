#include "TitleDrop.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Showcase/ShowcasePoses.h"
#include "../../Config/TitleConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kWalkYaw = 90.0f; //右へ歩く向きの度

		//流れの区切りの秒数
		constexpr float kSettleStart = TitleConfig::kEnterTime;
		constexpr float kWaitStart = kSettleStart + TitleConfig::kSettleTime;

		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float c = std::clamp(t, 0.0f, 1.0f);
			return c * c * (3.0f - 2.0f * c);
		}

		//待つときに向く度で、カメラの方から少し左へ
		float IdleYaw()
		{
			return TitleConfig::kFrontYaw + TitleConfig::kIdleFaceTurn;
		}

		//呼吸しながら、上半身と頭を少し左へ傾けたまま、肩の高さで横に出した右腕を上下にパタパタふる
		RigPose ByePose(float time)
		{
			using namespace TitleConfig;
			RigPose pose = ShowcasePoses::BreathePose(time, false);
			pose.armOutR = kByeArmOut + kByeWaveAngle * std::sin(time * kByeWaveSpeed * 2.0f * std::numbers::pi_v<float>);
			pose.armForwardR = kByeArmForward;
			pose.waistRoll = -kByeLean;
			pose.headRoll = -kByeHeadTilt;
			return pose;
		}
	}

	//左の画面の外から歩き始める
	void TitleDrop::Initialize()
	{
		timer_ = 0.0f;
		startTimer_ = 0.0f;
		velocityY_ = 0.0f;
		fallDelay_ = 0.0f;
		isStarted_ = false;
		isFalling_ = false;
		isWaving_ = false;
		byeTimer_ = 0.0f;
		flail_.Reset();
		feet_ = TitleConfig::kPlayer - Vector3{ TitleConfig::kEnterDistance, 0.0f, 0.0f };
	}

	//止まってスタートを待っているか
	bool TitleDrop::IsWaiting() const
	{
		return !isStarted_ && !isWaving_ && timer_ >= kWaitStart;
	}

	//左から歩いてきている途中か
	bool TitleDrop::IsWalking() const
	{
		return !isStarted_ && timer_ < kSettleStart;
	}

	//歩いてくる途中なら、右で止まってぴょんと手前を向く所まで飛ばす
	void TitleDrop::SkipEnter()
	{
		if (isStarted_ || timer_ >= kSettleStart)
		{
			return;
		}
		timer_ = kSettleStart;
		feet_ = TitleConfig::kPlayer;
	}

	//待っている間だけ、ばいばいを始める
	void TitleDrop::StartBye()
	{
		if (!IsWaiting())
		{
			return;
		}
		isWaving_ = true;
		byeTimer_ = 0.0f;
	}

	//待っている間だけスタートして、足元が抜けるまでの秒数を覚える
	void TitleDrop::Start(float fallDelay)
	{
		if (!IsWaiting())
		{
			return;
		}
		isStarted_ = true;
		startTimer_ = 0.0f;
		fallDelay_ = fallDelay;
	}

	//落ち始めてからの秒数
	float TitleDrop::GetFallTime() const
	{
		if (!isFalling_)
		{
			return -1.0f;
		}
		return startTimer_ - fallDelay_;
	}

	//歩いてきて止まり、スタートしたら道が抜けるのを待って、足元が抜けたら重力で落ちながらじたばたする
	void TitleDrop::Update(float deltaTime)
	{
		using namespace TitleConfig;
		timer_ += deltaTime;
		if (isWaving_)
		{
			byeTimer_ += deltaTime;
			return;
		}
		if (!isStarted_)
		{
			const float walk = std::min(timer_ / kEnterTime, 1.0f);
			feet_ = kPlayer - Vector3{ kEnterDistance * (1.0f - walk), 0.0f, 0.0f };
			return;
		}

		startTimer_ += deltaTime;
		if (!isFalling_ && startTimer_ >= fallDelay_)
		{
			isFalling_ = true;
			flail_.Set(PlayerPose::Kind::Flail);
			Audio::PlaySE(SoundConfig::kPlayerFall, SoundConfig::kSeVolume);
		}
		if (isFalling_)
		{
			velocityY_ = std::max(velocityY_ - kGravity * deltaTime, -kMaxFallSpeed);
			feet_.y += velocityY_ * deltaTime;
			flail_.Update(deltaTime);
		}
	}

	//スキップで来て、ぴょんと手前を向いて呼吸し、道が抜ける間も呼吸のまま、足元が抜けたら横にくるっと1回転しながらじたばた落ちる
	RigPose TitleDrop::MakePose(Vector3& feet, float& yaw) const
	{
		feet = feet_;
		yaw = IdleYaw();
		if (timer_ < kSettleStart)
		{
			yaw = kWalkYaw;
			return ShowcasePoses::SkipPose(timer_, false);
		}
		if (timer_ < kWaitStart && !isStarted_)
		{
			const float t = Smooth((timer_ - kSettleStart) / TitleConfig::kSettleTime);
			yaw = kWalkYaw + (IdleYaw() - kWalkYaw) * t;
			RigPose pose = LerpPose(ShowcasePoses::SkipPose(kSettleStart, false), ShowcasePoses::BreathePose(timer_, false), t);
			pose.bob += 0.3f * std::sin(t * std::numbers::pi_v<float>);
			return pose;
		}
		//ばいばいは、手前をまっすぐ向きながら姿勢を変える
		if (isWaving_)
		{
			const float t = Smooth(byeTimer_ / TitleConfig::kByeBlendTime);
			yaw = IdleYaw() + (TitleConfig::kFrontYaw - IdleYaw()) * t;
			return LerpPose(ShowcasePoses::BreathePose(timer_, false), ByePose(timer_), t);
		}
		if (!isFalling_)
		{
			return ShowcasePoses::BreathePose(timer_, false);
		}
		const float fall = GetFallTime();
		yaw = IdleYaw() + TitleConfig::kSpinTurn * Smooth(fall / TitleConfig::kSpinTime);
		return LerpPose(ShowcasePoses::BreathePose(timer_, false), flail_.MakeRigPose(), Smooth(fall / TitleConfig::kFlailBlendTime));
	}

	//待っている所のカメラから、落ち始めたらプレイヤーを追いながら寄っていく
	void TitleDrop::MakeCamera(Vector3& eye, Vector3& target) const
	{
		using namespace TitleConfig;
		eye = kEye;
		target = kTarget;
		const float fall = GetFallTime();
		if (fall < 0.0f)
		{
			return;
		}
		const float zoom = Smooth(fall / kZoomTime);
		const Vector3 followEye = kEye + Vector3{ 0.0f, feet_.y, 0.0f };
		const Vector3 followTarget = kTarget + Vector3{ 0.0f, feet_.y, 0.0f };
		const Vector3 closeEye = feet_ + kZoomOffset;
		const Vector3 closeTarget = feet_ + Vector3{ 0.0f, kZoomLook, 0.0f };
		eye = followEye + (closeEye - followEye) * zoom;
		target = followTarget + (closeTarget - followTarget) * zoom;
	}
}
