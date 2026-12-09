#include "Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/BossCoatConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../Config/TalkConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

//Gameのうち、ボスのつやつやのコーティングがカキーン、キラーン、パリーンとなる所と、座りこんだボスのタコ殴りのドパッとした手ごたえ
namespace App
{
	//座りこんだボスの足元からheightだけ上の所
	Vector3 Game::GetSeatedFocus(float height) const
	{
		return bossFall_.GetBossFeet() + Vector3{ 0.0f, height, 0.0f };
	}

	//コーティングの値をボスと落ちる間のパーツのボスと登場のボスに渡して、かけらと粒とフラッシュを進める
	void Game::ApplyCoatLook()
	{
		//試しに座りこむ前の形態へ戻したら、コーティングをつけ直す
		const bool isSeatedPhase = boss_->GetPhaseController().GetPhase().isSeated;
		const bool isBeating = phase_ == GamePhase::CoatBreak || phase_ == GamePhase::SeatedBoss || phase_ == GamePhase::BeatFinish;
		if (!coat_.IsCoated() && !isSeatedPhase && !isBeating && !isCleared_)
		{
			coat_.Reset();
		}
		//合体しきって威嚇し始めたらキラーン
		if (opening_.ConsumeRoarStart())
		{
			coat_.Shine(BossCoatConfig::kEntranceShine);
		}
		const float deltaTime = GetDeltaTime();
		coat_.Update(deltaTime);
		const float packed = coat_.GetPacked();
		boss_->SetCoat(packed);
		bossFall_.SetCoat(packed);
		opening_.SetCoat(packed);

		//フィニッシュの間はかけらと粒もスローにする
		const float rate = beatShow_.GetTimeRate();
		coatChips_.Update(deltaTime * rate);
		pops_.Update(deltaTime * rate);
		beatShow_.UpdateFlash(deltaTime);
	}

	//落下ダメージの瞬間に、コーティングがカキーンとピカッと光り、形態が進むほど多くのかけらと火花を散らす
	void Game::OnFallKakiin(int32_t phaseIndex)
	{
		using namespace BossCoatConfig;
		if (!coat_.IsCoated())
		{
			return;
		}
		coat_.Shine(kFallShine);
		const size_t index = static_cast<size_t>(std::clamp(phaseIndex, 0, static_cast<int32_t>(kFallChips.size()) - 1));
		coatChips_.Burst(GetSeatedFocus(kFocusHeight), kFallChips[index], kFallSparks[index], kFallChipSpeed[index]);
	}

	//座りこんだボスへカメラを寄せて、コーティングが剥がれる演出を始める
	void Game::BeginCoatBreak()
	{
		beatShow_.BeginBreak(GetSeatedFocus(BossCoatConfig::kFocusHeight));
		phase_ = GamePhase::CoatBreak;
	}

	//ひびが走ってピキッ、一瞬止まってパリーン、「え…」とぷるぷるさせ、カメラが戻ったらタコ殴りへ
	void Game::UpdateCoatBreak(float deltaTime)
	{
		using namespace BossCoatConfig;
		const BossBeatShow::BreakStep step = beatShow_.UpdateBreak(deltaTime, *camera_);
		if (coat_.IsCoated())
		{
			coat_.SetCrack(step.crack);
		}
		if (step.isPoke)
		{
			bossFall_.PokeSeated(kCrackPokeSquash);
			direction_.Shake(kCrackShake);
		}
		if (step.isBreakNow)
		{
			coat_.Break();
			const Vector3 focus = GetSeatedFocus(kFocusHeight);
			coatChips_.Burst(focus, kBreakChips, kBreakSparks, kBreakChipSpeed);
			pops_.Burst(focus, 0, 0, BossBeatConfig::kHitSparkles, -1.0f);
			direction_.Shake(kBreakShake);
			Audio::PlaySE(SoundConfig::kTileBreak, SoundConfig::kSeVolume);
			Audio::PlaySE(SoundConfig::kBossGroundPunch, SoundConfig::kSeVolume);
		}
		if (step.isTremble)
		{
			bossFall_.PokeSeated(kTrembleSquash);
		}
		bossFall_.UpdateSeated(deltaTime, *camera_);
		//剥がれきったら、まん中へぜぇぜぇ歩いて座りこみ、がっくりうなだれてタコ殴りへ
		if (step.isDone)
		{
			phase_ = GamePhase::SeatedBoss;
			StartSeatWalk();
		}
	}

	void Game::BeginBokobokoTalk()
	{
		using namespace BossBeatConfig;
		constexpr float pi = std::numbers::pi_v<float>;
		camera_->ResetShot();
		const Vector3 battleAngle = camera_->GetViewRotate();
		//手前の柵を向くプレイヤーを、その正面から映す
		const float frontYaw = (kPlayerShotFacingYaw - 180.0f) * (pi / 180.0f);
		bokobokoShotTurn_ = { kPlayerShotPitch - battleAngle.x,
			std::remainder(frontYaw - battleAngle.y, 2.0f * pi), 0.0f };
		player_->TurnForPose(kPlayerShotFacingYaw);
		bokobokoTalkTimer_ = 0.0f;
		isBokobokoTalkShown_ = false;
		phase_ = GamePhase::BokobokoTalk;
	}

