#include "TitlePoses.h"
#include <cmath>

namespace App::TitlePoses
{
	//前の足がふちでつるっと前へすべり、うしろの足は残って、体が前へつんのめり、手をばたつかせる
	RigPose SlipPose(float time)
	{
		RigPose pose;
		pose.bodyTilt = -38.0f;
		pose.legForwardL = 55.0f;
		pose.legForwardR = -40.0f;
		pose.waistLean = 16.0f;
		pose.armForwardL = 120.0f + 35.0f * std::sin(time * 24.0f);
		pose.armForwardR = 120.0f - 35.0f * std::sin(time * 24.0f);
		pose.armOutL = 45.0f;
		pose.armOutR = 45.0f;
		pose.headNod = -18.0f;
		return pose;
	}

	//両手を前へのばしてうつ伏せの向きで頭から落ち、手足をばたばたさせる
	RigPose HeadFirstPose(float time)
	{
		RigPose pose;
		pose.bodyTilt = -88.0f;
		pose.armForwardL = 150.0f + 30.0f * std::sin(time * 22.0f);
		pose.armForwardR = 150.0f - 30.0f * std::sin(time * 22.0f);
		pose.armOutL = 40.0f + 20.0f * std::sin(time * 17.0f);
		pose.armOutR = 40.0f + 20.0f * std::cos(time * 17.0f);
		pose.legForwardL = -10.0f + 35.0f * std::sin(time * 20.0f);
		pose.legForwardR = -10.0f - 35.0f * std::sin(time * 20.0f);
		pose.headNod = -30.0f;
		return pose;
	}

	//仰向けになって、上へ向けた足をばたばた、手もぱたぱた
	RigPose SupinePose(float time)
	{
		RigPose pose;
		pose.bodyTilt = 90.0f;
		pose.legForwardL = 70.0f + 35.0f * std::sin(time * 24.0f);
		pose.legForwardR = 70.0f - 35.0f * std::sin(time * 24.0f);
		pose.legOutL = 10.0f;
		pose.legOutR = 10.0f;
		pose.armForwardL = 100.0f + 30.0f * std::sin(time * 19.0f);
		pose.armForwardR = 100.0f - 30.0f * std::sin(time * 19.0f);
		pose.armOutL = 30.0f;
		pose.armOutR = 30.0f;
		pose.headNod = 25.0f + 8.0f * std::sin(time * 12.0f);
		pose.headRoll = 10.0f * std::sin(time * 9.0f);
		return pose;
	}
}
