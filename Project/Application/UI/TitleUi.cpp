#include "TitleUi.h"
#include "../Config/SoundConfig.h"
#include "../../Engine/Audio/Audio.h"
#include "../Input/GameInput.h"
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App {
	//画像を読み込んで、調整する値をParamEditorに出す
	void TitleUi::Initialize() {
		const std::string folder = "Resources/ApplicationResources/UI/Title/";

		// 最初の並び。プレイヤーが右寄りで待つので左に縦に並べる
		buttons_[0].Load(folder + "startgame.png", { 360.0f, 560.0f });
		buttons_[1].Load(folder + "quitgame.png", { 360.0f, 870.0f });
		selected_ = 0;
		elapsed_ = 0.0f;
		isStickHeld_ = true;
		motion_.Reset(kButtonCount);

		ParamEditor::BeginGroup("タイトルUI");
		buttons_[0].RegisterParams("はじめる");
		buttons_[1].RegisterParams("やめる");
		ParamEditor::RegisterValue("選んでいるときの大きさの揺れ幅", &swingScale_, 0.001f, 0.0f, 1.0f);
		ParamEditor::RegisterValue("選んでいるときの1秒に揺れる回数", &swingSpeed_, 0.01f, 0.0f, 10.0f);
		ParamEditor::RegisterValue("選んでいない方の明るさ", &unselectedBrightness_, 0.01f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("右スティックで動く倒し具合", &stickThreshold_, 0.01f, 0.0f, 1.0f);
		ParamEditor::RegisterValue("右スティックを戻したとみなす倒し具合", &stickRelease_, 0.01f, 0.0f, 1.0f);
		motion_.RegisterParams();
		ParamEditor::EndGroup();
	}

	//canChooseがtrueのときだけ入力で選べる
	TitleUi::Choice TitleUi::Update(bool canChoose, float deltaTime) {
		Choice choice = Choice::None;
		// 選べるようになったら上から出てきて、出きってから入力を受けつける。決めたら左へ飛んでいく
		if (canChoose) {
			motion_.Appear();
		}
		if (canChoose && motion_.IsReady()) {
			choice = UpdateInput();
		}
		if (choice != Choice::None) {
			motion_.Leave();
		}
		motion_.Update(deltaTime);
		elapsed_ += deltaTime;

		// 選んでいる方はsinで大きさを揺らし、選んでいない方は少し暗くする
		const float swing = std::sin(elapsed_ * swingSpeed_ * 2.0f * std::numbers::pi_v<float>) * swingScale_;
		for (int32_t i = 0; i < kButtonCount; ++i) {
			UiSprite& button = buttons_[static_cast<size_t>(i)];
			if (i == selected_) {
				button.SetScaleRate(1.0f + swing);
				button.SetBrightness(1.0f);
			} else {
				button.SetScaleRate(1.0f);
				button.SetBrightness(unselectedBrightness_);
			}
			// 出てくる、飛んでいく動きのずらしと縦横の伸び縮み
			Vector2 offset{};
			Vector2 stretch{};
			motion_.Make(i, offset, stretch);
			button.SetOffset(offset);
			button.SetStretch(stretch);
			button.Update();
		}
		return choice;
	}

	//入力で選んでいるボタンを動かして、決定したものを返す
	TitleUi::Choice TitleUi::UpdateInput() {
		// WSと矢印と十字の上下
		if (GameInput::IsMenuUpTriggered()) {
			Move(-1);
		}
		if (GameInput::IsMenuDownTriggered()) {
			Move(1);
		}
		// ADと矢印と十字の左右。左は上、右は下と同じ
		if (GameInput::IsMenuLeftTriggered()) {
			Move(-1);
		}
		if (GameInput::IsMenuRightTriggered()) {
			Move(1);
		}

		// 右スティックは倒した瞬間だけ1つ動く
		const float stickY = GameInput::GetMenuStickY();
		if (isStickHeld_) {
			if (std::abs(stickY) < stickRelease_) {
				isStickHeld_ = false;
			}
		} else if (stickY > stickThreshold_) {
			Move(-1);
			isStickHeld_ = true;
		} else if (stickY < -stickThreshold_) {
			Move(1);
			isStickHeld_ = true;
		}

		// EnterかAで決定
		if (!GameInput::IsEnterTriggered()) {
			return Choice::None;
		}
		if (selected_ == 0) {
			return Choice::Start;
		}
		return Choice::Quit;
	}

	//選んでいるボタンをstepだけ上下にずらす
	void TitleUi::Move(int32_t step) {
		selected_ = (selected_ + step + kButtonCount) % kButtonCount;
		// 選び直したら揺れを最初から
		elapsed_ = 0.0f;
		Audio::PlaySE(SoundConfig::kCursorMovement, SoundConfig::kSeVolume);
	}

	void TitleUi::Draw() {
		// 出てくる前と飛んでいったあとは描かない
		if (!motion_.IsVisible()) {
			return;
		}
		for (UiSprite& button : buttons_) {
			button.Draw();
		}
	}
}
