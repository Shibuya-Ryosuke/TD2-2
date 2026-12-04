#include "DefeatBossPoses.h"
#include "../../Config/BossDefeatConfig.h"
#include "../BossFall/BossFallPoses.h"
#include <algorithm>
#include <cmath>

namespace App::DefeatBossPoses
{
	namespace
	{
		//0から1を、はじめと終わりがゆっくりになるように変える
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}
	}

	//ひざに手をついて前かがみになり、ぜぇぜぇと肩で大きく息をする。breathは息の0から1で、1で吸いきる
	BossPose Tired(float time, float& breath)
	{
		using namespace BossDefeatConfig;
		//吸うときは速く、吐くときはゆっくりにする
		const float phase = std::fmod(time / kTiredBreathTime, 1.0f);
		if (phase < kTiredInhaleRate)
		{
			breath = Smooth(phase / kTiredInhaleRate);
		}
		else
		{
			breath = 1.0f - Smooth((phase - kTiredInhaleRate) / (1.0f - kTiredInhaleRate));
		}
		const float sway = std::sin(time * 1.7f);
		BossPose pose;
		pose.bodyLean = kTiredLean - kTiredBreathLean * breath;
		pose.bodyRoll = kTiredSway * sway;
		pose.headNod = -18.0f - kTiredBreathNod * breath;
		pose.headRoll = -kTiredSway * 0.8f * sway;
		pose.armForwardL = -20.0f + kTiredBreathArm * breath;
		pose.armForwardR = -20.0f + kTiredBreathArm * breath;
		pose.armOutL = 4.0f;
		pose.armOutR = 4.0f;
		pose.legOutL = 8.0f;
		pose.legOutR = 8.0f;
		return pose;
	}

	//頭を上へ向けて上半身をそらし、腕は少し後ろへ下げてお城の旗を見上げる
	BossPose LookUp()
	{
		using namespace BossDefeatConfig;
		BossPose pose = BossFallPoses::StandPose();
		pose.headNod = kLookUpNod;
		pose.bodyLean = kLookUpLean;
		pose.armForwardL = -12.0f;
		pose.armForwardR = -12.0f;
		pose.armOutL = 15.0f;
		pose.armOutR = 15.0f;
		pose.legOutL = 6.0f;
		pose.legOutR = 6.0f;
		return pose;
	}

	//両手を顔の横まで上げてほっぺに当て、ぶるぶる震える。腕が短いので少し開いて顔の横に来るようにする
	BossPose Shock(float time)
	{
		using namespace BossDefeatConfig;
		const float tremble = std::sin(time * 45.0f);
		BossPose pose;
		pose.bodyLean = -6.0f;
		pose.bodyRoll = kShockTremble * 0.5f * tremble;
		pose.headNod = -4.0f;
		pose.headRoll = kShockTremble * tremble;
		pose.armForwardL = 135.0f + kShockTremble * tremble;
		pose.armForwardR = 135.0f - kShockTremble * tremble;
		pose.armOutL = 12.0f;
		pose.armOutR = 12.0f;
		pose.legOutL = -4.0f;
		pose.legOutR = -4.0f;
		return pose;
	}

	//ほっぺに手を当てたまま、震えも止まって石みたいにピンとかたまる。足はそろえて体はまっすぐ
	BossPose Stone()
	{
		BossPose pose;
		pose.headNod = -6.0f;
		pose.armForwardL = 135.0f;
		pose.armForwardR = 135.0f;
		pose.armOutL = 12.0f;
		pose.armOutR = 12.0f;
		return pose;
	}
}
