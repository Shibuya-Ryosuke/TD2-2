#include "TitlePoses.h"
#include "../../Config/TitleConfig.h"
#include <cmath>

namespace App::TitlePoses
{
	//うしろの足のつま先が雲に引っかかって、体が前へつんのめり、手をばたつかせる
	RigPose StumblePose(float time)
	{
		RigPose pose;
		pose.bodyTilt = -32.0f;
		pose.legForwardL = 35.0f;
		pose.legForwardR = -45.0f;
		pose.waistLean = 18.0f;
		pose.armForwardL = 80.0f + 30.0f * std::sin(time * 24.0f);
		pose.armForwardR = 80.0f - 30.0f * std::sin(time * 24.0f);
		pose.armOutL = 40.0f;
		pose.armOutR = 40.0f;
		pose.headNod = -15.0f;
		return pose;
	}

	//両手を前へのばしてうつ伏せにばたっと倒れ、顔を上げて足をぱたぱた
	RigPose PronePose(float time)
	{
		RigPose pose;
		pose.bodyTilt = -88.0f;
		pose.armForwardL = 165.0f;
		pose.armForwardR = 165.0f;
		pose.armOutL = 22.0f;
		pose.armOutR = 22.0f;
		pose.legForwardL = -12.0f + 14.0f * std::sin(time * 14.0f);
		pose.legForwardR = -12.0f - 14.0f * std::sin(time * 14.0f);
		pose.headNod = -30.0f;
		pose.bob = -TitleConfig::kProneDrop;
		return pose;
	}

	//うつ伏せのまま落ちながら手足をばたばたさせる
	RigPose ProneFallPose(float time)
	{
		RigPose pose = PronePose(time);
		pose.bob = 0.0f;
		pose.armForwardL = 150.0f + 30.0f * std::sin(time * 22.0f);
		pose.armForwardR = 150.0f - 30.0f * std::sin(time * 22.0f);
		pose.armOutL = 40.0f + 20.0f * std::sin(time * 17.0f);
		pose.armOutR = 40.0f + 20.0f * std::cos(time * 17.0f);
		pose.legForwardL = -10.0f + 35.0f * std::sin(time * 20.0f);
		pose.legForwardR = -10.0f - 35.0f * std::sin(time * 20.0f);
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
