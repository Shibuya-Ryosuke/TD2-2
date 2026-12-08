#include "BossFallShow.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/BossDamageConfig.h"
#include "BossFallParticles.h"
#include "BossFallPoses.h"
#include "../../Config/BossFallConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return clamped * clamped * (3.0f - 2.0f * clamped);
		}

		//つぶれてからぽよんと戻るばねで、timeがマイナスなら0
		float Spring(float time, float amount)
		{
			if (time < 0.0f)
			{
				return 0.0f;
			}
			return amount * std::exp(-BossFallConfig::kSlamSpringDamping * time) * std::cos(BossFallConfig::kSlamSpringSpeed * time);
		}

		//fromからtoへ近い回り方でtだけ回した度数
		float LerpAngle(float from, float to, float t)
		{
			float delta = std::fmod(to - from + 540.0f, 360.0f) - 180.0f;
			if (delta < -180.0f)
			{
				delta += 360.0f;
			}
			return from + delta * t;
		}
	}

	//パーツと煙と光の輪を用意する
	void BossFallShow::Initialize()
	{
		rig_.Initialize();
		sweat_.Initialize();
		BossFallParticles::Initialize();
		state_ = State::Hidden;
	}

	//feetの位置でfaceYawDeg度を向いて、足元がなくなって「えっ」となる
	void BossFallShow::Begin(const Vector3& feet, float faceYawDeg)
	{
		feet_ = feet;
		faceYawDeg_ = faceYawDeg;
		yawDeg_ = faceYawDeg;
		sweat_.Clear();
		state_ = State::Notice;
		timer_ = 0.0f;
		slamTimer_ = -1.0f;
		hitTimer_ = -1.0f;
		flash_ = 0.0f;
		damageTimer_ = -1.0f;
		bow_ = 0.0f;
		isBowed_ = false;
		Update(0.0f);
	}

	//じたばた落ち始める
	void BossFallShow::StartFlail()
	{
		noticeAtFlail_ = MakePose();
		state_ = State::Flail;
		timer_ = 0.0f;
	}

	//ドスンと叩きつけられて座りこみ、足元から煙を広げる
	void BossFallShow::Slam()
	{
		flailAtSlam_ = MakePose();
		state_ = State::Hurt;
		timer_ = 0.0f;
		slamTimer_ = 0.0f;
		BossFallParticles::SlamPuff(feet_);
	}

	//足場が当たってsquashだけむぎゅっとつぶれて白く光る
	void BossFallShow::Hit(float squash)
	{
		hitTimer_ = 0.0f;
		hitSquash_ = squash;
		flash_ = BossFallConfig::kHitFlash;
	}

	//yawDeg度の向きへ回りながら起き上がる
	void BossFallShow::BeginGetUp(float yawDeg)
	{
		getUpYawDeg_ = yawDeg;
		state_ = State::GetUp;
		timer_ = 0.0f;
	}

	//座りこみからやっと立って、ぜぇぜぇとgoalまで歩き始める
	void BossFallShow::BeginTrudge(const Vector3& goal, float walkTime)
	{
		trudgeWalkTime_ = std::max(walkTime, 0.01f);
		lastBreath_ = 0.0f;
		lastStep_ = 0.0f;
		trudgeFrom_ = feet_;
		trudgeTo_ = { goal.x, feet_.y, goal.z };
		trudgeYawDeg_ = std::atan2(trudgeTo_.x - trudgeFrom_.x, trudgeTo_.z - trudgeFrom_.z) * (180.0f / std::numbers::pi_v<float>);
		isBowed_ = false;
		state_ = State::Trudge;
		timer_ = 0.0f;
	}

	//立つ間は歩く向きへ回り、歩く間は左右にふらつきながら足元を寄せて、終わりの方で座る向きへ回る
	//吐き始めるたびに口から白いもくもくと頭から汗を出し、右足を引きずり始めるたびにも汗を飛ばす。着いたらどすんと座りこんでうなだれる
	void BossFallShow::UpdateTrudge()
	{
		using namespace BossFallConfig;
		const float breath = std::sin(timer_ * kTrudgeBreathSpeed);
		if (lastBreath_ > 0.0f && breath <= 0.0f)
		{
			BossFallParticles::BreathPuff(rig_.GetHeadPoint(kBreathMouth));
			sweat_.Burst(rig_.GetHeadPoint(kSweatHead), kSweatPerBreath);
		}
		lastBreath_ = breath;
		const float step = std::sin(timer_ * kTrudgeStepSpeed);
		if (timer_ >= kTrudgeRiseTime && lastStep_ > 0.0f && step <= 0.0f)
		{
			sweat_.Burst(rig_.GetHeadPoint(kSweatHead), kSweatPerDrag);
		}
		lastStep_ = step;
		if (timer_ < kTrudgeRiseTime)
		{
			yawDeg_ = LerpAngle(faceYawDeg_, trudgeYawDeg_, Smooth(timer_ / kTrudgeRiseTime));
			return;
		}
		const float walk = std::clamp((timer_ - kTrudgeRiseTime) / trudgeWalkTime_, 0.0f, 1.0f);
		//進む向きに対して横へ、歩き始めと終わりは小さく、まん中ほど大きくふらつく
		const Vector3 along = trudgeTo_ - trudgeFrom_;
		const float length = std::sqrt(along.x * along.x + along.z * along.z);
		Vector3 side{};
		if (length > 0.0001f)
		{
			side = { along.z / length, 0.0f, -along.x / length };
		}
		const float weaveAngle = (timer_ - kTrudgeRiseTime) * kTrudgeWeaveSpeed;
		const float envelope = std::sin(walk * std::numbers::pi_v<float>);
		//左足でぐっと踏み出す間は速く、右足を引きずる間はおそく進む。歩き始めと終わりはずらさないので、着く時間は変わらない
		const float walkSeconds = trudgeWalkTime_;
		const float surge = kTrudgeDragSurge * (1.0f - std::cos(timer_ * kTrudgeStepSpeed)) / (kTrudgeStepSpeed * walkSeconds);
		const float progress = std::clamp(Smooth(walk) + surge * envelope * envelope, 0.0f, 1.0f);
		feet_ = trudgeFrom_ + along * progress + side * (kTrudgeWeave * std::sin(weaveAngle) * envelope);
		const float turn = std::clamp((walk - (1.0f - kTrudgeTurnRate)) / kTrudgeTurnRate, 0.0f, 1.0f);
		const float weaveYaw = kTrudgeWeaveYawDeg * std::cos(weaveAngle) * envelope;
		yawDeg_ = LerpAngle(trudgeYawDeg_ + weaveYaw, faceYawDeg_, Smooth(turn));
		if (walk >= 1.0f)
		{
			feet_ = trudgeTo_;
			yawDeg_ = faceYawDeg_;
			Slam();
			isBowed_ = true;
		}
	}

	//起き上がり終わったか
	bool BossFallShow::IsGetUpFinished() const
	{
		return state_ == State::GetUp && timer_ >= BossFallConfig::kGetUpTime;
	}

	//今の場面の姿勢
	BossPose BossFallShow::MakePose() const
	{
		if (state_ == State::Notice)
		{
			//立ち姿から「えっ」へ
			return LerpBossPose(BossFallPoses::StandPose(), BossFallPoses::NoticePose(timer_), Smooth(timer_ / BossFallConfig::kPoseBlendTime));
		}
		if (state_ == State::Flail)
		{
			//「えっ」からすぐにじたばたへ
			return LerpBossPose(noticeAtFlail_, BossFallPoses::FlailPose(timer_), Smooth(timer_ / BossFallConfig::kPoseBlendTime));
		}
		if (state_ == State::Hurt)
		{
			//一瞬で手足が投げ出されてから、頭を押さえて座りこむ
			const float blend = BossFallConfig::kPoseBlendTime;
			if (timer_ < blend)
			{
				return LerpBossPose(flailAtSlam_, BossFallPoses::SlamPose(), Smooth(timer_ / blend));
			}
			const BossPose sit = LerpBossPose(BossFallPoses::SlamPose(), BossFallPoses::HurtSitPose(timer_), Smooth((timer_ - blend) / BossFallConfig::kHurtSettleTime));
			if (bow_ <= 0.0f)
			{
				return sit;
			}
			//うなだれて、叩かれたら頭がさらにかくんと下がる
			BossPose bowed = LerpBossPose(sit, BossFallPoses::BowSitPose(timer_), Smooth(bow_));
			bowed.headNod += Spring(hitTimer_, BossBeatConfig::kBonkNod) * bow_;
			bowed.bodyLean += Spring(hitTimer_, BossBeatConfig::kBonkLean) * bow_;
			return bowed;
		}
		if (state_ == State::Trudge)
		{
			//座りこみからよろよろ立って、そのままぜぇぜぇ歩く
			return LerpBossPose(BossFallPoses::HurtSitPose(timer_), BossFallPoses::TrudgePose(timer_), Smooth(timer_ / BossFallConfig::kTrudgeRiseTime));
		}
		//起き上がりは座りこみからいつもの立ち姿へ
		return LerpBossPose(BossFallPoses::HurtSitPose(timer_), BossFallPoses::StandPose(), Smooth(timer_ / BossFallConfig::kGetUpTime));
	}

	//姿勢とつぶれと光を進めて行列を確定する
	void BossFallShow::Update(float deltaTime)
	{
		if (state_ == State::Hidden)
		{
			return;
		}
		timer_ += deltaTime;
		if (slamTimer_ >= 0.0f)
		{
			slamTimer_ += deltaTime;
		}
		if (hitTimer_ >= 0.0f)
		{
			hitTimer_ += deltaTime;
		}
		flash_ *= std::exp(-BossFallConfig::kHitFlashDecay * deltaTime);
		if (isBowed_)
		{
			bow_ = std::min(bow_ + deltaTime / BossBeatConfig::kBowTime, 1.0f);
		}
		else
		{
			bow_ = std::max(bow_ - deltaTime / BossBeatConfig::kUnbowTime, 0.0f);
		}

		//起き上がるときはいつもの向きへ回る
		if (state_ == State::GetUp)
		{
			yawDeg_ = LerpAngle(faceYawDeg_, getUpYawDeg_, Smooth(timer_ / BossFallConfig::kGetUpTime));
		}
		if (state_ == State::Trudge)
		{
			UpdateTrudge();
		}

		//ドスンのつぶれと、足場が当たったつぶれを足す。歩いている間は、右足を引きずるたびに体ががくっと沈む
		float squash = Spring(slamTimer_, BossFallConfig::kSlamSquash) + Spring(hitTimer_, hitSquash_);
		if (state_ == State::Trudge && timer_ >= BossFallConfig::kTrudgeRiseTime)
		{
			squash += BossFallConfig::kTrudgeStepDip * std::max(-std::sin(timer_ * BossFallConfig::kTrudgeStepSpeed), 0.0f);
		}
		sweat_.Update(deltaTime);
		const BossPose pose = MakePose();
		rig_.Apply(pose, feet_, yawDeg_, squash);
		//座りこみや起き上がりで足が床にうまったら、その分だけ体ごと持ち上げる
		if (state_ == State::Hurt || state_ == State::GetUp || state_ == State::Trudge)
		{
			const float sunk = feet_.y - rig_.GetLowestFootY();
			if (sunk > 0.0f)
			{
				rig_.Apply(pose, feet_ + Vector3{ 0.0f, sunk, 0.0f }, yawDeg_, squash);
			}
		}
		ApplyFlash(deltaTime);
	}

	//落下ダメージを受けたら、だんだん弱まりながら赤と白に交互にチカチカ光り、ほかは白い光
	void BossFallShow::ApplyFlash(float deltaTime)
	{
		using namespace BossDamageConfig;
		if (damageTimer_ < 0.0f || damageTimer_ >= kBlinkTime)
		{
			rig_.SetFlash(flash_);
			return;
		}
		damageTimer_ += deltaTime;
		const float power = kBlinkPower * (1.0f - std::clamp(damageTimer_ / kBlinkTime, 0.0f, 1.0f));
		Vector3 color = kBlinkWhite;
		if (static_cast<int32_t>(damageTimer_ / kBlinkInterval) % 2 == 0)
		{
			color = kBlinkRed;
		}
		rig_.SetFlash(std::max(power, flash_), color);
	}

	//見えているときだけパーツを描く
	void BossFallShow::Draw()
	{
		if (state_ == State::Hidden)
		{
			return;
		}
		rig_.Draw();
		sweat_.Draw();
	}

	//カメラで映すときの胸のあたり
	Vector3 BossFallShow::GetFocus() const
	{
		return feet_ + Vector3{ 0.0f, BossFallConfig::kBossFocusHeight, 0.0f };
	}

	//足場が飛んでいく先
	Vector3 BossFallShow::GetHitTarget() const
	{
		return feet_ + Vector3{ 0.0f, BossFallConfig::kBarrageTargetHeight, 0.0f };
	}
}
