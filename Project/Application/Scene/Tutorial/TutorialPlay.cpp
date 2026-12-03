#include "Tutorial.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Game/Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/FallInConfig.h"
#include "../../Config/TutorialConfig.h"
#include "../../Direction/Screen/FallFollow.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>
#include <limits>

using namespace RyoEngine;

//Tutorialのうち、降ってくる、壊す、床が抜ける、落ちていく流れ
namespace App
{
	namespace
	{
		float Smooth(float progress)
		{
			const float t = std::clamp(progress, 0.0f, 1.0f);
			return t * t * (3.0f - 2.0f * t);
		}
	}

	//空からじたばた回りながら降ってきて尻もちをつき、立ち上がる間にいつもの映し方へ戻す
	void Tutorial::UpdateIntro(float deltaTime)
	{
		using namespace TutorialConfig;
		const float before = timer_ - deltaTime;
		//落ち始めたときだけ鳴らす
		if (before <= 0.0f)
		{
			Audio::PlaySE(SoundConfig::kPlayerFall, SoundConfig::kSeVolume);
		}
		if (timer_ < kIntroFallTime)
		{
			const float fall = timer_ / kIntroFallTime;
			const float drop = kIntroHeight * (1.0f - fall * fall);
			player_->SetVisible(true);
			player_->SetPosition(start_ + Vector3{ 0.0f, drop, 0.0f });
			player_->SetPoseSpin(360.0f * Smooth((fall - 0.24f) / 0.72f));
			ApplyIntroCamera(0.0f);
			return;
		}

		Floor& floor = floors_.GetCurrent();
		if (before < kIntroFallTime)
		{
			player_->Place(start_);
			player_->PlayLandingParticles();
			player_->SetPose(PlayerPose::Kind::Sit);
			floor.Jiggle(floor.GetCellAt(start_), kIntroLandJiggle);
			direction_.Shake(kIntroLandShake);
		}
		floor.Tick(deltaTime);
		const float landed = timer_ - kIntroFallTime;
		if (landed >= kIntroSitTime)
		{
			player_->SetPose(PlayerPose::Kind::Normal);
		}
		ApplyIntroCamera(Smooth(landed / kIntroPullBackTime));
		if (landed >= kIntroPullBackTime)
		{
			camera_->ResetShot();
			phase_ = Phase::Play;
			timer_ = 0.0f;
		}
	}

	//降ってくるプレイヤーを近くで追い、pullBackの割合でいつもの映し方へ戻す
	void Tutorial::ApplyIntroCamera(float pullBack)
	{
		using namespace TutorialConfig;
		const float close = 1.0f - pullBack;
		const Vector3& feet = player_->GetPosition();
		const float lookHeight = start_.y + kIntroHeight - kIntroCameraLead;
		const Vector3 target = { feet.x, std::min(feet.y, lookHeight) + kIntroFocusHeight, feet.z };
		camera_->SetPitchOffset(kIntroPitch * close);
		camera_->SetFocusOffset(camera_->GetCenteringOffset(target) * close);
		camera_->SetOrthoSize(std::lerp(kIntroOrthoSize, camera_->GetBaseOrthoSize(), pullBack));
	}

	//動いて足場を壊す。壊すたびに床と画面の揺れが強くなり、決まった数を壊したら床が揺れ始める。穴に落ちたら下からはね返して戻す
	void Tutorial::UpdatePlay(float deltaTime)
	{
		using namespace TutorialConfig;
		const PlayerCommand command = GameInput::ReadCommand();
		uiCommand_ = command;
		action_.ApplyLook(command, *player_);
		Floor& floor = floors_.GetCurrent();
		if (action_.Apply(command, *player_, floor, deltaTime))
		{
			launch_.BeginFromHole(player_->GetPosition(), FindRescueTarget());
			phase_ = Phase::Rescue;
			return;
		}
		if (action_.WasBreakSucceeded() && breakCount_ < kBreakCount)
		{
			++breakCount_;
			const float power = static_cast<float>(breakCount_);
			floor.Jiggle(floor.GetCellAt(player_->GetPosition()), kBreakJiggle * power);
			direction_.Shake(kBreakShake * power);
			if (breakCount_ >= kBreakCount)
			{
				phase_ = Phase::Rumble;
				timer_ = 0.0f;
				isCollapsing_ = false;
			}
		}
		floor.Tick(deltaTime);
	}

