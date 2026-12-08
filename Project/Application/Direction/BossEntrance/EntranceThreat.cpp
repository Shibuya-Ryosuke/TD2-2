#include "EntranceThreat.h"
#include "../../Config/EntranceConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/Floor.h"
#include "../../../Engine/Audio/Audio.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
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

	//ほえるところから始める
	void EntranceThreat::Begin()
	{
		SetStep(Step::Roar);
		rumbleTimer_ = EntranceConfig::kRoarRumbleInterval;
		stompCount_ = 0;
	}

	//威嚇を変える
	void EntranceThreat::SetStep(Step step)
	{
		step_ = step;
		timer_ = 0.0f;
	}

	//ほえている間は画面を揺らし直し、足踏みは下ろした瞬間にドスン、指さしたらぐらっと揺らす
	void EntranceThreat::Update(float deltaTime, Floor& floor, GameDirection& direction, const Vector3& feet)
	{
		using namespace EntranceConfig;
		if (step_ == Step::Done)
		{
			return;
		}
		timer_ += deltaTime;
		if (step_ == Step::Roar)
		{
			rumbleTimer_ -= deltaTime;
			if (rumbleTimer_ <= 0.0f)
			{
				rumbleTimer_ = kRoarRumbleInterval;
				direction.Shake(kRoarRumble);
			}
			if (timer_ >= kRoarTime)
			{
				SetStep(Step::Stomp);
			}
			return;
		}
		if (step_ == Step::Stomp)
		{
			//1歩ごとの、足を下ろしきる時間を過ぎたらドスン
			const float stepTime = kStompTime / static_cast<float>(kStompCount);
			const float landAt = stepTime * kStompLandRate + stepTime * static_cast<float>(stompCount_);
			if (stompCount_ < kStompCount && timer_ >= landAt)
			{
				++stompCount_;
				Audio::PlaySE(SoundConfig::kBossEntranceStep, SoundConfig::kSeVolume);
				direction.Shake(kStompShake);
				floor.Jiggle(floor.GetCellAt(feet), kStompJiggle);
			}
			if (timer_ >= kStompTime)
			{
				SetStep(Step::Point);
				direction.Shake(kPointShake);
			}
			return;
		}
		if (timer_ >= kPointTime)
		{
			SetStep(Step::Done);
		}
	}

	//今の威嚇の姿勢。前の威嚇の姿勢から、なめらかに移る
	BossPose EntranceThreat::MakePose() const
	{
		using namespace EntranceConfig;
		if (step_ == Step::Roar)
		{
			return LerpBossPose(BossPose{}, MakeRoarPose(), Smooth(timer_ / kRoarBlendTime));
		}
		if (step_ == Step::Stomp)
		{
			return LerpBossPose(MakeRoarPose(), MakeStompPose(), Smooth(timer_ / kStompBlendTime));
		}
		return MakePointPose();
	}

	//両腕を大きく広げて胸をそらし、上を向いてほえる
	BossPose EntranceThreat::MakeRoarPose() const
	{
		const float shout = std::sin(timer_ * 20.0f);
		BossPose pose;
		pose.sink = 0.05f;
		pose.bodyLean = -20.0f;
		pose.headNod = -28.0f + 3.0f * shout;
		pose.armForwardL = 35.0f;
		pose.armForwardR = 35.0f;
		pose.armOutL = 85.0f + 4.0f * shout;
		pose.armOutR = 85.0f - 4.0f * shout;
		pose.legOutL = 16.0f;
		pose.legOutR = 16.0f;
		return pose;
	}

	//1歩の中で足を上げている割合。ゆっくり上げて少しためて、一気に下ろす
	float EntranceThreat::GetStompLift(float stepTime) const
	{
		using namespace EntranceConfig;
		const float riseEnd = kStompLandRate - kStompDropRate;
		if (stepTime < riseEnd)
		{
			return Smooth(stepTime / riseEnd);
		}
		if (stepTime < kStompLandRate)
		{
			const float drop = (stepTime - riseEnd) / kStompDropRate;
			return 1.0f - drop * drop;
		}
		return 0.0f;
	}

	//こぶしを外に構えて、左、右の順に足を高く上げてドスンと下ろし、上げた足と反対へ体を傾ける
	BossPose EntranceThreat::MakeStompPose() const
	{
		using namespace EntranceConfig;
		const float stepLength = kStompTime / static_cast<float>(kStompCount);
		const int32_t index = std::min(static_cast<int32_t>(timer_ / stepLength), kStompCount - 1);
		const float stepTime = (timer_ - stepLength * static_cast<float>(index)) / stepLength;
		const float lift = GetStompLift(stepTime);
		//下ろした直後は少し沈む
		float impact = 0.0f;
		if (stepTime >= kStompLandRate)
		{
			impact = 1.0f - Smooth((stepTime - kStompLandRate) / (1.0f - kStompLandRate));
		}
		BossPose pose;
		pose.sink = 0.12f * impact;
		pose.bodyLean = 8.0f;
		pose.headNod = -8.0f;
		pose.armForwardL = 25.0f;
		pose.armForwardR = 25.0f;
		pose.armOutL = 50.0f;
		pose.armOutR = 50.0f;
		pose.legOutL = 14.0f;
		pose.legOutR = 14.0f;
		float side = 1.0f;
		if (index % 2 == 0)
		{
			pose.legForwardL = kStompLegLift * lift;
			pose.legOutL += 10.0f * lift;
		}
		else
		{
			side = -1.0f;
			pose.legForwardR = kStompLegLift * lift;
			pose.legOutR += 10.0f * lift;
		}
		pose.bodyRoll = kStompRoll * lift * side;
		pose.headRoll = -6.0f * lift * side;
		return pose;
	}

	//右肩を前へひねり、右腕をプレイヤーへぐいっと突き出して、少し行きすぎてから止める
	BossPose EntranceThreat::MakePointPose() const
	{
		using namespace EntranceConfig;
		BossPose point;
		point.bodyLean = 12.0f;
		point.bodyTwist = -18.0f;
		point.headNod = 6.0f;
		point.armForwardR = 95.0f;
		point.armOutR = -5.0f;
		point.armForwardL = 10.0f;
		point.armOutL = 35.0f;
		point.legForwardR = 10.0f;
		point.legForwardL = -8.0f;
		point.legOutL = 14.0f;
		point.legOutR = 14.0f;
		const float t = timer_ / kPointBlendTime;
		BossPose pose = LerpBossPose(MakeStompPose(), point, Smooth(t));
		//突き出した勢いで少し行きすぎる
		const float overshoot = std::sin(std::clamp(t * 0.5f, 0.0f, 1.0f) * std::numbers::pi_v<float>);
		pose.armForwardR += kPointOvershoot * overshoot;
		pose.bodyLean += kPointOvershoot * 0.3f * overshoot;
		return pose;
	}
}
