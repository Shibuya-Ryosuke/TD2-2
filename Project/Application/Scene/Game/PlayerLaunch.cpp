#include "PlayerLaunch.h"
#include "../../Config/TutorialConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//足場がぐっと沈むところから始める
	void PlayerLaunch::Begin(const Vector3& from, const Vector3& target)
	{
		from_ = from;
		hole_ = from;
		target_ = target;
		timer_ = 0.0f;
		riseTime_ = 0.0f;
		spinTimer_ = 0.0f;
		stage_ = Stage::Windup;
	}

	//穴の下までじたばた落ちるところから始める
	void PlayerLaunch::BeginFromHole(const Vector3& from, const Vector3& target)
	{
		from_ = from;
		hole_ = from;
		target_ = target;
		timer_ = 0.0f;
		riseTime_ = 0.0f;
		spinTimer_ = 0.0f;
		stage_ = Stage::Drop;
	}

	//ためて、くるくる飛んで、尻もちで着く
	bool PlayerLaunch::Update(float deltaTime, Player& player, Floor& floor, GameDirection& direction)
	{
		if (stage_ == Stage::Idle)
		{
			return true;
		}
		timer_ += deltaTime;

		//だんだん速く穴の下まで落ちながら穴のまん中へ寄り、下でボヨン！とはね返される
		if (stage_ == Stage::Drop)
		{
			if (timer_ <= deltaTime)
			{
				hole_ = FindHoleTop(floor);
			}
			const float t = std::clamp(timer_ / TutorialConfig::kRescueDropTime, 0.0f, 1.0f);
			Vector3 position = from_ + (hole_ - from_) * t;
			position.y = from_.y - TutorialConfig::kRescueDropDepth * t * t;
			player.SetPose(PlayerPose::Kind::Flail);
			player.SetPosition(position);
			if (t < 1.0f)
			{
				return false;
			}
			from_ = position;
			direction.Shake(TutorialConfig::kLaunchShake);

			//吹っ飛ぶ山の上りはじめと同じ速さで、穴をまっすぐ上る
			const float riseSpeed = 4.0f * TutorialConfig::kLaunchHeight / TutorialConfig::kLaunchTime;
			riseTime_ = std::max(hole_.y - from_.y, 0.0f) / riseSpeed;
			spinTimer_ = 0.0f;
			stage_ = Stage::Rise;
			timer_ = 0.0f;
			return false;
		}

		//落ちた穴をまっすぐ上って、床の高さに出たらそのまま吹っ飛ぶ
		if (stage_ == Stage::Rise)
		{
			spinTimer_ += deltaTime;
			const float t = std::clamp(timer_ / std::max(riseTime_, 0.0001f), 0.0f, 1.0f);
			player.SetPose(PlayerPose::Kind::Flail);
			player.SetPosition(from_ + (hole_ - from_) * t);
			player.SetPoseSpin(MakeSpin());
			if (t < 1.0f)
			{
				return false;
			}
			from_ = hole_;
			stage_ = Stage::Fly;
			timer_ = 0.0f;
			return false;
		}

		//足場と一緒にぐっと沈んでじたばた
		if (stage_ == Stage::Windup)
		{
			const float t = std::clamp(timer_ / TutorialConfig::kLaunchWindupTime, 0.0f, 1.0f);
			player.SetPose(PlayerPose::Kind::Flail);
			player.SetPosition(from_ + Vector3{ 0.0f, -TutorialConfig::kLaunchWindupSink * t * t, 0.0f });
			if (t < 1.0f)
			{
				return false;
			}

			//ボヨン！と足場がはねてハートが散る
			const Cell from = floor.GetCellAt(from_);
			if (floor.Contains(from))
			{
				floor.Jiggle(from, TutorialConfig::kLaunchJiggle);
			}
			direction.Shake(TutorialConfig::kLaunchShake);
			stage_ = Stage::Fly;
			timer_ = 0.0f;
			return false;
		}

		//横はまっすぐ、縦は高く上がって、くるくる回りながらじたばたし、向いていた方を向いて着く
		if (stage_ == Stage::Fly)
		{
			spinTimer_ += deltaTime;
			const float t = std::clamp(timer_ / TutorialConfig::kLaunchTime, 0.0f, 1.0f);
			Vector3 position = from_ + (target_ - from_) * t;
			position.y += 4.0f * TutorialConfig::kLaunchHeight * t * (1.0f - t);
			player.SetPosition(position);
			//向きは変えずに体だけ回し、ちょうど何回転かして飛ぶ前と同じ向きで着く
			player.SetPoseSpin(MakeSpin());
			if (t < 1.0f)
			{
				return false;
			}

			//どすんと尻もち
			player.SetPoseSpin(0.0f);
			player.Land(target_);
			player.SetPose(PlayerPose::Kind::Sit);
			floor.Jiggle(floor.GetCellAt(target_), TutorialConfig::kLaunchLandJiggle);
			player.PlayLandingParticles();
			direction.Shake(TutorialConfig::kLaunchShake);
			stage_ = Stage::Land;
			timer_ = 0.0f;
			return false;
		}

		//少し座ってから立ち上がる
		if (timer_ < TutorialConfig::kLaunchSitTime)
		{
			return false;
		}
		player.SetPose(PlayerPose::Kind::Normal);
		stage_ = Stage::Idle;
		return true;
	}

	//落ちた所の穴のまん中の、床の高さの所で、穴でなければ落ちた所の真上の床の高さ
	Vector3 PlayerLaunch::FindHoleTop(const Floor& floor) const
	{
		Vector3 top = { from_.x, floor.GetHeight(), from_.z };
		const Cell cell = floor.GetCellAt(from_);
		if (floor.Contains(cell) && !floor.IsSolid(cell))
		{
			const Vector3 center = floor.GetCellCenter(cell);
			top = { center.x, floor.GetHeight(), center.z };
		}
		return top;
	}

	//穴を上るのと吹っ飛ぶのを通して、ちょうど何回転かして飛ぶ前と同じ向きで着くように回す角度
	float PlayerLaunch::MakeSpin() const
	{
		const float total = riseTime_ + TutorialConfig::kLaunchTime;
		const float rate = std::clamp(spinTimer_ / total, 0.0f, 1.0f);
		return 360.0f * static_cast<float>(TutorialConfig::kLaunchSpinTurns) * rate;
	}
}
