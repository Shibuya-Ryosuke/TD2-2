#include "PlayerSpring.h"
#include "../../Config/BossFallConfig.h"
#include "../../Object/Player/Player.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//fromで足場ごとぐっと沈み始める
	void PlayerSpring::Begin(const Vector3& from, const Vector3& landing, Player& player)
	{
		from_ = from;
		landing_ = landing;
		position_ = from;
		timer_ = 0.0f;
		stage_ = Stage::Windup;
		player.SetPose(PlayerPose::Kind::Flail);
	}

	//ぐっと沈んで、ボヨン！と高く飛び、くるくる回って下の層へ尻もちで着き、少し座ってから立ち上がる
	PlayerSpring::Event PlayerSpring::Update(float deltaTime, Player& player)
	{
		using namespace BossFallConfig;
		if (stage_ == Stage::Idle)
		{
			return Event::None;
		}
		timer_ += deltaTime;

		//足場と一緒にぐっと沈んでじたばた
		if (stage_ == Stage::Windup)
		{
			const float t = std::clamp(timer_ / kSpringWindupTime, 0.0f, 1.0f);
			position_ = from_ - Vector3{ 0.0f, kSpringWindupSink * t * t, 0.0f };
			player.SetPose(PlayerPose::Kind::Flail);
			player.SetPosition(position_);
			if (t < 1.0f)
			{
				return Event::None;
			}
			from_ = position_;
			stage_ = Stage::Fly;
			timer_ = 0.0f;
			return Event::Launched;
		}

		//横はまっすぐ、縦は高く上がってから下の層まで下り、体だけちょうど何回転かして飛ぶ前と同じ向きで着く
		if (stage_ == Stage::Fly)
		{
			const float t = std::clamp(timer_ / kSpringTime, 0.0f, 1.0f);
			position_ = from_ + (landing_ - from_) * t;
			position_.y += 4.0f * kSpringHeight * t * (1.0f - t);
			player.SetPosition(position_);
			player.SetPoseSpin(360.0f * static_cast<float>(kSpringSpinTurns) * t);
			if (t < 1.0f)
			{
				return Event::None;
			}

			//どすんと尻もち
			position_ = landing_;
			player.SetPoseSpin(0.0f);
			player.Land(landing_);
			player.SetPose(PlayerPose::Kind::Sit);
			stage_ = Stage::Sit;
			timer_ = 0.0f;
			return Event::Landed;
		}

		//少し座ってから立ち上がる
		if (timer_ < kSpringSitTime)
		{
			return Event::None;
		}
		player.SetPose(PlayerPose::Kind::Normal);
		stage_ = Stage::Idle;
		return Event::Finished;
	}
}
