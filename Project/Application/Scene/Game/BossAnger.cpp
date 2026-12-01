#include "BossAnger.h"
#include "../../Config/AngerConfig.h"

namespace App
{
	//層が変わったら0からためる
	void BossAnger::Reset()
	{
		broken_ = 0;
		stage_ = 0;
		isRisen_ = false;
	}

	//壊した数を足して、届いたいちばん上の段階にする
	void BossAnger::AddBroken(int32_t count)
	{
		broken_ += count;
		int32_t stage = 0;
		for (size_t i = 0; i < AngerConfig::kSteps.size(); ++i)
		{
			if (broken_ >= AngerConfig::kSteps[i].minBroken)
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
		const int32_t top = static_cast<int32_t>(AngerConfig::kSteps.size()) - 1;
		return static_cast<float>(stage_) / static_cast<float>(top);
	}

	//今の段階の倍率
	float BossAnger::GetDamageRate() const
	{
		return AngerConfig::kSteps[static_cast<size_t>(stage_)].damageRate;
	}

	//段階が上がっていたらtrueを返して忘れる
	bool BossAnger::ConsumeRise()
	{
		const bool isRisen = isRisen_;
		isRisen_ = false;
		return isRisen;
	}
}
