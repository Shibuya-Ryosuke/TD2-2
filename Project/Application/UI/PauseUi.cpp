#include "PauseUi.h"
#include "../Config/PauseIconConfig.h"
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App {
	namespace {
		constexpr float kButtonSlideScale = 2.0f; //最初にボタン全体が右の画面外に隠れる長さにする
	}

	//画像を読み込んで、調整する値をParamEditorに出す
	void PauseUi::Initialize() {
		const std::string folder = "Resources/ApplicationResources/UI/Pause/";
		const Vector2 center = { 960.0f, 540.0f };

		background_.LoadWhite(center, { 1920.0f, 1080.0f }, { 0.0f, 0.0f, 0.0f, 0.45f });
		//アイコンを分けて動かすので、文字だけの画像を前と同じ所に置く
		title_.Load(folder + PauseIconConfig::kTitleTexture, PauseIconConfig::kTitleCenter);
		icon_.Initialize();
		buttons_.Load(folder + "pausebuttonnone.png", center);
		// 上から さいかい、リトライ、タイトル
		const std::array<std::string, kButtonCount> pushedFiles = { "pauserestartispush.png", "pauseretryispush.png", "pausetitleispush.png" };
		for (size_t i = 0; i < pushedButtons_.size(); ++i) {
			pushedButtons_[i].Load(folder + pushedFiles[i], center);
		}
		cursor_.Load(folder + "pausecursol.png", cursorFirstPosition_);

		ParamEditor::BeginGroup("ポーズUI");
		background_.RegisterParams("後ろを暗くする板");
		title_.RegisterParams("ポーズの文字 アイコンなし");
		buttons_.RegisterParams("押していないボタン");
		pushedButtons_[0].RegisterParams("選んでいるボタン さいかい");
		pushedButtons_[1].RegisterParams("選んでいるボタン リトライ");
		pushedButtons_[2].RegisterParams("選んでいるボタン タイトル");
		cursor_.RegisterParams("カーソル 位置は下で決める");
		ParamEditor::BeginGroup("カーソルの動き");
		ParamEditor::RegisterValue("いちばん上のボタンのときの位置", &cursorFirstPosition_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("ボタン1つ分のずれ", &cursorSpacing_, 0.5f, -1000.0f, 1000.0f);
		ParamEditor::RegisterValue("左右に揺れる幅", &cursorSwingWidth_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("1秒に揺れる回数", &cursorSwingSpeed_, 0.01f, 0.0f, 10.0f);
		ParamEditor::EndGroup();
		ParamEditor::EndGroup();
	}

	//開いた瞬間に呼ぶ
	void PauseUi::Reset() {
		elapsed_ = 0.0f;
		buttonMotion_.Reset(1);
		buttonMotion_.Appear();
	}

	//選んでいるボタンに合わせる
	void PauseUi::Update(int32_t selected, float deltaTime) {
		selected_ = selected;
		elapsed_ += deltaTime;
		icon_.Update(deltaTime);
		buttonMotion_.Update(deltaTime);

		//上から着地する動きの縦横を入れ替え、ボタンを右から滑り込ませる
		Vector2 motionOffset{};
		Vector2 motionStretch{};
		buttonMotion_.Make(0, motionOffset, motionStretch);
		const Vector2 buttonOffset = { -motionOffset.y * kButtonSlideScale, 0.0f };
		const Vector2 buttonStretch = { motionStretch.y, motionStretch.x };
		buttons_.SetOffset(buttonOffset);
		buttons_.SetStretch(buttonStretch);

		// カーソルは選んでいるボタンの行へ。左右にゆらゆら揺らす
		const float swing = std::sin(elapsed_ * cursorSwingSpeed_ * 2.0f * std::numbers::pi_v<float>) * cursorSwingWidth_;
		cursor_.Position() = cursorFirstPosition_ + cursorSpacing_ * static_cast<float>(selected_) + Vector2{ swing, 0.0f };
		//カーソルも選んでいるボタンの横に付けたまま動かす
		const Vector2 cursorFromButtons = cursor_.GetPosition() - buttons_.GetPosition();
		cursor_.SetOffset(buttonOffset + Vector2{ cursorFromButtons.x * (buttonStretch.x - 1.0f),
			cursorFromButtons.y * (buttonStretch.y - 1.0f) });
		cursor_.SetStretch(buttonStretch);

		background_.Update();
		title_.Update();
		buttons_.Update();
		for (UiSprite& button : pushedButtons_) {
			button.SetOffset(buttonOffset);
			button.SetStretch(buttonStretch);
			button.Update();
		}
		cursor_.Update();
	}

	//後ろから順に描く
	void PauseUi::Draw() {
		background_.Draw();
		title_.Draw();
		icon_.Draw();
		buttons_.Draw();
		// 選んでいるボタンだけ押した画像を重ねる
		if (selected_ >= 0 && selected_ < kButtonCount) {
			pushedButtons_[static_cast<size_t>(selected_)].Draw();
		}
		cursor_.Draw();
	}
}
