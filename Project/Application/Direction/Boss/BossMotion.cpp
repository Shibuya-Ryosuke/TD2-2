#include "BossMotion.h"
#include "BossPoses.h"
#include "../../Object/Boss/Boss.h"
#include "../../Config/BossMotionConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//なめらかに0から1へ
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}
	}

	//待機の立ち姿から始める
	void BossMotion::Reset()
	{
		pose_ = BossPoses::Idle(0.0f);
		squash_ = 0.0f;
		mode_ = Mode::Idle;
		timer_ = 0.0f;
		afterTimer_ = -1.0f;
		fallSpeed_ = 0.0f;
	}

	//突進、地面パンチ、スタンプ、魔法、跳ぶの順に見て、どれでもなければ着地の続きか待機にする
	BossMotion::Mode BossMotion::ChooseMode(const Boss& boss) const
	{
		if (boss.GetRush().IsActive())
		{
			return Mode::Rush;
		}
		if (boss.GetGroundPunch().IsActive())
		{
			return Mode::Punch;
		}
		if (boss.GetStamp().IsActive())
		{
			return Mode::Stamp;
		}
		if (boss.GetCenterJump().IsAirborne())
		{
			return Mode::Leap;
		}
		const bool isCasting = boss.GetCenterJump().IsActive() || boss.GetSpike().IsActive() || boss.GetMissile().IsActive() || boss.GetSpearVolley().IsActive();
		if (isCasting)
		{
			return Mode::Cast;
		}
		if (boss.GetJumpProgress() >= 0.0f)
		{
			if (boss.IsLeapJump())
			{
				return Mode::Leap;
			}
			return Mode::Walk;
		}
		//跳んでいたら少し着地の構えをしてから待機へ
		const bool isLanding = mode_ == Mode::Leap || (mode_ == Mode::Land && timer_ < BossMotionConfig::kLandTime);
		if (isLanding)
		{
			return Mode::Land;
		}
		return Mode::Idle;
	}

	//動きが変わったら時間を最初からにする
	void BossMotion::ChangeMode(Mode mode)
	{
		if (mode == mode_)
		{
			return;
		}
		mode_ = mode;
		timer_ = 0.0f;
		announceTotal_ = 0.0f;
		afterTimer_ = -1.0f;
		isRushRunning_ = false;
	}

	//ためる間は足をならし、ボスが動いている間は突っ走り、止まったら起き上がる
	BossPose BossMotion::MakeRush(const Boss& boss)
	{
		const Rush& rush = boss.GetRush();
		if (rush.IsAnnouncing())
		{
			return BossPoses::RushCharge(time_);
		}
		const Vector3 move = boss.GetPosition() - lastPosition_;
		if (Length(Vector3{ move.x, 0.0f, move.z }) > BossMotionConfig::kRushMoveEpsilon)
		{
			isRushRunning_ = true;
			afterTimer_ = 0.0f;
			return BossPoses::RushRun(time_);
		}
		if (!isRushRunning_)
		{
			return BossPoses::RushCharge(time_);
		}
		return LerpBossPose(BossPoses::RushRun(time_), BossPoses::Idle(time_), Smooth(afterTimer_ / BossMotionConfig::kRushRecoverTime));
	}

	//予告の残りに合わせて振りかぶり、予告が終わる瞬間に地面を叩いて、少し止まってから立ち姿へ戻る
	BossPose BossMotion::MakePunch(const Boss& boss)
	{
		using namespace BossMotionConfig;
		const GroundPunch& punch = boss.GetGroundPunch();
		if (punch.IsAnnouncing())
		{
			const float remaining = punch.GetAnnouncementRemaining();
			announceTotal_ = std::max(announceTotal_, remaining);
			float rate = 1.0f;
			if (announceTotal_ > 0.0f)
			{
				rate = 1.0f - remaining / announceTotal_;
			}
			afterTimer_ = -1.0f;
			if (rate < kPunchSnapRate)
			{
				return BossPoses::PunchWindup(rate / kPunchSnapRate);
			}
			return LerpBossPose(BossPoses::PunchWindup(1.0f), BossPoses::PunchSlam(), Smooth((rate - kPunchSnapRate) / (1.0f - kPunchSnapRate)));
		}
		if (afterTimer_ < 0.0f)
		{
			afterTimer_ = 0.0f;
		}
		squash_ = kPunchSquash * (1.0f - Smooth(afterTimer_ / kPunchHoldTime));
		return LerpBossPose(BossPoses::PunchSlam(), BossPoses::Idle(time_), Smooth((afterTimer_ - kPunchHoldTime) / kPunchRecoverTime));
	}

	//跳び上がってかがむ、万歳、浮いて腕をぱたぱたさせて空をこぎ、速く落ち始めたらパンチの構え、着地したら地面パンチと同じく叩いて戻る
	BossPose BossMotion::MakeStamp(const Boss& boss)
	{
		using namespace BossMotionConfig;
		if (boss.GetStamp().IsAirborne())
		{
			afterTimer_ = -1.0f;
			if (timer_ < kStampRiseTime)
			{
				return BossPoses::Leap(timer_ / kStampRiseTime * kLeapLaunchRate);
			}
			if (fallSpeed_ > kStampFallSpeed)
			{
				return BossPoses::PunchWindup(1.0f);
			}
			feet_.y += kFloatBob * std::sin(time_ * kFloatBobSpeed);
			return BossPoses::Float(time_);
		}
		if (afterTimer_ < 0.0f)
		{
			afterTimer_ = 0.0f;
		}
		squash_ = kPunchSquash * (1.0f - Smooth(afterTimer_ / kPunchHoldTime));
		return LerpBossPose(BossPoses::PunchSlam(), BossPoses::Idle(time_), Smooth((afterTimer_ - kPunchHoldTime) / kPunchRecoverTime));
	}

	//ボスの動きから目当ての姿勢と足元を決めて、今の姿勢をなめらかに寄せる
	void BossMotion::Update(const Boss& boss, float deltaTime)
	{
		using namespace BossMotionConfig;
		time_ += deltaTime;
		const Vector3 position = boss.GetPosition();
		if (deltaTime > 0.0f)
		{
			fallSpeed_ = (lastPosition_.y - position.y) / deltaTime;
		}
		ChangeMode(ChooseMode(boss));
		timer_ += deltaTime;
		if (afterTimer_ >= 0.0f)
		{
			afterTimer_ += deltaTime;
		}
		feet_ = position;
		squash_ = 0.0f;

		BossPose target = BossPoses::Idle(time_);
		if (mode_ == Mode::Idle)
		{
			squash_ = -kBreathStretch * std::sin(time_ * kBreathSpeed);
		}
		else if (mode_ == Mode::Walk)
		{
			//1マスの間に決まった歩数だけ足を出し、山なりはやめて床の高さで1歩ごとに上下する
			const float phase = boss.GetJumpProgress() * kWalkSteps * std::numbers::pi_v<float>;
			target = BossPoses::Walk(phase);
			feet_.y = boss.GetJumpGroundY() + kWalkBob * std::abs(std::sin(phase));
		}
		else if (mode_ == Mode::Leap)
		{
			float rate = boss.GetJumpProgress();
			if (rate < 0.0f)
			{
				rate = 0.5f;
			}
			target = BossPoses::Leap(rate);
			if (rate < kLeapLaunchRate)
			{
				squash_ = kLeapCrouchSquash * std::sin(std::clamp(rate / kLeapLaunchRate, 0.0f, 1.0f) * std::numbers::pi_v<float>);
			}
		}
		else if (mode_ == Mode::Land)
		{
			const float rate = Smooth(timer_ / kLandTime);
			target = LerpBossPose(BossPoses::LeapLand(), BossPoses::Idle(time_), rate);
			squash_ = kLandSquash * (1.0f - rate);
		}
		else if (mode_ == Mode::Rush)
		{
			target = MakeRush(boss);
		}
		else if (mode_ == Mode::Punch)
		{
			target = MakePunch(boss);
		}
		else if (mode_ == Mode::Stamp)
		{
			target = MakeStamp(boss);
		}
		else if (mode_ == Mode::Cast)
		{
			target = BossPoses::Cast(time_);
		}
		lastPosition_ = position;
		pose_ = LerpBossPose(pose_, target, 1.0f - std::exp(-kBlendSpeed * deltaTime));
	}
}
