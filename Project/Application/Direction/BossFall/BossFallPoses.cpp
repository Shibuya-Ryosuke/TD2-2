#include "BossFallPoses.h"
#include "../../Config/BossFallConfig.h"
#include <cmath>
#include <numbers>

namespace App::BossFallPoses
{
	//足元がなくなって「えっ」と下を見て、手を少し広げてぷるぷる
	BossPose NoticePose(float time)
	{
		const float shiver = std::sin(time * BossFallConfig::kFlailSpeed * 2.0f);
		BossPose pose;
		pose.headNod = 28.0f;
		pose.armForwardL = 30.0f;
		pose.armForwardR = 30.0f;
		pose.armOutL = 35.0f + 4.0f * shiver;
		pose.armOutR = 35.0f - 4.0f * shiver;
		pose.legOutL = 6.0f;
		pose.legOutR = 6.0f;
		return pose;
	}

	//落ちながら両手を上へばたばたさせて、足もじたばた
	BossPose FlailPose(float time)
	{
		const float phase = time * BossFallConfig::kFlailSpeed;
		const float wave = std::sin(phase);
		const float other = std::sin(phase + std::numbers::pi_v<float>);
		BossPose pose;
		pose.bodyLean = -12.0f;
		pose.headNod = -22.0f;
		pose.headRoll = 10.0f * std::sin(phase * 0.7f);
		pose.armForwardL = 155.0f + 25.0f * wave;
		pose.armForwardR = 155.0f + 25.0f * other;
		pose.armOutL = 25.0f;
		pose.armOutR = 25.0f;
		pose.legForwardL = 20.0f + 30.0f * other;
		pose.legForwardR = 20.0f + 30.0f * wave;
		pose.legOutL = 12.0f;
		pose.legOutR = 12.0f;
		return pose;
	}

	//叩きつけられた瞬間で、お尻から落ちて手足が投げ出される
	BossPose SlamPose()
	{
		BossPose pose;
		pose.sink = BossFallConfig::kSitSink;
		pose.bodyLean = -25.0f;
		pose.headNod = 25.0f;
		pose.armForwardL = 40.0f;
		pose.armForwardR = 40.0f;
		pose.armOutL = 70.0f;
		pose.armOutR = 70.0f;
		pose.legForwardL = 100.0f;
		pose.legForwardR = 100.0f;
		pose.legOutL = 25.0f;
		pose.legOutR = 25.0f;
		return pose;
	}

	//座りこんで片手で頭を押さえ、もう片手を後ろにつく
	BossPose HurtSitPose(float time)
	{
		const float sway = std::sin(time * BossFallConfig::kHurtSwaySpeed);
		BossPose pose;
		pose.sink = BossFallConfig::kHurtSitSink;
		pose.bodyLean = -16.0f;
		pose.bodyRoll = -6.0f;
		pose.bodyTwist = 8.0f;
		pose.headNod = 14.0f;
		pose.headRoll = -12.0f + 4.0f * sway;
		pose.armForwardR = 15.0f;
		pose.armOutR = 160.0f;
		pose.armForwardL = -45.0f;
		pose.armOutL = -10.0f;
		pose.legForwardL = 84.0f;
		pose.legForwardR = 86.0f;
		pose.legOutL = 10.0f;
		pose.legOutR = 20.0f;
		return pose;
	}

	//足をそろえて座ったまま前へうなだれて、頭のてっぺんを前に出す
	BossPose BowSitPose(float time)
	{
		const float sway = std::sin(time * BossFallConfig::kHurtSwaySpeed);
		BossPose pose;
		pose.sink = BossFallConfig::kHurtSitSink;
		pose.bodyLean = BossFallConfig::kBowLean;
		pose.headNod = BossFallConfig::kBowNod;
		pose.headRoll = -6.0f + 3.0f * sway;
		pose.armForwardR = 15.0f;
		pose.armOutR = 160.0f;
		pose.armForwardL = -10.0f;
		pose.armOutL = 15.0f;
		pose.legForwardL = 86.0f;
		pose.legForwardR = 86.0f;
		pose.legOutL = 2.0f;
		pose.legOutR = 2.0f;
		return pose;
	}

	//深い前かがみで頭も腕もだらんと下げ、肩でぜぇぜぇ息をしながら足を引きずって歩く
	//すり足は小さくしか出さず、吸うたびに肩と頭が少し上がる
	BossPose TrudgePose(float time)
	{
		using namespace BossFallConfig;
		const float swing = std::sin(time * kTrudgeStepSpeed);
		const float breath = std::sin(time * kTrudgeBreathSpeed);
		BossPose pose;
		pose.bodyLean = 45.0f - 6.0f * breath;
		pose.bodyRoll = 7.0f * swing;
		pose.headNod = 26.0f - 10.0f * breath;
		pose.headRoll = -6.0f * swing;
		pose.armForwardL = -4.0f + 5.0f * swing;
		pose.armForwardR = -4.0f - 5.0f * swing;
		pose.armOutL = 3.0f + 3.0f * breath;
		pose.armOutR = 3.0f + 3.0f * breath;
		pose.legForwardL = 9.0f * swing;
		pose.legForwardR = -9.0f * swing;
		return pose;
	}

	//いつもの立ち姿
	BossPose StandPose()
	{
		return BossPose{};
	}
}
