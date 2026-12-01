#include "PlayerEdgeHop.h"
#include "../../Config/BossFallConfig.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//fromからedgeまで、1マスに1回ぴょこっと進む回数を決めて始める
	void PlayerEdgeHop::Begin(const Vector3& from, const Vector3& edge, float tileSize, Player& player)
	{
		from_ = from;
		edge_ = edge;
		timer_ = 0.0f;
		isActive_ = true;
		isCrouching_ = false;
		const float distance = std::hypot(edge.x - from.x, edge.z - from.z);
		const float tile = std::max(tileSize, 0.01f);
		count_ = 0;
		if (distance > 0.01f)
		{
			count_ = std::clamp(static_cast<int32_t>(std::round(distance / tile)), 1, BossFallConfig::kHopMaxCount);
			player.SetFacingDirection(edge - from);
		}
	}

	//ゲーム中の移動と同じように1マスずつ山なりにぴょこっと進んで、着いたらぐっと沈んでためる
	bool PlayerEdgeHop::Update(float deltaTime, Player& player)
	{
		if (!isActive_)
		{
			return false;
		}
		const float hopTime = BossFallConfig::kChaseHopTime * static_cast<float>(count_);
		const float previousHop = std::floor(timer_ / BossFallConfig::kChaseHopTime);
		timer_ += deltaTime;
		if (timer_ < hopTime)
		{
			const float progress = timer_ / hopTime * static_cast<float>(count_);
			const float hop = std::floor(progress);
			const float t = progress - hop;
			//1マス進み始めるたびに跳ぶアニメーションを流す
			if (timer_ - deltaTime <= 0.0f || hop > previousHop)
			{
				player.PlayHopAnimation();
			}
			const float along = (hop + t) / static_cast<float>(count_);
			Vector3 position = from_ + (edge_ - from_) * along;
			position.y += 4.0f * BossFallConfig::kHopHeight * t * (1.0f - t);
			player.SetPosition(position);
			return false;
		}

		//ふちでぐっと沈んでためる
		isCrouching_ = true;
		const float crouch = std::clamp((timer_ - hopTime) / BossFallConfig::kCrouchTime, 0.0f, 1.0f);
		player.SetPosition(edge_ - Vector3{ 0.0f, BossFallConfig::kCrouchSink * std::sin(crouch * std::numbers::pi_v<float> * 0.5f), 0.0f });
		if (crouch < 1.0f)
		{
			return false;
		}
		isActive_ = false;
		return true;
	}
}
