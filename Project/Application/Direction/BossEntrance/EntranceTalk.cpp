#include "EntranceTalk.h"
#include "../../Config/EntranceConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/Floor.h"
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

	//しゃべり始める
	void EntranceTalk::Begin()
	{
		line_ = 0;
		time_ = 0.0f;
		hasLine_ = false;
		isRageStart_ = false;
		stompCount_ = 0;
		isHopLanded_ = false;
		from_ = BossPose{};
	}

	//セリフが変わったら前の姿勢を覚え、跳ねて着いたときと地団駄で下ろしたときに床と画面を揺らす
	void EntranceTalk::Update(size_t line, float lineTime, Floor& floor, GameDirection& direction, const Vector3& feet)
	{
		using namespace EntranceConfig;
		isRageStart_ = false;
		if (!hasLine_ || line != line_)
		{
			if (hasLine_)
			{
				from_ = MakePose();
			}
			hasLine_ = true;
			line_ = line;
			stompCount_ = 0;
			isHopLanded_ = false;
			direction.Shake(kTalkLineShake);
			isRageStart_ = line == 2;
		}
		time_ = lineTime;
		const Cell cell = floor.GetCellAt(feet);
		if (line_ == 0 && !isHopLanded_ && time_ >= kShockHopTime)
		{
			isHopLanded_ = true;
			direction.Shake(kShockLandShake);
			floor.Jiggle(cell, kShockLandJiggle);
		}
		if (line_ == 2)
		{
			const int32_t landed = static_cast<int32_t>(time_ / kRageStompTime);
			if (landed > stompCount_)
			{
				stompCount_ = landed;
				direction.Shake(kRageStompShake);
				floor.Jiggle(cell, kRageStompJiggle);
			}
		}
	}

	//今の姿勢で、セリフが変わったら前の姿勢からなめらかに移る
	BossPose EntranceTalk::MakePose() const
	{
		return LerpBossPose(from_, MakeLinePose(line_, time_), Smooth(time_ / EntranceConfig::kTalkBlendTime));
	}

	//セリフの番号と秒数の姿勢
	BossPose EntranceTalk::MakeLinePose(size_t line, float time) const
	{
		if (line == 0)
		{
			return MakeShockPose(time);
		}
		if (line == 1)
		{
			return MakePointPose(time);
		}
		return MakeRagePose(time);
	}

	//びっくりで跳ねている高さ
	float EntranceTalk::GetHop() const
	{
		using namespace EntranceConfig;
		if (line_ != 0 || time_ >= kShockHopTime)
		{
			return 0.0f;
		}
		const float t = time_ / kShockHopTime;
		return 4.0f * kShockHopHeight * t * (1.0f - t);
	}

	//両手をばんざいして胸をそらし、跳ねている間は足を縮め、着いたらぶるぶる震える
	BossPose EntranceTalk::MakeShockPose(float time) const
	{
		using namespace EntranceConfig;
		const float tremble = std::sin(time * 40.0f);
		BossPose pose;
		pose.bodyLean = -18.0f;
		pose.headNod = -25.0f;
		pose.headRoll = 4.0f * tremble;
		pose.armForwardL = 165.0f + 5.0f * tremble;
		pose.armForwardR = 165.0f - 5.0f * tremble;
		pose.armOutL = 35.0f;
		pose.armOutR = 35.0f;
		pose.legOutL = 18.0f;
		pose.legOutR = 18.0f;
		if (time < kShockHopTime)
		{
			const float tuck = std::sin(time / kShockHopTime * std::numbers::pi_v<float>);
			pose.legForwardL = 25.0f * tuck;
			pose.legForwardR = 25.0f * tuck;
		}
		return pose;
	}

	//右肩を前へひねって右腕でプレイヤーを指さし、言葉に合わせてぐいぐい突き出す
	BossPose EntranceTalk::MakePointPose(float time) const
	{
		using namespace EntranceConfig;
		const float jab = std::max(std::sin(time * kPointJabSpeed), 0.0f);
		BossPose pose;
		pose.bodyLean = 12.0f + 4.0f * jab;
		pose.bodyTwist = -18.0f;
		pose.headNod = 6.0f;
		pose.armForwardR = 95.0f + kPointJab * jab;
		pose.armOutR = -5.0f;
		pose.armForwardL = 10.0f;
		pose.armOutL = 35.0f;
		pose.legForwardR = 10.0f;
		pose.legForwardL = -8.0f;
		pose.legOutL = 14.0f;
		pose.legOutR = 14.0f;
		return pose;
	}

	//両腕を下げてこぶしをふるわせ、頭を下げてにらみ、決まった間ごとに左右交互に足をドンと踏む
	BossPose EntranceTalk::MakeFumePose(float time)
	{
		using namespace EntranceConfig;
		const float tremble = std::sin(time * kFumeTremble);
		BossPose pose;
		pose.bodyLean = kFumeLean;
		pose.headNod = kFumeHeadNod;
		pose.headRoll = kFumeTrembleAngle * tremble;
		pose.armForwardL = kFumeArmForward + kFumeTrembleAngle * tremble;
		pose.armForwardR = kFumeArmForward - kFumeTrembleAngle * tremble;
		pose.armOutL = kFumeArmOut;
		pose.armOutR = kFumeArmOut;
		pose.legOutL = 14.0f;
		pose.legOutR = 14.0f;

		//決まった間ごとに、左右の足を交互に上げてドンと踏む
		const float cycle = std::fmod(time, kFumeStompInterval);
		if (cycle < kFumeStompTime)
		{
			const float lift = std::sin(std::numbers::pi_v<float> * cycle / kFumeStompTime);
			const int32_t step = static_cast<int32_t>(time / kFumeStompInterval);
			float side = 1.0f;
			if (step % 2 == 0)
			{
				pose.legForwardL = kFumeLegLift * lift;
			}
			else
			{
				side = -1.0f;
				pose.legForwardR = kFumeLegLift * lift;
			}
			pose.bodyRoll = 5.0f * lift * side;
		}
		return pose;
	}

	//両腕を交互に振り上げて上を向いて怒り、左右交互に足を上げてドスドス地団駄を踏む
	BossPose EntranceTalk::MakeRagePose(float time) const
	{
		using namespace EntranceConfig;
		const float swing = std::sin(time * kRageArmSpeed);
		const float phase = time / kRageStompTime;
		const int32_t step = static_cast<int32_t>(phase);
		const float lift = std::sin((phase - static_cast<float>(step)) * std::numbers::pi_v<float>);
		BossPose pose;
		pose.bodyLean = -10.0f;
		pose.headNod = -18.0f;
		pose.armForwardL = 150.0f + kRageArmSwing * swing;
		pose.armForwardR = 150.0f - kRageArmSwing * swing;
		pose.armOutL = 30.0f;
		pose.armOutR = 30.0f;
		pose.legOutL = 16.0f;
		pose.legOutR = 16.0f;
		float side = 1.0f;
		if (step % 2 == 0)
		{
			pose.legForwardL = kRageLegLift * lift;
		}
		else
		{
			side = -1.0f;
			pose.legForwardR = kRageLegLift * lift;
		}
		pose.bodyRoll = 8.0f * lift * side;
		return pose;
	}
}
