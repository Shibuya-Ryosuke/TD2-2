#include "TutorialCollapse.h"
#include "../../Config/TutorialConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/Floor.h"
#include <algorithm>
#include <cstdlib>

using namespace RyoEngine;

namespace App
{
	//床全部を切り離して赤く揺らし、いわなだれを起こして、足元から遠いマスほど先に抜けるように順番を決める
	void TutorialCollapse::Begin(Floor& floor, const Cell& foot, GameDirection& direction)
	{
		using namespace TutorialConfig;
		std::vector<Cell> region;
		int32_t farthest = 1;
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (floor.IsSolid(cell))
				{
					region.push_back(cell);
					farthest = std::max(farthest, std::max(std::abs(x - foot.x), std::abs(z - foot.z)));
				}
			}
		}
		floor.IsolateRegion(region);

		//揺れ終わってから、いちばん外から順に抜けて、足元は最後
		drops_.clear();
		for (const Cell& cell : region)
		{
			const int32_t distance = std::max(std::abs(cell.x - foot.x), std::abs(cell.z - foot.z));
			float time = kRumbleTime + kWaveTime * (1.0f - static_cast<float>(distance) / static_cast<float>(farthest));
			if (distance == 0)
			{
				time = kRumbleTime + kWaveTime + kFootDelay;
			}
			drops_.push_back({ cell, time });
		}
		foot_ = foot;
		timer_ = 0.0f;
		shakeTimer_ = 0.0f;
		isSecondRockslide_ = false;
		direction.StartRockslide(kRockslideLevel);
	}

	//揺れている間は床と画面を揺らし続け、2回目のいわなだれを起こし、順番が来たマスから抜いていく
	bool TutorialCollapse::Update(float deltaTime, Floor& floor, GameDirection& direction)
	{
		using namespace TutorialConfig;
		timer_ += deltaTime;
		floor.Shake(timer_, kTileShakeDistance, kTileShakeFrequency);
		shakeTimer_ -= deltaTime;
		if (shakeTimer_ <= 0.0f && timer_ < kRumbleTime + kWaveTime)
		{
			shakeTimer_ = kRumbleShakeInterval;
			direction.Shake(kRumbleShake);
		}
		if (!isSecondRockslide_ && timer_ >= kSecondRockslideTime)
		{
			isSecondRockslide_ = true;
			direction.StartRockslide(kRockslideLevel);
		}
		for (const Drop& drop : drops_)
		{
			if (timer_ >= drop.time)
			{
				floor.CollapseIsolated(drop.cell);
			}
		}
		floor.Tick(deltaTime);
		return !floor.IsSolid(foot_);
	}
}
