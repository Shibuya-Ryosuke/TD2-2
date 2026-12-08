#include "GameOpening.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/OpeningConfig.h"
#include "../../Config/TalkConfig.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

//GameOpeningのうち、いつものカメラを登場や会話に合わせて寄せたり、いつもの映し方へ戻したりする所
namespace App
{
	//いつものカメラのまま、プレイヤーとボスの間のボス寄りを画面のまん中へ寄せて、少し大きく映す
	void GameOpening::ApplyStageShot(float deltaTime, const Player& player, StageCamera& camera)
	{
		using namespace OpeningConfig;
		if (zoom_ <= 0.0f)
		{
			zoom_ = camera.GetBaseOrthoSize();
		}
		const Vector3 bossFocus = bossFeet_ + Vector3{ 0.0f, kStageFocusHeight, 0.0f };
		const Vector3 middle = player.GetPosition() + (bossFocus - player.GetPosition()) * kStageFocusBoss;
		const float rate = 1.0f - std::exp(-kStageShotSpeed * deltaTime);
		focus_ = focus_ + (camera.GetCenteringOffset(middle) - focus_) * rate;
		zoom_ += (camera.GetBaseOrthoSize() * kStageZoom - zoom_) * rate;
		camera.SetFocusOffset(focus_);
		camera.SetOrthoSize(zoom_);
	}

	//ボスの体のまん中へ寄って、会話中の位置と大きさへ戻す
	bool GameOpening::ApplyBossLook(StageCamera& camera)
	{
		using namespace OpeningConfig;
		const float returnStart = kBossLookMoveTime + kBossLookHoldTime;
		const float end = returnStart + kBossLookMoveTime;
		const float t = std::clamp(std::min(timer_, end - timer_) / kBossLookMoveTime, 0.0f, 1.0f);
		const float eased = t * t * (3.0f - 2.0f * t);
		const Vector3 bossCenter = bossFeet_ + Vector3{ 0.0f, TalkConfig::kBossTalkBody.height * 0.5f, 0.0f };
		const Vector3 centered = camera.GetCenteringOffset(bossCenter);
		camera.SetFocusOffset(focus_ + (centered - focus_) * eased);
		camera.SetOrthoSize(zoom_ + (zoom_ * kBossLookZoom - zoom_) * eased);
		return timer_ >= end;
	}

	//会話の間は、2人の間から話す人の方へ少し寄せて少し大きく映し、2人を画面の上寄りにして下にふきだしの場所を空ける
	void GameOpening::ApplyTalkShot(float deltaTime, const Player& player, StageCamera& camera)
	{
		using namespace OpeningConfig;
		if (zoom_ <= 0.0f)
		{
			zoom_ = camera.GetBaseOrthoSize();
		}
		const Vector3 bossFocus = bossFeet_ + Vector3{ 0.0f, kStageFocusHeight, 0.0f };
		const Vector3 playerFocus = player.GetPosition() + Vector3{ 0.0f, kTalkPlayerHeight, 0.0f };
		const Vector3 middle = playerFocus + (bossFocus - playerFocus) * 0.5f;
		Vector3 speaker = playerFocus;
		if (stage_ == Stage::BossTalk)
		{
			speaker = bossFocus;
		}
		Vector3 target = middle + (speaker - middle) * kTalkFocusSpeaker;
		target.y -= kTalkLift;
		const float rate = 1.0f - std::exp(-kTalkShotSpeed * deltaTime);
		focus_ = focus_ + (camera.GetCenteringOffset(target) - focus_) * rate;
		zoom_ += (camera.GetBaseOrthoSize() * kTalkZoom - zoom_) * rate;
		camera.SetFocusOffset(focus_);
		camera.SetOrthoSize(zoom_);
	}

	//会話で寄せたカメラを、ゆっくり動き出してゆっくり止まるように、いつもの映し方へ戻す。戻しきったらtrue
	bool GameOpening::ApplyTalkBack(float deltaTime, StageCamera& camera)
	{
		using namespace OpeningConfig;
		talkBackTimer_ += deltaTime;
		const float t = std::clamp(talkBackTimer_ / kTalkBackTime, 0.0f, 1.0f);
		const float eased = t * t * (3.0f - 2.0f * t);
		const float base = camera.GetBaseOrthoSize();
		camera.SetFocusOffset(focus_ * (1.0f - eased));
		camera.SetOrthoSize(zoom_ + (base - zoom_) * eased);
		if (t < 1.0f)
		{
			return false;
		}
		camera.ResetShot();
		focus_ = { 0.0f, 0.0f, 0.0f };
		zoom_ = 0.0f;
		return true;
	}
}