	//操作を止めて、跳んでいる途中ならそのまま着地させ、ハンマーをしまって壊した足場が全部落ちきるのを待つ
	//それから床全部を揺らして外から抜き、足元は最後に抜けるので、揺れている間に落ちることはない
	void Tutorial::UpdateRumble(float deltaTime)
	{
		Floor& floor = floors_.GetCurrent();
		if (!isCollapsing_)
		{
			if (action_.Apply(PlayerCommand{}, *player_, floor, deltaTime))
			{
				launch_.BeginFromHole(player_->GetPosition(), FindRescueTarget());
				phase_ = Phase::Rescue;
				return;
			}
			floor.Tick(deltaTime);
			if (!IsSettled())
			{
				timer_ = 0.0f;
				return;
			}
			if (timer_ < TutorialConfig::kRumbleDelay)
			{
				return;
			}
			isCollapsing_ = true;
			collapse_.Begin(floor, floor.GetCellAt(player_->GetPosition()), direction_);
		}
		if (!collapse_.Update(deltaTime, floor, direction_))
		{
			return;
		}
		Audio::PlaySE(SoundConfig::kPlayerFall, SoundConfig::kSeVolume);
		player_->SetPose(PlayerPose::Kind::Flail);
		phase_ = Phase::Fall;
		timer_ = 0.0f;
		fallSpeed_ = 0.0f;
		spin_ = 0.0f;
	}

	//プレイヤーが足場の上に立ってハンマーをしまい、崩れる予定の足場が1つも残っていないか
	bool Tutorial::IsSettled() const
	{
		const Floor& floor = floors_.GetCurrent();
		const bool isStanding = player_->IsGrounded() && !player_->IsJumping() && !player_->IsHammerOut() && floor.IsSolid(floor.GetCellAt(player_->GetPosition()));
		if (!isStanding)
		{
			return false;
		}
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				if (floor.IsCollapseScheduled({ x, z }))
				{
					return false;
				}
			}
		}
		return true;
	}

	//じたばた回りながら雲の下へ落ちていき、少ししたら白くおおって、おおいきったら演出なしでゲームシーンへ
	void Tutorial::UpdateFall(float deltaTime)
	{
		floors_.GetCurrent().Tick(deltaTime);
		fallSpeed_ = FallFollow::Accelerate(fallSpeed_, deltaTime);
		spin_ += FallInConfig::kSpinSpeed * deltaTime;
		player_->SetPosition(player_->GetPosition() - Vector3{ 0.0f, fallSpeed_ * deltaTime, 0.0f });
		player_->SetPoseSpin(spin_);
		FallFollow::Apply(*camera_, player_->GetPosition());
		if (timer_ >= FallInConfig::kTutorialFallTime)
		{
			cover_.FadeIn();
		}
		if (cover_.IsCovered())
		{
			isHandedOver_ = true;
			Game::SetStartMode(Game::StartMode::Entrance);
			SceneManager::ChangeScene<Game>();
		}
	}

	//降ってきた所が床ならそこ、穴なら降ってきた所にいちばん近い床
	Vector3 Tutorial::FindRescueTarget() const
	{
		const Floor& floor = floors_.GetCurrent();
		const Cell startCell = floor.GetCellAt(start_);
		if (floor.IsSolid(startCell))
		{
			return start_;
		}
		Vector3 best = start_;
		float bestDistance = std::numeric_limits<float>::infinity();
		for (int32_t z = 0; z < floor.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < floor.GetWidth(); ++x)
			{
				if (!floor.IsSolid({ x, z }))
				{
					continue;
				}
				const Vector3 center = floor.GetCellCenter({ x, z });
				const float distance = std::hypot(center.x - start_.x, center.z - start_.z);
				if (distance < bestDistance)
				{
					bestDistance = distance;
					best = center;
				}
			}
		}
		return best;
	}
}
