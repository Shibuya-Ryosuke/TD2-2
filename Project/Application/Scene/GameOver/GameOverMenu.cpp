#include "GameOverMenu.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Input/GameInput.h"
#include <RyoEngine.h>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr int32_t kItemCount = ResultUi::kButtonCount; //項目の数
		constexpr float kStickThreshold = 0.5f; //右スティックをこれ以上倒したら1つ動く
		constexpr float kStickRelease = 0.3f; //右スティックをこれより戻したら次に倒せる
	}

	//絵を読み込む
	void GameOverMenu::Initialize(bool isClear) {
		selected_ = 0;
		decided_ = Choice::None;
		ui_.Initialize(isClear);
	}

	//上下で選んで決定したものを返す。決めたら絵が飛んでいき終わってから返す
	GameOverMenu::Choice GameOverMenu::Update() {
		//絵が出てきてから選べる。決めたら絵を飛ばす
		if (decided_ == Choice::None && ui_.IsReady()) {
			decided_ = UpdateInput();
			if (decided_ != Choice::None) {
				ui_.Leave();
			}
		}
		//選んだあとの項目に絵を合わせる
		ui_.Update(selected_, GetDeltaTime());

		//飛んでいき終わったら、決めたものを返す
		if (decided_ != Choice::None && ui_.IsGone()) {
			const Choice choice = decided_;
			decided_ = Choice::None;
			return choice;
		}
		return Choice::None;
	}

	//入力で選んでいる項目を動かして、決定したものを返す
	GameOverMenu::Choice GameOverMenu::UpdateInput()
	{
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
		//ゲームオーバーは上がリトライ、ゲームクリアは上がタイトル
		int32_t titleIndex = 0;
		if (ui_.IsRetryFirst())
		{
			titleIndex = 1;
		}
		if (selected_ == titleIndex)
		{
			return Choice::Title;
		}
		return Choice::Retry;
	}

	//選んでいる項目をstepだけ上下にずらしてはしで回り込む
	void GameOverMenu::Move(int32_t step)
	{
		selected_ = (selected_ + step + kItemCount) % kItemCount;
		RyoEngine::Audio::PlaySE(SoundConfig::kCursorMovement, SoundConfig::kSeVolume);
	}

	//メニューを描く
	void GameOverMenu::Draw() {
		ui_.Draw();
	}
}
