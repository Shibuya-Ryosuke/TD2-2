#include "TitlePoses.h"
#include <cmath>

namespace App::TitlePoses
{
	//足元がガタガタしてびっくりし、ひざを少し曲げて手を横にばたつかせる
	RigPose SurprisePose(float time)
	{
		RigPose pose;
		pose.armOutL = 70.0f + 15.0f * std::sin(time * 30.0f);
		pose.armOutR = 70.0f - 15.0f * std::sin(time * 30.0f);
		pose.armForwardL = 20.0f;
		pose.armForwardR = 20.0f;
		pose.legForwardL = 10.0f;
		pose.legForwardR = -6.0f;
		pose.headNod = -14.0f;
		pose.bob = -0.05f;
		return pose;
	}

	//立ったまま両手を上へのばしてばたばたさせ、足もじたばたさせて、少しのけぞる
	RigPose SpinFallPose(float time)
	{
		RigPose pose;
		pose.bodyTilt = 10.0f;
		pose.armForwardL = 150.0f + 25.0f * std::sin(time * 22.0f);
		pose.armForwardR = 150.0f - 25.0f * std::sin(time * 22.0f);
		pose.armOutL = 35.0f + 15.0f * std::sin(time * 17.0f);
		pose.armOutR = 35.0f + 15.0f * std::cos(time * 17.0f);
		pose.legForwardL = 25.0f * std::sin(time * 20.0f);
		pose.legForwardR = -25.0f * std::sin(time * 20.0f);
		pose.legOutL = 12.0f;
		pose.legOutR = 12.0f;
		pose.headNod = 20.0f + 6.0f * std::sin(time * 12.0f);
		return pose;
	}
}
