#include "DefeatBossPoses.h"
#include "../../Config/BossDefeatConfig.h"
#include "../../Config/BossFallConfig.h"
#include "../BossFall/BossFallPoses.h"
#include <cmath>

namespace App::DefeatBossPoses
{
	namespace
	{
		//頭と上半身を、rateの強さでtimeに合わせてぐるぐる回す
		void Swirl(BossPose& pose, float time, float rate)
		{
			using namespace BossDefeatConfig;
			const float angle = time * kDizzySpeed;
			pose.bodyRoll += kDizzyBodyRoll * rate * std::sin(angle);
			pose.bodyLean += kDizzyBodyLean * rate * std::cos(angle);
			pose.headRoll += kDizzyHeadRoll * rate * std::sin(angle + 0.8f);
			pose.headNod += kDizzyHeadNod * rate * std::cos(angle + 0.8f);
		}
	}

	//座ったまま、頭と上半身がぐるぐる回ってくらくらし、腕はだらんと下がる
	BossPose Dizzy(float time)
	{
		BossPose pose;
		pose.sink = BossFallConfig::kHurtSitSink;
		pose.headNod = 8.0f;
		pose.armForwardL = 8.0f;
		pose.armForwardR = 8.0f;
		pose.armOutL = 22.0f;
		pose.armOutR = 22.0f;
		pose.legForwardL = 84.0f;
		pose.legForwardR = 86.0f;
		pose.legOutL = 10.0f;
		pose.legOutR = 14.0f;
		Swirl(pose, time, 1.0f);
		return pose;
	}

	//立ったまま、くらくらが少し残ってふらふら揺れ、腕は少し開いてバランスをとる
	BossPose Wobble(float time)
	{
		BossPose pose = BossFallPoses::StandPose();
		pose.armOutL = 18.0f;
		pose.armOutR = 18.0f;
		pose.legOutL = 6.0f;
		pose.legOutR = 6.0f;
		Swirl(pose, time, BossDefeatConfig::kWobbleRate);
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
