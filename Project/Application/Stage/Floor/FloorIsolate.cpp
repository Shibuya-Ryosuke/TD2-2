#include "Floor.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Grid/FloorPathFinder.h"
#include "../../Config/FloorConfig.h"
#include "../../Config/LayerConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

//Floorのうち、島を切り離して揺らして落とす所
namespace App
{
	//ボスの島がより大きい島から切り離されていたら切り離された床にしてtrue
	bool Floor::TryIsolate(const Cell& bossCell)
	{
		//ボスの島が切り離されているか調べる
		std::vector<Cell> region;
		if (!FloorPathFinder::FindIsolatedRegion(*this, bossCell, region))
		{
			return false;
		}

		IsolateRegion(region);
		return true;
	}

	//regionのマスを切り離された床にする
	void Floor::IsolateRegion(const std::vector<Cell>& region)
	{
		RyoEngine::Audio::PlaySE(SoundConfig::kTileSeparation, SoundConfig::kSeVolume);
		for (const Cell& cell : region)
		{
			At(cell).isIsolated = true;
			dropping_.push_back(cell);
		}
	}

	//切り離された床を揺らす
	void Floor::Shake(float elapsed, float amplitude, float frequency)
	{
		const float pi = std::numbers::pi_v<float>;
		for (const Cell& cell : dropping_)
		{
			//マスごとに少しずらして揺らす
			const float phase = elapsed * frequency * pi * 2.0f + static_cast<float>(cell.x + cell.z) * 0.35f;
			Vector3 position = GetRestPosition(cell);
			position.x += amplitude * std::sin(phase);
			At(cell).position = position;
			At(cell).shakeRate = elapsed / FloorConfig::kEscapeDelay;
		}
	}

	//切り離された床を穴にする
	void Floor::Release()
	{
		if (!dropping_.empty())
		{
			RyoEngine::Audio::PlaySE(SoundConfig::kTileFall, SoundConfig::kSeVolume);
		}
		for (const Cell& cell : dropping_)
		{
			if (IsSolid(cell))
			{
				OpenHole(cell);
			}
		}
	}

	//切り離された床の1マスを、揺れをやめて元の位置に戻し、今すぐ崩れる予定にする
	bool Floor::CollapseIsolated(const Cell& cell)
	{
		if (!IsIsolated(cell))
		{
			return false;
		}
		FloorTile& tile = At(cell);
		tile.isIsolated = false;
		tile.position = GetRestPosition(cell);
		tile.shakeRate = 0.0f;
		tile.remaining = 0.0f;
		std::erase(dropping_, cell);
		return true;
	}

	//切り離された床を下げる
	void Floor::AnimateDrop(float distance)
	{
		for (const Cell& cell : dropping_)
		{
			Vector3 position = GetRestPosition(cell);
			position.y -= distance;
			At(cell).position = position;
			At(cell).dropRate = distance / LayerConfig::kFloorSpacing;
		}
	}

	//穴になった床を全部消す
	void Floor::FinishDrop()
	{
		//切り離されて落ちた床と落ちている途中の床を全部消す
		for (FloorTile& tile : tiles_)
		{
			if (!tile.isSolid)
			{
				tile.isVisible = false;
			}
		}
		dropping_.clear();
	}
}
