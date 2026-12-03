#include "BossPoses.h"
#include "../../Config/BossMotionConfig.h"
#include <algorithm>
#include <cmath>

namespace App::BossPoses
{
	//息をして立っている。吸うと胸をそらして腕が少し開く
	BossPose Idle(float time)
	{
		const float breath = std::sin(time * BossMotionConfig::kBreathSpeed);
		BossPose pose;
		pose.bodyLean = -2.0f - 1.5f * breath;
		pose.headNod = -3.0f - 2.0f * breath;
		pose.armForwardL = 6.0f;
		pose.armForwardR = 6.0f;
		pose.armOutL = 14.0f + 3.0f * breath;
		pose.armOutR = 14.0f + 3.0f * breath;
		pose.legOutL = 4.0f;
		pose.legOutR = 4.0f;
		return pose;
	}

	//足を交互に出して、手は足と逆に勢いよく振り、上半身を少しひねる
	BossPose Walk(float phase)
	{
		using namespace BossMotionConfig;
		const float swing = std::sin(phase);
		BossPose pose;
		pose.bodyLean = 10.0f;
		pose.bodyTwist = kWalkTwist * swing;
		pose.headNod = -8.0f;
		pose.headRoll = 4.0f * swing;
		pose.legForwardL = kWalkLeg * swing;
		pose.legForwardR = -kWalkLeg * swing;
		pose.armForwardL = -kWalkArm * swing;
		pose.armForwardR = kWalkArm * swing;
		pose.armOutL = 18.0f;
		pose.armOutR = 18.0f;
		return pose;
	}

	//跳ぶ前にぐっとかがんで、腕をうしろへ引く
	BossPose LeapCrouch()
	{
		BossPose pose;
		pose.sink = 0.2f;
		pose.bodyLean = 30.0f;
		pose.headNod = -20.0f;
		pose.armForwardL = -50.0f;
		pose.armForwardR = -50.0f;
		pose.armOutL = 10.0f;
		pose.armOutR = 10.0f;
		pose.legForwardL = 30.0f;
		pose.legForwardR = 30.0f;
		pose.legOutL = 15.0f;
		pose.legOutR = 15.0f;
		return pose;
	}

	//立ち幅跳びのように足をそろえて前へ出し、両手は万歳
	BossPose LeapAir()
	{
		BossPose pose;
		pose.bodyLean = -8.0f;
		pose.headNod = -15.0f;
		pose.armForwardL = 175.0f;
		pose.armForwardR = 175.0f;
		pose.armOutL = 25.0f;
		pose.armOutR = 25.0f;
		pose.legForwardL = 45.0f;
		pose.legForwardR = 45.0f;
		pose.legOutL = 6.0f;
		pose.legOutR = 6.0f;
		return pose;
	}

	//着地でかがんで腕を前へ
	BossPose LeapLand()
	{
		BossPose pose;
		pose.sink = 0.2f;
		pose.bodyLean = 25.0f;
		pose.headNod = -10.0f;
		pose.armForwardL = 60.0f;
		pose.armForwardR = 60.0f;
		pose.armOutL = 30.0f;
		pose.armOutR = 30.0f;
		pose.legForwardL = 25.0f;
		pose.legForwardR = 25.0f;
		pose.legOutL = 18.0f;
		pose.legOutR = 18.0f;
		return pose;
	}

	//跳びの進み具合に合わせて、かがむ、万歳、着地の構えをつなぐ
	BossPose Leap(float rate)
	{
		using namespace BossMotionConfig;
		if (rate < kLeapCrouchRate)
		{
			return LerpBossPose(Idle(0.0f), LeapCrouch(), rate / kLeapCrouchRate);
		}
		if (rate < kLeapLaunchRate)
		{
			return LerpBossPose(LeapCrouch(), LeapAir(), (rate - kLeapCrouchRate) / (kLeapLaunchRate - kLeapCrouchRate));
		}
		if (rate < kLeapLandRate)
		{
			return LeapAir();
		}
		return LerpBossPose(LeapAir(), LeapLand(), (rate - kLeapLandRate) / (1.0f - kLeapLandRate));
	}

	//前かがみで腕をうしろへ引き、足をダダダとならす
	BossPose RushCharge(float time)
	{
		const float stomp = std::sin(time * BossMotionConfig::kRushStompSpeed);
		BossPose pose;
		pose.sink = 0.15f;
		pose.bodyLean = 35.0f;
		pose.headNod = -25.0f;
		pose.armForwardL = -55.0f;
		pose.armForwardR = -55.0f;
		pose.armOutL = 15.0f;
		pose.armOutR = 15.0f;
		pose.legForwardL = 18.0f * stomp;
		pose.legForwardR = -18.0f * stomp;
		pose.legOutL = 10.0f;
		pose.legOutR = 10.0f;
		return pose;
	}

