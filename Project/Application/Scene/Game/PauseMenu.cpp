#include "PauseMenu.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Input/GameInput.h"
#include <RyoEngine.h>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr int32_t kItemCount = PauseUi::kButtonCount; //項目の数
		constexpr float kStickThreshold = 0.5f; //右スティックをこれ以上倒したら1つ動く
		constexpr float kStickRelease = 0.3f; //右スティックをこれより戻したら次に倒せる
	}

	//ポーズの絵を読み込む
	void PauseMenu::Initialize() {
		ui_.Initialize();
	}

	//いちばん上を選んだ状態で開く
	void PauseMenu::Open()
	{
		RyoEngine::Audio::PlaySE(SoundConfig::kPauseScreen, SoundConfig::kSeVolume);
		isOpen_ = true;
		selected_ = 0;
		//開いたときに倒していたスティックでは動かさない
		isStickHeld_ = true;
		//開いたフレームから絵が出るように合わせておく
		ui_.Reset();
		ui_.Update(selected_, 0.0f);
	}

	//上下で選んで決定したものを返す
	PauseMenu::Choice PauseMenu::Update()
	{
		if (!isOpen_)
		{
			return Choice::None;
		}
		//選んだあとの項目に絵を合わせる
		const Choice choice = UpdateInput();
		ui_.Update(selected_, GetDeltaTime());
		return choice;
	}

	//入力で選んでいる項目を動かして、決定したものを返す
	PauseMenu::Choice PauseMenu::UpdateInput() {
		//WSと十字の上下
		if (GameInput::IsMenuUpTriggered())
		{
			Move(-1);
		}
		if (GameInput::IsMenuDownTriggered())
		{
			Move(1);
		}

		//右スティックは倒した瞬間だけ1つ動く
		const float stickY = GameInput::GetMenuStickY();
		if (isStickHeld_)
		{
			if (std::abs(stickY) < kStickRelease)
			{
				isStickHeld_ = false;
			}
		}
		else if (stickY > kStickThreshold)
		{
			Move(-1);
			isStickHeld_ = true;
		}
		else if (stickY < -kStickThreshold)
		{
			Move(1);
			isStickHeld_ = true;
		}

		//EnterかAで決定
		if (!GameInput::IsEnterTriggered())
		{
			return Choice::None;
		}
		RyoEngine::Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
		if (selected_ == 0)
		{
			return Choice::Resume;
		}
		if (selected_ == 1)
		{
			return Choice::Retry;
		}
		return Choice::Title;
	}

	//選んでいる項目をstepだけ上下にずらしてはしで回り込む
	void PauseMenu::Move(int32_t step)
	{
		selected_ = (selected_ + step + kItemCount) % kItemCount;
		RyoEngine::Audio::PlaySE(SoundConfig::kCursorMovement, SoundConfig::kSeVolume);
	}

	//開いている間だけメニューを描く
	void PauseMenu::Draw() {
		if (!isOpen_) {
			return;
		}
		ui_.Draw();
	}
}