	void Game::UpdateBokobokoTalk(float deltaTime)
	{
		using namespace BossBeatConfig;
		constexpr float lineEnd = kPlayerShotCloseUpStart + TalkConfig::kBokobokoTalkTime;
		constexpr float returnStart = lineEnd + TalkConfig::kStuckBurstTime;
		constexpr float end = returnStart + kPlayerShotMoveTime;
		const float previous = bokobokoTalkTimer_;
		if (previous < kPlayerShotCloseUpStart)
		{
			bokobokoTalkTimer_ = std::min(previous + deltaTime, kPlayerShotCloseUpStart);
		}
		else if (isBokobokoTalkShown_)
		{
			bokobokoTalkTimer_ += deltaTime;
		}
		else if (player_->IsPoseFinished())
		{
			stuckTalk_.Show(StuckTalk::Line::Bokoboko);
			isBokobokoTalkShown_ = true;
			//セリフが出たら、顔へグッと寄って両目をキランと光らせる
			bokobokoShine_.Start();
		}
		if (bokobokoTalkTimer_ >= end || !boss_->GetPhaseController().GetPhase().isSeated)
		{
			EndBokobokoTalk();
			return;
		}

		const float approach = bokobokoTalkTimer_ - kPlayerShotTurnTime;
		const float t = std::clamp(std::min(approach, end - bokobokoTalkTimer_) / kPlayerShotMoveTime, 0.0f, 1.0f);
		const float eased = t * t * (3.0f - 2.0f * t);
		//セリフが出たら顔へグッと寄り、はじけたらいつものアップへ戻る
		const float face = bokobokoShine_.GetFaceZoom();
		const float focusHeight = std::lerp(TalkConfig::kPlayerBody.height * 0.5f + kPlayerShotFocusLift, bokobokoShine_.GetFaceFocusHeight(), face);
		const Vector3 target = player_->GetPosition() + Vector3{ 0.0f, focusHeight, 0.0f };
		camera_->SetPitchOffset(bokobokoShotTurn_.x * eased);
		camera_->SetFocusOffset(camera_->GetCenteringOffset(target) * eased);
		camera_->SetOrbit(bokobokoShotTurn_.y * eased, target);
		const float depth = Dot(target - camera_->GetViewPosition(), camera_->GetViewForward());
		const float advance = std::max(depth - kPlayerShotDistance, 0.0f) * eased;
		camera_->SetFocusOffset(camera_->GetFocusOffset() + camera_->GetOrbitForward(0.0f) * advance);
		const float base = camera_->GetBaseOrthoSize();
		camera_->SetOrthoSize(std::lerp(base, base * kPlayerShotZoom, eased) * std::lerp(1.0f, bokobokoShine_.GetFaceZoomRate(), face));
		bossFall_.UpdateSeated(deltaTime, *camera_);

		if (previous < kPlayerShotTurnTime && bokobokoTalkTimer_ >= kPlayerShotTurnTime)
		{
			player_->SnapPoseYaw(kPlayerShotFacingYaw);
		}
		if (previous < kPlayerShotCloseUpStart && bokobokoTalkTimer_ >= kPlayerShotCloseUpStart)
		{
			player_->StartPose();
		}
		if (previous < lineEnd && bokobokoTalkTimer_ >= lineEnd)
		{
			stuckTalk_.Burst();
			bokobokoShine_.Stop();
		}
		bokobokoShine_.Update(deltaTime, player_->GetPosition(), *camera_);
	}

	void Game::EndBokobokoTalk()
	{
		camera_->ResetShot();
		player_->EndPose();
		stuckTalk_.HideNow();
		bokobokoShine_.Clear();
		phase_ = GamePhase::SeatedBoss;
	}

	//今の1発の盛り上がりの分だけcountを増やす
	int32_t Game::BurstCount(int32_t count) const
	{
		return static_cast<int32_t>(std::lround(static_cast<float>(count) * beatShow_.GetHitRate()));
	}

	//タコ殴りの1発で、1発ごとに色を変えて多くなる星とハートとキラキラと光る粒を頭からはじけさせ、画面のふちを光らせる
	void Game::OnSeatedHit()
	{
		using namespace BossBeatConfig;
		beatShow_.CountHit(false);
		const Vector3 focus = bossFall_.GetSeatedHeadPoint({ 0.0f, kHeadCenter, 0.0f });
		pops_.Burst(focus, BurstCount(kHitStars), BurstCount(kHitHearts), BurstCount(kHitSparkles), beatShow_.GetHitHue());
		coatChips_.Burst(focus, 0, BurstCount(kHitChips), BossCoatConfig::kFallChipSpeed[0]);
		direction_.Shake(beatShow_.GetHitShake());
	}

	//最後の1発で、頭から虹色の粒をいつもの何倍もはじけさせ、白く光らせてスローにし、頭が起き上がりながらボスへ寄り始める
	void Game::BeginBeatFinish()
	{
		using namespace BossBeatConfig;
		beatShow_.CountHit(true);
		const Vector3 focus = bossFall_.GetSeatedHeadPoint({ 0.0f, kHeadCenter, 0.0f });
		bossFall_.SetSeatedBowed(false);
		pops_.Burst(focus, kHitStars * kFinishBurstRate, kHitHearts * kFinishBurstRate, kHitSparkles * kFinishBurstRate, -1.0f);
		coatChips_.Burst(focus, 0, kHitChips * kFinishBurstRate, BossCoatConfig::kBreakChipSpeed);
		direction_.Shake(kFinishShake);
		Audio::PlaySE(SoundConfig::kBossGroundPunch, SoundConfig::kSeVolume);
		beatShow_.BeginFinish(GetSeatedFocus(BossCoatConfig::kFocusHeight));
		phase_ = GamePhase::BeatFinish;
	}

	//スローのまま座りこんだボスを動かし、寄りきって見せたらボスのやられ演出へ
	void Game::UpdateBeatFinish(float deltaTime)
	{
		bossFall_.UpdateSeated(deltaTime * beatShow_.GetTimeRate(), *camera_);
		if (beatShow_.UpdateFinish(deltaTime, *camera_))
		{
			BeginBossDefeat(boss_->GetPosition());
		}
	}
}