	//前かがみのまま足を大きく回して突っ走る
	BossPose RushRun(float time)
	{
		const float stride = std::sin(time * BossMotionConfig::kRushRunSpeed);
		BossPose pose;
		pose.sink = 0.1f;
		pose.bodyLean = 40.0f;
		pose.bodyTwist = 6.0f * stride;
		pose.headNod = -30.0f;
		pose.armForwardL = -65.0f + 8.0f * stride;
		pose.armForwardR = -65.0f - 8.0f * stride;
		pose.armOutL = 15.0f;
		pose.armOutR = 15.0f;
		pose.legForwardL = 45.0f * stride;
		pose.legForwardR = -45.0f * stride;
		return pose;
	}

	//右手を大きくうしろへ振りかぶって上半身をそらし、足を開いて低く構えていく
	BossPose PunchWindup(float rate)
	{
		const float t = std::clamp(rate, 0.0f, 1.0f);
		BossPose pose;
		pose.sink = 0.12f * t;
		pose.bodyLean = -15.0f * t;
		pose.bodyTwist = 25.0f * t;
		pose.headNod = -10.0f;
		pose.armForwardR = 200.0f * t;
		pose.armOutR = 15.0f;
		pose.armForwardL = 30.0f * t;
		pose.armOutL = 35.0f * t;
		pose.legOutL = 25.0f * t;
		pose.legOutR = 25.0f * t;
		return pose;
	}

	//足を大きく開いて低く構え、前へ倒れこみながら右手で地面を叩き、左手はひざに置いて前をにらむ
	BossPose PunchSlam()
	{
		BossPose pose;
		pose.sink = 0.25f;
		pose.bodyLean = 50.0f;
		pose.bodyTwist = -10.0f;
		pose.headNod = -35.0f;
		pose.armForwardR = 45.0f;
		pose.armOutR = 8.0f;
		pose.armForwardL = 25.0f;
		pose.armOutL = 35.0f;
		pose.legForwardL = 10.0f;
		pose.legForwardR = 10.0f;
		pose.legOutL = 40.0f;
		pose.legOutR = 40.0f;
		return pose;
	}

	//浮いている間、両腕を横でぱたぱた上下させて空をこぐように回し、足も交互にばたつかせる
	BossPose Float(float time)
	{
		using namespace BossMotionConfig;
		const float flap = std::sin(time * kFloatFlapSpeed);
		const float row = std::sin(time * kFloatFlapSpeed + 1.2f);
		const float kick = std::sin(time * kFloatKickSpeed);
		BossPose pose;
		pose.bodyLean = 8.0f;
		pose.bodyRoll = 3.0f * std::sin(time * kFloatBobSpeed * 0.5f);
		pose.headNod = -8.0f;
		pose.armOutL = kFloatArmOut + kFloatFlap * flap;
		pose.armOutR = kFloatArmOut + kFloatFlap * flap;
		pose.armForwardL = kFloatArmForward + kFloatRow * row;
		pose.armForwardR = kFloatArmForward + kFloatRow * row;
		pose.legForwardL = kFloatLegForward + kFloatKick * kick;
		pose.legForwardR = kFloatLegForward - kFloatKick * kick;
		pose.legOutL = 10.0f;
		pose.legOutR = 10.0f;
		return pose;
	}

	//ゆらゆら左右に揺れながら両手を高く上げ、手をゆらして魔法を唱える
	BossPose Cast(float time)
	{
		using namespace BossMotionConfig;
		const float sway = std::sin(time * kCastSwaySpeed);
		const float wave = std::sin(time * kCastSwaySpeed * 2.0f);
		BossPose pose;
		pose.sink = 0.05f + 0.05f * wave;
		pose.bodyLean = -6.0f;
		pose.bodyRoll = kCastSway * sway;
		pose.bodyTwist = 5.0f * std::sin(time * kCastSwaySpeed * 0.5f);
		pose.headNod = -20.0f;
		pose.headRoll = -5.0f * sway;
		pose.armForwardL = 165.0f + kCastArmWave * wave;
		pose.armForwardR = 165.0f - kCastArmWave * wave;
		pose.armOutL = 30.0f;
		pose.armOutR = 30.0f;
		pose.legOutL = 8.0f;
		pose.legOutR = 8.0f;
		return pose;
	}
}
