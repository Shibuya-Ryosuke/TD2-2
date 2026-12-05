#include "GameTutorial.h"
#include "PlayerAction.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/TalkConfig.h"
#include "../../Config/TutorialConfig.h"
#include "../../Direction/Talk/TalkBubble.h"
#include "../../Direction/GameDirection.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include <algorithm>
#include <cmath>
#include <limits>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//0から1を、はじめと終わりがゆっくりになるように変える
		float Smooth(float progress)
		{
			const float t = std::clamp(progress, 0.0f, 1.0f);
			return t * t * (3.0f - 2.0f * t);
		}

		//0から1を、行きすぎてから戻るように変える
		float PopOut(float progress)
		{
			const float t = std::clamp(progress, 0.0f, 1.0f) - 1.0f;
			const float back = TutorialConfig::kRegrowOvershoot;
			return 1.0f + (back + 1.0f) * t * t * t + back * t * t;
		}
	}

	//場面を変える
	void GameTutorial::SetStage(Stage stage)
	{
		stage_ = stage;
		timer_ = 0.0f;
	}

	//決まったマスの上の空にプレイヤーを置いて、近くで追うカメラにする。セリフはtalkで出す
	void GameTutorial::Begin(Player& player, const Floor& floor, StageCamera& camera, TalkBubble& talk)
	{
		talk_ = &talk;
		start_ = floor.GetCellCenter({ TutorialConfig::kStartX, TutorialConfig::kStartZ });
		player.Place(start_);
		player.SetPosition(start_ + Vector3{ 0.0f, TutorialConfig::kIntroHeight, 0.0f });
		player.SetPose(PlayerPose::Kind::Flail);
		player.SetVisible(false);
		broken_.clear();
		breakCount_ = 0;
		trappedTimer_ = 0.0f;
		poppedCount_ = 0;
		isSprung_ = false;
		camera.ResetShot();
		ApplyIntroCamera(player, camera, 0.0f);
		SetStage(Stage::FallIn);
	}

	//まだ決まった数を壊していないので「おとす」を光らせるか
	bool GameTutorial::IsHinting() const
	{
		return IsPlayable() && breakCount_ < TutorialConfig::kBreakCount;
	}

	//動かせる間か、動かせる間に詰んでボヨンと戻っている間で、まだ決まった数を壊していないか
	bool GameTutorial::IsGoalShown() const
	{
		const bool isBackToPlay = stage_ == Stage::Spring && beforeRescue_ == Stage::Play;
		return (IsPlayable() || isBackToPlay) && breakCount_ < TutorialConfig::kBreakCount;
	}

	//場面ごとに進めて、壊した足場を戻しきったフレームだけtrue
	bool GameTutorial::Update(float deltaTime, Floor& floor, Player& player, PlayerAction& action, StageCamera& camera, GameDirection& direction, PlayerCommand& command)
	{
		if (stage_ == Stage::None)
		{
			return false;
		}
		timer_ += deltaTime;
		if (stage_ == Stage::FallIn)
		{
			UpdateFallIn(deltaTime, floor, player, camera, direction);
		}
		else if (stage_ == Stage::Talk || stage_ == Stage::PullBack)
		{
			UpdateTalk(deltaTime, floor, player, camera);
		}
		else if (stage_ == Stage::Play)
		{
			UpdatePlay(deltaTime, floor, player, action, direction, command);
		}
		else if (stage_ == Stage::Rescue || stage_ == Stage::Spring)
		{
			floor.Tick(deltaTime);
			RecordBroken(floor);
			if (launch_.Update(deltaTime, player, floor, direction))
			{
				SetStage(beforeRescue_);
			}
		}
		else if (stage_ == Stage::Settle)
		{
			UpdateSettle(deltaTime, floor, player, action);
		}
		else
		{
			UpdateRegrow(floor);
		}
		//戻しきったら1回だけtrueを返して、チュートリアルを終える
		if (stage_ == Stage::Done)
		{
			stage_ = Stage::None;
			return true;
		}
		return false;
	}

	//空からじたばた回りながら降ってきて尻もちをつき、立ち上がったらセリフを読み始める
	void GameTutorial::UpdateFallIn(float deltaTime, Floor& floor, Player& player, StageCamera& camera, GameDirection& direction)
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
			player.SetVisible(true);
			player.SetPosition(start_ + Vector3{ 0.0f, drop, 0.0f });
			player.SetPoseSpin(360.0f * Smooth((fall - 0.24f) / 0.72f));
			ApplyIntroCamera(player, camera, 0.0f);
			return;
		}
		if (before < kIntroFallTime)
		{
			player.Land(start_);
			player.PlayLandingParticles();
			player.SetPose(PlayerPose::Kind::Sit);
			floor.Jiggle(floor.GetCellAt(start_), kIntroLandJiggle);
			direction.Shake(kIntroLandShake);
		}
		floor.Tick(deltaTime);
		ApplyIntroCamera(player, camera, 0.0f);
		//立ち上がったら、寄ったカメラのままセリフを読む
		if (timer_ - kIntroFallTime >= kIntroSitTime)
		{
			player.SetPose(PlayerPose::Kind::Normal);
			talk_->Begin(TalkConfig::kIntroFirst, TalkConfig::kIntroCount);
			SetStage(Stage::Talk);
		}
	}

	//寄ったカメラのままセリフを読み、読み終えたらいつもの映し方へ戻していく
	void GameTutorial::UpdateTalk(float deltaTime, Floor& floor, const Player& player, StageCamera& camera)
	{
		floor.Tick(deltaTime);
		if (stage_ == Stage::Talk)
		{
			ApplyIntroCamera(player, camera, 0.0f);
			//ふきだしはプレイヤーの頭の上に出す
			const TalkTarget playerTarget = { player.GetPosition(), TalkConfig::kPlayerBody };
			talk_->Follow(camera, playerTarget, nullptr, false, deltaTime);
			if (talk_->Update(deltaTime))
			{
				SetStage(Stage::PullBack);
			}
			return;
		}
		ApplyIntroCamera(player, camera, Smooth(timer_ / TutorialConfig::kIntroPullBackTime));
		if (timer_ >= TutorialConfig::kIntroPullBackTime)
		{
			camera.ResetShot();
			SetStage(Stage::Play);
		}
	}

	//降ってくるプレイヤーを近くで追い、pullBackの割合でいつもの映し方へ戻す
	void GameTutorial::ApplyIntroCamera(const Player& player, StageCamera& camera, float pullBack) const
	{
		using namespace TutorialConfig;
		const float close = 1.0f - pullBack;
		const Vector3& feet = player.GetPosition();
		const float lookHeight = start_.y + kIntroHeight - kIntroCameraLead;
		const Vector3 target = { feet.x, std::min(feet.y, lookHeight) + kIntroFocusHeight, feet.z };
		camera.SetPitchOffset(kIntroPitch * close);
		camera.SetFocusOffset(camera.GetCenteringOffset(target) * close);
		camera.SetOrthoSize(std::lerp(kIntroOrthoSize, camera.GetBaseOrthoSize(), pullBack));
	}

	//動いて足場を壊す。壊すたびに床と画面の揺れが強くなり、決まった数を壊したら操作を止める。穴に落ちたら下からはね返して戻す
	void GameTutorial::UpdatePlay(float deltaTime, Floor& floor, Player& player, PlayerAction& action, GameDirection& direction, PlayerCommand& command)
	{
		using namespace TutorialConfig;
		command = GameInput::ReadCommand();
		action.ApplyLook(command, player);
		if (action.Apply(command, player, floor, deltaTime))
		{
			launch_.BeginFromHole(player.GetPosition(), FindRescueTarget(floor));
			beforeRescue_ = Stage::Play;
			SetStage(Stage::Rescue);
			return;
		}
		if (action.WasBreakSucceeded() && breakCount_ < kBreakCount)
		{
			++breakCount_;
			const float power = static_cast<float>(breakCount_);
			floor.Jiggle(floor.GetCellAt(player.GetPosition()), kBreakJiggle * power);
			direction.Shake(kBreakShake * power);
		}
		floor.Tick(deltaTime);
		RecordBroken(floor);
		if (breakCount_ >= kBreakCount)
		{
			SetStage(Stage::Settle);
			return;
		}
		//決まった数を壊す前に動けなくなったら、少し待ってから、壊しきったときと同じボヨンで降ってきた所へ飛ばす
		if (!IsTrapped(floor, player))
		{
			trappedTimer_ = 0.0f;
			return;
		}
		trappedTimer_ += deltaTime;
		if (trappedTimer_ < kTrappedDelay)
		{
			return;
		}
		trappedTimer_ = 0.0f;
		//飛ばしてもまた動けない床しか残っていなければ、壊しきったときと同じ流れでチュートリアルを終える
		if (!CanKeepBreaking(floor))
		{
			SetStage(Stage::Settle);
			return;
		}
		launch_.Begin(player.GetPosition(), FindRescueTarget(floor));
		beforeRescue_ = Stage::Play;
		SetStage(Stage::Spring);
	}

	//操作を止めて、跳んでいる途中ならそのまま着地させ、ハンマーをしまったら足場がボヨンとなって降ってきた所へ飛ばす
	//戻ったら、壊した足場が落ちきるのを待ってから戻し始める
	void GameTutorial::UpdateSettle(float deltaTime, Floor& floor, Player& player, PlayerAction& action)
	{
		//穴に落ちたら、下からはね返して降ってきた所へ戻すので、飛ばしたのと同じにする
		if (action.Apply(PlayerCommand{}, player, floor, deltaTime))
		{
			launch_.BeginFromHole(player.GetPosition(), FindRescueTarget(floor));
			beforeRescue_ = Stage::Settle;
			isSprung_ = true;
			SetStage(Stage::Rescue);
			return;
		}
		floor.Tick(deltaTime);
		RecordBroken(floor);
		if (!isSprung_)
		{
			if (!IsStanding(floor, player))
			{
				timer_ = 0.0f;
				return;
			}
			if (timer_ >= TutorialConfig::kSpringDelay)
			{
				launch_.Begin(player.GetPosition(), FindRescueTarget(floor));
				beforeRescue_ = Stage::Settle;
				isSprung_ = true;
				SetStage(Stage::Spring);
			}
			return;
		}
		if (!IsSettled(floor, player))
		{
			timer_ = 0.0f;
			return;
		}
		if (timer_ >= TutorialConfig::kRegrowDelay)
		{
			SetStage(Stage::Regrow);
		}
	}

	//壊した順に少しずつずらして、小さい所からぷるんと大きくして戻す
	void GameTutorial::UpdateRegrow(Floor& floor)
	{
		using namespace TutorialConfig;
		for (size_t i = 0; i < broken_.size(); ++i)
		{
			const Cell& cell = broken_[i];
			const float age = timer_ - kRegrowInterval * static_cast<float>(i);
			if (age < 0.0f)
			{
				continue;
			}
			//出始めた瞬間に戻して、ぽっと鳴らしてまわりをぷるんとさせる
			if (i >= poppedCount_)
			{
				poppedCount_ = i + 1;
				floor.RestoreTile(cell);
				floor.Jiggle(cell, kRegrowJiggle);
				Audio::PlaySE(SoundConfig::kPlayerMove, SoundConfig::kSeVolume);
			}
			const float scale = std::max(PopOut(age / kRegrowPopTime), 0.0f);
			floor.SetTileMotion(cell, floor.GetRestPosition(cell), { 0.0f, 0.0f, 0.0f }, scale);
		}
		float lastAge = timer_;
		if (!broken_.empty())
		{
			lastAge -= kRegrowInterval * static_cast<float>(broken_.size() - 1);
		}
		if (lastAge >= kRegrowPopTime + kRegrowAfterTime)
		{
			for (const Cell& cell : broken_)
			{
				floor.SetTileMotion(cell, floor.GetRestPosition(cell), { 0.0f, 0.0f, 0.0f }, 1.0f);
			}
			SetStage(Stage::Done);
		}
	}
}
