#include "PlayerEdgeHop.h"
#include "../../Config/BossFallConfig.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//fromから道のマスを順に跳ぶ。マスが多いときは全体がいちばん長い秒数に収まるように1マスを速く跳ぶ
	void PlayerEdgeHop::Begin(const Vector3& from, const std::vector<Vector3>& path, Player& player)
	{
		using namespace BossFallConfig;
		points_.clear();
		points_.push_back(from);
		points_.insert(points_.end(), path.begin(), path.end());
		hopTime_ = kChaseHopTime;
		if (!path.empty())
		{
			hopTime_ = std::clamp(kChaseMaxTime / static_cast<float>(path.size()), kChaseMinHopTime, kChaseHopTime);
		}
		timer_ = 0.0f;
		lastHop_ = 0;
		isActive_ = true;
		isCrouching_ = false;
		player.Place(from);
	}

	//ゲーム中の移動と同じように1マスずつ山なりにぴょこっと進み、跳ぶたびに向きを変えて、着いたらぐっと沈んでためる
	bool PlayerEdgeHop::Update(float deltaTime, Player& player)
	{
		if (!isActive_)
		{
			return false;
		}
		const size_t count = points_.size() - 1;
		const float hopsTime = hopTime_ * static_cast<float>(count);
		timer_ += deltaTime;
		if (timer_ < hopsTime)
		{
			const size_t hop = std::min(static_cast<size_t>(timer_ / hopTime_), count - 1);
			const float t = timer_ / hopTime_ - static_cast<float>(hop);
			const Vector3& from = points_[hop];
			const Vector3& to = points_[hop + 1];
			//1マス進み始めるたびに、そのマスの方を向いて跳ぶアニメーションを流す
			if (hop + 1 > lastHop_)
			{
				lastHop_ = hop + 1;
				player.SetFacingDirection(to - from);
				player.PlayHopAnimation();
			}
			Vector3 position = from + (to - from) * t;
			position.y += 4.0f * BossFallConfig::kHopHeight * t * (1.0f - t);
			player.SetPosition(position);
			return false;
		}

		//着いたらぐっと沈んでためる
		isCrouching_ = true;
		const Vector3& goal = points_.back();
		const float crouch = std::clamp((timer_ - hopsTime) / BossFallConfig::kCrouchTime, 0.0f, 1.0f);
		player.SetPosition(goal - Vector3{ 0.0f, BossFallConfig::kCrouchSink * std::sin(crouch * std::numbers::pi_v<float> * 0.5f), 0.0f });
		if (crouch < 1.0f)
		{
			return false;
		}
		isActive_ = false;
		return true;
	}
}
