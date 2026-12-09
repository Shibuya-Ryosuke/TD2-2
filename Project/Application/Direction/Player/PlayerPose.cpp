#include "PlayerPose.h"
#include "../../Config/DirectionConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//すぐにいつもの姿勢へ戻す
	void PlayerPose::Reset()
	{
		kind_ = Kind::Normal;
		flail_ = 0.0f;
		sit_ = 0.0f;
		breathe_ = 0.0f;
		fight_ = 0.0f;
		cheer_ = 0.0f;
		spin_ = 0.0f;
		time_ = 0.0f;
	}

	//なりたい姿勢へ近づける
	void PlayerPose::Update(float deltaTime)
	{
		time_ += deltaTime;
		float flailTarget = 0.0f;
		float sitTarget = 0.0f;
		if (kind_ == Kind::Flail || kind_ == Kind::Dangle)
		{
			flailTarget = 1.0f;
		}
		if (kind_ == Kind::Sit)
		{
			sitTarget = 1.0f;
		}
		float breatheTarget = 0.0f;
		if (kind_ == Kind::Breathe)
		{
			breatheTarget = 1.0f;
		}
		float cheerTarget = 0.0f;
		if (kind_ == Kind::Cheer)
		{
			cheerTarget = 1.0f;
		}
		float fightTarget = 0.0f;
		if (kind_ == Kind::Fight)
		{
			fightTarget = 1.0f;
		}

		//尻もちはどすんと速く、戻るのはゆっくり
		const float blend = 1.0f - std::exp(-DirectionConfig::kPoseBlendSpeed * deltaTime);
		flail_ += (flailTarget - flail_) * blend;
		float sitBlend = blend;
		if (sitTarget > sit_)
		{
			sitBlend = 1.0f - std::exp(-DirectionConfig::kSitDropSpeed * deltaTime);
		}
		sit_ += (sitTarget - sit_) * sitBlend;
		breathe_ += (breatheTarget - breathe_) * blend;
		//構えるのはぱっと速く
		const float fightBlend = 1.0f - std::exp(-DirectionConfig::kFightBlendSpeed * deltaTime);
		fight_ += (fightTarget - fight_) * fightBlend;
		cheer_ += (cheerTarget - cheer_) * fightBlend;
	}

	//尻もちは足を前に投げ出して後ろへ手をつき、少し沈む
	RigPose PlayerPose::SitPose()
	{
		RigPose sit;
		sit.legForwardL = 85.0f;
		sit.legForwardR = 85.0f;
		sit.waistLean = -12.0f;
		sit.armForwardL = -40.0f;
		sit.armForwardR = -40.0f;
		sit.armOutL = 20.0f;
		sit.armOutR = 20.0f;
		sit.bob = -DirectionConfig::kSitSink;
		return sit;
	}

	//今のじたばたと尻もちの割合からパーツの姿勢を作る
	RigPose PlayerPose::MakeRigPose() const
	{
		if (kind_ == Kind::Dangle)
		{
			//足を垂らして交互に揺らし、腕を広げたまま体を回す
			const float swing = std::sin(time_ * 11.0f);
			RigPose dangle;
			dangle.armForwardL = 45.0f + 9.0f * swing;
			dangle.armForwardR = 45.0f - 9.0f * swing;
			dangle.armOutL = 37.0f;
			dangle.armOutR = 37.0f;
			dangle.legForwardL = 13.0f + 23.0f * swing;
			dangle.legForwardR = 13.0f - 23.0f * swing;
			dangle.legOutL = 7.0f;
			dangle.legOutR = 7.0f;
			dangle.bodyTilt = 14.0f;
			dangle.headRoll = 8.0f * swing;
			RigPose pose = LerpPose(RigPose{}, dangle, flail_);
			pose.spin = spin_;
			return pose;
		}

		//じたばたは腕を上下にばたばた、足を交互にけって、頭をふるふる
		const float speed = DirectionConfig::kFlailSpeed;
		RigPose flail;
		flail.armForwardL = 60.0f + 70.0f * std::sin(time_ * speed);
		flail.armForwardR = 60.0f - 70.0f * std::sin(time_ * speed);
		flail.armOutL = 50.0f + 30.0f * std::sin(time_ * speed * 0.8f);
		flail.armOutR = 50.0f + 30.0f * std::cos(time_ * speed * 0.8f);
		flail.legForwardL = 40.0f * std::sin(time_ * speed * 0.9f);
		flail.legForwardR = -40.0f * std::sin(time_ * speed * 0.9f);
		flail.headRoll = 10.0f * std::sin(time_ * speed * 0.4f);
		flail.waistLean = -10.0f;

		const RigPose sit = SitPose();

		//呼吸は体がほんの少し上下して、肩と腕がゆらゆら
		const float breath = std::sin(time_ * DirectionConfig::kBreatheSpeed);
		RigPose breathe;
		breathe.bob = DirectionConfig::kBreatheBob * breath;
		breathe.armOutL = 6.0f + 2.5f * breath;
		breathe.armOutR = 6.0f + 2.5f * breath;
		breathe.waistLean = -1.5f * breath;
		breathe.headNod = -1.5f * breath;

		//ファイティングポーズは両こぶしを胸の前に上げて少し内へ寄せ、足を前後に開いて前かがみ、
		//首をかしげて、ぴょこぴょこはずむ
		const float bounce = std::abs(std::sin(time_ * DirectionConfig::kFightBounceSpeed));
		RigPose fight;
		fight.armForwardL = 75.0f;
		fight.armForwardR = 60.0f;
		fight.armOutL = -18.0f;
		fight.armOutR = -12.0f;
		fight.waistLean = 10.0f;
		fight.waistTwist = -10.0f;
		fight.headRoll = 8.0f;
		fight.headNod = 4.0f;
		fight.legForwardL = 18.0f;
		fight.legForwardR = -12.0f;
		fight.legOutL = 10.0f;
		fight.legOutR = 10.0f;
		fight.bob = DirectionConfig::kFightBounce * bounce;
		fight.squash = 1.0f - 0.05f * (1.0f - bounce);

		//わーいは両手を真上より少し開いてふりふりし、胸をそらして上を向き、足を少し開く
		const float wave = std::sin(time_ * DirectionConfig::kCheerWaveSpeed);
		RigPose cheer;
		cheer.armForwardL = 160.0f + 8.0f * wave;
		cheer.armForwardR = 160.0f - 8.0f * wave;
		cheer.armOutL = 30.0f + 12.0f * wave;
		cheer.armOutR = 30.0f - 12.0f * wave;
		cheer.waistLean = -10.0f;
		cheer.headNod = -12.0f;
		cheer.headRoll = 6.0f * wave;
		cheer.legOutL = 12.0f;
		cheer.legOutR = 12.0f;

		RigPose pose = LerpPose(RigPose{}, flail, flail_);
		pose = LerpPose(pose, cheer, cheer_);
		pose = LerpPose(pose, breathe, breathe_);
		pose = LerpPose(pose, fight, fight_);
		pose = LerpPose(pose, sit, sit_);
		//ばねで飛ぶときや空から降ってくるときに、駒みたいに体を回す
		pose.spin = spin_;
		return pose;
	}
}
