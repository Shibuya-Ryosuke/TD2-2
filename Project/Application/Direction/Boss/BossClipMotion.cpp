#include "BossClipMotion.h"
#include "../../Config/BossClipConfig.h"
#include "../../Object/Boss/Boss.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//aからbへのrateの割合の所で、rateは0から1におさえる
		float Mix(float a, float b, float rate)
		{
			return a + (b - a) * std::clamp(rate, 0.0f, 1.0f);
		}
	}

	//待機の立ち姿から始める
	void BossClipMotion::Reset()
	{
		clip_ = BossClipConfig::kStandClip;
		clipTime_ = 0.0f;
		mode_ = Mode::Idle;
		timer_ = 0.0f;
		time_ = 0.0f;
		announceTotal_ = 0.0f;
		afterTimer_ = -1.0f;
		stampFallTimer_ = -1.0f;
		stampRiseTimer_ = -1.0f;
		fallSpeed_ = 0.0f;
		isRushRunning_ = false;
		squash_ = 0.0f;
	}

	//ボスの攻撃と移動から今の動きを決める。攻撃は、予告中から戻りまで、その攻撃の動きにする
	BossClipMotion::Mode BossClipMotion::ChooseMode(const Boss& boss) const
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
		if (boss.GetCenterJump().IsActive())
		{
			return Mode::CenterJump;
		}
		if (boss.GetSpike().IsActive())
		{
			return Mode::Spike;
		}
		if (boss.GetMissile().IsActive())
		{
			return Mode::Missile;
		}
		if (boss.GetSpearVolley().IsActive())
		{
			return Mode::Spear;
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
		const bool isLanding = mode_ == Mode::Leap || (mode_ == Mode::Land && timer_ < BossClipConfig::kLandTime);
		if (isLanding)
		{
			return Mode::Land;
		}
		return Mode::Idle;
	}

	//動きが変わったら、時間と予告の長さを最初からにする
	void BossClipMotion::ChangeMode(Mode mode)
	{
		if (mode == mode_)
		{
			return;
		}
		mode_ = mode;
		timer_ = 0.0f;
		announceTotal_ = 0.0f;
		afterTimer_ = -1.0f;
		stampFallTimer_ = -1.0f;
		stampRiseTimer_ = -1.0f;
		isRushRunning_ = false;
		cycle_ = 0;
	}

	//予告の間は、予告の始めから終わりまでで0からstrikeまで進め、予告が終わる瞬間にstrikeで叩く
	//予告が終わったら、strikeから最後の秒endまでふつうの速さで流して、最後の姿勢で止める
	float BossClipMotion::MakeStrikeTime(const AttackBase& attack, float strike, float end, float loopStart)
	{
		if (attack.IsAnnouncing())
		{
			const float remaining = attack.GetAnnouncementRemaining();
			announceTotal_ = std::max(announceTotal_, remaining);
			afterTimer_ = -1.0f;
			if (announceTotal_ <= 0.0f)
			{
				return strike;
			}
			return strike * (1.0f - remaining / announceTotal_);
		}
		if (afterTimer_ < 0.0f)
		{
			afterTimer_ = 0.0f;
		}
		if (loopStart < 0.0f)
		{
			return std::min(strike + afterTimer_, end);
		}
		return LoopAfterEnd(strike + afterTimer_, loopStart, end);
	}

	//endを過ぎたら、loopStartからendをくり返す秒にする。くり返すたびに回数を増やすので、glbのボスが今の姿勢から混ぜて戻す
	float BossClipMotion::LoopAfterEnd(float time, float loopStart, float end)
	{
		if (time <= end)
		{
			cycle_ = 0;
			return time;
		}
		const float span = std::max(end - loopStart, 0.1f);
		const float over = time - end;
		cycle_ = 1 + static_cast<int32_t>(over / span);
		return loopStart + std::fmod(over, span);
	}

	//予告の間はためのアニメーションを引きのばし、動き始めたら走りをくり返し、止まったら立ち姿へ戻す
	void BossClipMotion::UpdateRush(const Boss& boss)
	{
		using namespace BossClipConfig;
		const Rush& rush = boss.GetRush();
		if (rush.IsAnnouncing())
		{
			clip_ = kRushStartClip;
			clipTime_ = MakeStrikeTime(rush, kRushStartEnd, kRushStartEnd);
			return;
		}
		const Vector3 move = boss.GetPosition() - lastPosition_;
		if (Length(Vector3{ move.x, 0.0f, move.z }) > kRushMoveEpsilon)
		{
			isRushRunning_ = true;
		}
		else if (isRushRunning_)
		{
			//走り終えたら立ち姿へ
			clip_ = kStandClip;
			clipTime_ = 0.0f;
			return;
		}
		if (!isRushRunning_)
		{
			clip_ = kRushStartClip;
			clipTime_ = kRushStartEnd;
			return;
		}
		//走りは最初と最後の姿勢が同じなので、そのままくり返す
		clip_ = kRushRunClip;
		clipTime_ = std::fmod(time_, kRushRunEnd);
	}

	//予告の間にしゃがみ、跳び上がりを1回流して空中の構えで待ち、落ち始めたら落ちる動き、着地したら戻るまで流す
	//空中の構えで待つ間は、船をこぐ動きをくり返す
	void BossClipMotion::UpdateStamp(const Boss& boss, float deltaTime)
	{
		using namespace BossClipConfig;
		const Stamp& stamp = boss.GetStamp();
		clip_ = kStampClip;
		if (stamp.IsAnnouncing())
		{
			clipTime_ = MakeStrikeTime(stamp, kStampCrouchEnd, kStampCrouchEnd);
			return;
		}
		if (stamp.IsAirborne())
		{
			afterTimer_ = -1.0f;
			const bool isFalling = stamp.IsLockedInAir() && fallSpeed_ > kStampFallSpeed;
			if (isFalling || stampFallTimer_ >= 0.0f)
			{
				if (stampFallTimer_ < 0.0f)
				{
					stampFallTimer_ = 0.0f;
				}
				stampFallTimer_ += deltaTime;
				clipTime_ = std::min(kStampFallStart + stampFallTimer_, kStampFallHold);
				return;
			}
			if (stampRiseTimer_ < 0.0f)
			{
				stampRiseTimer_ = 0.0f;
			}
			stampRiseTimer_ += deltaTime;
			clipTime_ = std::min(kStampCrouchEnd + stampRiseTimer_, kStampAirPose);
			if constexpr (kStampRowEnabled)
			{
				const float rowTime = stampRiseTimer_ - (kStampAirPose - kStampCrouchEnd);
				if (rowTime >= 0.0f)
				{
					clip_ = kStampRowClip;
					clipTime_ = std::fmod(rowTime, kStampRowLoop);
				}
			}
			return;
		}
		//着地してからは、ふつうの速さで最後まで流す
		if (afterTimer_ < 0.0f)
		{
			afterTimer_ = 0.0f;
		}
		clipTime_ = std::min(kStampLanding + afterTimer_, kStampEnd);
	}

	//予告の間はしゃがみ、跳んでいる間はジャンプの空中、着いたら積み木を操作して槍を撃つ
	void BossClipMotion::UpdateCenterJump(const Boss& boss)
	{
		using namespace BossClipConfig;
		const CenterJump& jump = boss.GetCenterJump();
		if (jump.IsAnnouncing())
		{
			clip_ = kJumpClip;
			clipTime_ = MakeStrikeTime(jump, kJumpTakeoff, kJumpTakeoff);
			return;
		}
		if (jump.IsAirborne())
		{
			clip_ = kJumpClip;
			afterTimer_ = -1.0f;
			clipTime_ = std::min(kJumpTakeoff + timer_, kJumpLanding);
			return;
		}
		//着いてからは、積み木を操作する動きを最初からふつうの速さで流す
		if (clip_ != kSpearClip)
		{
			afterTimer_ = 0.0f;
		}
		clip_ = kSpearClip;
		clipTime_ = LoopAfterEnd(std::max(afterTimer_, 0.0f), kSpearLoopStart, kSpearEnd);
	}

	//ボスの動きから今のアニメーションと秒と足元を決める
	void BossClipMotion::Update(const Boss& boss, float deltaTime)
	{
		using namespace BossClipConfig;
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

		if (mode_ == Mode::Idle)
		{
			clip_ = kStandClip;
			clipTime_ = 0.0f;
			squash_ = -kBreathStretch * std::sin(time_ * kBreathSpeed);
		}
		else if (mode_ == Mode::Walk)
		{
			//1マスの間に決まった回数だけ歩く。最初と最後の姿勢が同じなので、マスが変わってもつながる。床の高さのまま歩く
			const float cycle = std::fmod(boss.GetJumpProgress() * kWalkCyclesPerCell, 1.0f);
			clip_ = kWalkClip;
			clipTime_ = cycle * kWalkEnd;
			feet_.y = boss.GetJumpGroundY();
		}
		else if (mode_ == Mode::Leap)
		{
			float rate = boss.GetJumpProgress();
			if (rate < 0.0f)
			{
				rate = 0.5f;
			}
			clip_ = kJumpClip;
			clipTime_ = Mix(kJumpTakeoff, kJumpLanding, rate);
		}
		else if (mode_ == Mode::Land)
		{
			clip_ = kJumpClip;
			clipTime_ = Mix(kJumpLanding, kJumpEnd, timer_ / kLandTime);
		}
		else if (mode_ == Mode::Rush)
		{
			UpdateRush(boss);
		}
		else if (mode_ == Mode::Punch)
		{
			clip_ = kPunchClip;
			clipTime_ = MakeStrikeTime(boss.GetGroundPunch(), kPunchStrike, kPunchEnd, kPunchLoopStart);
		}
		else if (mode_ == Mode::Stamp)
		{
			UpdateStamp(boss, deltaTime);
		}
		else if (mode_ == Mode::Spike)
		{
			clip_ = kSpikeClip;
			clipTime_ = MakeStrikeTime(boss.GetSpike(), kSpikeStrike, kSpikeEnd, kSpikeLoopStart);
		}
		else if (mode_ == Mode::Missile)
		{
			clip_ = kMissileClip;
			clipTime_ = MakeStrikeTime(boss.GetMissile(), kMissileStrike, kMissileEnd, kMissileLoopStart);
		}
		else if (mode_ == Mode::Spear)
		{
			clip_ = kSpearClip;
			clipTime_ = MakeStrikeTime(boss.GetSpearVolley(), kSpearStrike, kSpearEnd, kSpearLoopStart);
		}
		else if (mode_ == Mode::CenterJump)
		{
			UpdateCenterJump(boss);
		}
		lastPosition_ = position;
	}
}
