#include "ShowcasePoses.h"
#include "../../Config/ShowcaseConfig.h"
#include <cmath>

namespace App::ShowcasePoses
{
	//息を吸うと肩と胸が少し上がって体がのびて、hasHammerならハンマーを右肩にかつぐ
	RigPose BreathePose(float time, bool hasHammer)
	{
		const float breath = std::sin(time * ShowcaseConfig::kBreathSpeed);
		const float sway = std::sin(time * ShowcaseConfig::kBreathSpeed * 0.5f);
		RigPose pose;
		pose.armForwardL = 6.0f + 4.0f * breath;
		pose.armOutL = 10.0f + 3.0f * breath;
		pose.armForwardR = pose.armForwardL;
		pose.armOutR = pose.armOutL;
		if (hasHammer)
		{
			pose.armForwardR = 148.0f + 3.0f * breath;
			pose.armOutR = -10.0f;
		}
		pose.waistLean = 2.0f - 2.0f * breath;
		pose.waistRoll = 1.5f * sway;
		pose.headNod = 3.0f - 3.0f * breath;
		pose.headRoll = -3.0f * sway;
		pose.legOutL = 3.0f;
		pose.legOutR = 3.0f;
		pose.bob = 0.015f * (1.0f + breath);
		pose.squash = 1.0f + 0.012f * breath;
		return pose;
	}

	//足を交互に高く上げ、手を大きく振って跳ねて、hasHammerならハンマーを右肩にかつぐ
	RigPose SkipPose(float time, bool hasHammer)
	{
		const float step = std::sin(time * ShowcaseConfig::kSkipSpeed);
		const float hop = std::abs(step);
		RigPose pose;
		pose.legForwardL = 34.0f * step;
		pose.legForwardR = -34.0f * step;
		pose.armForwardL = 10.0f - 34.0f * step;
		pose.armOutL = 16.0f;
		pose.armForwardR = 10.0f + 34.0f * step;
		pose.armOutR = 16.0f;
		if (hasHammer)
		{
			pose.armForwardR = 150.0f + 6.0f * step;
			pose.armOutR = -10.0f;
		}
		pose.waistTwist = 6.0f * step;
		pose.waistRoll = 4.0f * step;
		pose.headRoll = -6.0f * step;
		pose.headNod = -4.0f;
		pose.bob = 0.16f * hop;
		pose.squash = 1.0f - 0.04f * (1.0f - hop);
		return pose;
	}
}
