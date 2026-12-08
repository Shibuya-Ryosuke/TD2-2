#include "BossAnger.h"
#include "../../Object/Boss/Phase/BossPhaseTable.h"
#include <algorithm>

namespace App
{
	//層が変わったら0からためる
	void BossAnger::Reset()
	{
		broken_ = 0;
		collapsed_ = 0;
		stage_ = 0;
		isRisen_ = false;
	}

	//壊した数を足して、届いたいちばん上の段階にする
	void BossAnger::AddBroken(int32_t count)
	{
		broken_ += count;
		const std::array<BossAngerStep, kBossAngerStepCount>& steps = BossPhaseTable::GetCommon().angerSteps;
		int32_t stage = 0;
		for (size_t i = 0; i < steps.size(); ++i)
		{
			if (broken_ >= steps[i].minBroken)
			{
				stage = static_cast<int32_t>(i);
			}
		}
		if (stage > stage_)
		{
			isRisen_ = true;
		}
		stage_ = stage;
	}

	//段階をいちばん上で1になる割合にする
	float BossAnger::GetLevel() const
	{
		const int32_t top = kBossAngerStepCount - 1;
		return static_cast<float>(stage_) / static_cast<float>(top);
	}

	//崩れた床1枚ごとに落下ダメージの倍率を上げる
	float BossAnger::GetDamageRate() const
	{
		const BossCommonSettings& settings = BossPhaseTable::GetCommon();
		return std::min(1.0f + static_cast<float>(collapsed_) * settings.fallDamageRatePerTile, settings.maxFallDamageRate);
	}

	float BossAnger::GetMaxDamageRate() const
	{
		return BossPhaseTable::GetCommon().maxFallDamageRate;
	}

	//今の段階の倍率をtuningにかける
	void BossAnger::ApplyRates(BossTuning& tuning) const
	{
		const BossAngerStep& step = BossPhaseTable::GetCommon().angerSteps[static_cast<size_t>(stage_)];
		//速さで割るので0にならないようにする
		const float speedRate = std::max(0.01f, step.attackSpeedRate);

		//移動速度
		tuning.moveSpeed *= step.moveSpeedRate;

		//攻撃予告。秒数にかける
		tuning.rushWindup *= step.announcementRate;
		tuning.groundPunchAnnouncement *= step.announcementRate;
		tuning.stampAnnouncement *= step.announcementRate;
		tuning.stampHoverDuration *= step.announcementRate;
		tuning.missileTrackDuration *= step.announcementRate;
		tuning.spikeWarning *= step.announcementRate;

		//直前攻撃予告。秒数にかける
		tuning.stampLockDuration *= step.finalWarningRate;
		tuning.spearBlinkTime *= step.finalWarningRate;
		tuning.volleyBlinkTime *= step.finalWarningRate;

		//攻撃速度。速さにはかけて、秒数と間隔は割る
		tuning.rushSpeed *= speedRate;
		tuning.missileSpeed *= speedRate;
		tuning.spearSpeed *= speedRate;
		tuning.volleySpeed *= speedRate;
		tuning.stampFallDuration /= speedRate;
		tuning.spikeRiseDuration /= speedRate;
		tuning.spearInterval /= speedRate;
		tuning.volleyInterval /= speedRate;
	}

	//段階が上がっていたらtrueを返して忘れる
	bool BossAnger::ConsumeRise()
	{
		const bool isRisen = isRisen_;
		isRisen_ = false;
		return isRisen;
	}
}
