#include "ClearPoses.h"
#include <cmath>

namespace App::ClearPoses
{
	//前かがみで両手のハンマーをボスの足もとへ下ろして、小さくワッグルする
	RigPose AddressPose(float time)
	{
		const float waggle = std::sin(time * 7.0f);
		RigPose pose;
		pose.waistLean = 14.0f;
		pose.armForwardR = 44.0f + 5.0f * waggle;
		pose.armForwardL = 46.0f + 5.0f * waggle;
		pose.armOutR = -58.0f;
		pose.armOutL = -62.0f;
		pose.headNod = 20.0f;
		pose.legOutL = 9.0f;
		pose.legOutR = 9.0f;
		pose.waistTwist = 12.0f;
		pose.bob = -0.08f;
		return pose;
	}

	//上半身を右へひねって、ハンマーを右肩の上へ大きく振り上げ、目はボスから離さない
	RigPose BackswingPose()
	{
		RigPose pose;
		pose.waistLean = 18.0f;
		pose.waistTwist = 55.0f;
		pose.armForwardR = 150.0f;
		pose.armOutR = -28.0f;
		pose.armForwardL = 128.0f;
		pose.armOutL = -36.0f;
		pose.headNod = 18.0f;
		pose.headYaw = -40.0f;
		pose.legOutL = 9.0f;
		pose.legOutR = 9.0f;
		pose.legForwardL = 6.0f;
		pose.bob = -0.05f;
		return pose;
	}

	//上半身を戻して、ハンマーを足もとへ振り下ろす
	RigPose ImpactPose()
	{
		RigPose pose;
		pose.waistLean = 10.0f;
		pose.waistTwist = 10.0f;
		pose.armForwardR = 50.0f;
		pose.armOutR = -60.0f;
		pose.armForwardL = 52.0f;
		pose.armOutL = -64.0f;
		pose.headNod = 18.0f;
		pose.legOutL = 9.0f;
		pose.legOutR = 9.0f;
		pose.bob = -0.1f;
		pose.squash = 0.96f;
		return pose;
	}

	//上半身を左へひねりきって、ハンマーを左肩の上へ振り抜き、右のかかとを上げて飛んでいくボスを見上げる
	RigPose FollowPose()
	{
		RigPose pose;
		pose.waistLean = 4.0f;
		pose.waistTwist = -70.0f;
		pose.armForwardR = 160.0f;
		pose.armOutR = -38.0f;
		pose.armForwardL = 150.0f;
		pose.armOutL = 8.0f;
		pose.headNod = -18.0f;
		pose.headYaw = 30.0f;
		pose.legForwardR = 16.0f;
		pose.legOutL = 6.0f;
		pose.bob = 0.05f;
		pose.squash = 1.04f;
		return pose;
	}
}
