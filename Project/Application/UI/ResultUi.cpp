#include "ResultUi.h"
#include <cmath>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App {
	//画像を読み込んで、調整する値をParamEditorに出す
	void ResultUi::Initialize(bool isClear) {
		isClear_ = isClear;
		selected_ = 0;
		elapsed_ = 0.0f;
		const std::string folder = "Resources/ApplicationResources/UI/Result/";
		const Vector2 center = { 960.0f, 540.0f };

		if (isClear_) {
			heading_.Load(folder + "gameclear.png", center);
		} else {
			heading_.Load(folder + "gameover.png", center);
		}
		buttons_.Load(folder + "resulthudnone.png", center);
		pushedButtons_[0].Load(folder + "resulttitle_ispush.png", center);
		pushedButtons_[1].Load(folder + "resulretry_ispush.png", center);
		// カーソルはポーズの画像を使う。画面の真ん中に置くとリトライの横に出る画像なので、位置でずらす
		cursor_.Load("Resources/ApplicationResources/UI/Pause/pausecursol.png", cursorFirstPosition_);

		ParamEditor::BeginGroup(isClear_ ? "ゲームクリアUI" : "ゲームオーバーUI");
		heading_.RegisterParams("見出し");
		// ゲームクリアはタイトルのボタンだけなので、土台とリトライは出さない
		if (!isClear_) {
			buttons_.RegisterParams("押していないボタン");
		}
		pushedButtons_[0].RegisterParams("選んでいるボタン タイトル");
		if (!isClear_) {
			pushedButtons_[1].RegisterParams("選んでいるボタン リトライ");
		}
		cursor_.RegisterParams("カーソル 位置は下で決める");
		ParamEditor::BeginGroup("カーソルの動き");
		ParamEditor::RegisterValue("いちばん上のボタンのときの位置", &cursorFirstPosition_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("ボタン1つ分のずれ", &cursorSpacing_, 0.5f, -1000.0f, 1000.0f);
		ParamEditor::RegisterValue("左右に揺れる幅", &cursorSwingWidth_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("1秒に揺れる回数", &cursorSwingSpeed_, 0.01f, 0.0f, 10.0f);
		ParamEditor::EndGroup();
		ParamEditor::EndGroup();

		// 出たフレームから絵が合うようにしておく
		Update(0, 0.0f);
	}

	//選んでいるボタンに合わせる
	void ResultUi::Update(int32_t selected, float deltaTime) {
		selected_ = selected;
		elapsed_ += deltaTime;

		// カーソルは選んでいるボタンの行へ。左右にゆらゆら揺らす
		const float swing = std::sin(elapsed_ * cursorSwingSpeed_ * 2.0f * std::numbers::pi_v<float>) * cursorSwingWidth_;
		cursor_.Position() = cursorFirstPosition_ + cursorSpacing_ * static_cast<float>(selected_) + Vector2{ swing, 0.0f };

		heading_.Update();
		buttons_.Update();
		for (UiSprite& button : pushedButtons_) {
			button.Update();
		}
		cursor_.Update();
	}

	//後ろから順に描く
	void ResultUi::Draw() {
		heading_.Draw();
		// ゲームクリアはタイトルのボタンだけ
		if (isClear_) {
			pushedButtons_[0].Draw();
			cursor_.Draw();
			return;
		}
		buttons_.Draw();
		// 選んでいるボタンだけ押した画像を重ねる
		if (selected_ >= 0 && selected_ < kButtonCount) {
			pushedButtons_[static_cast<size_t>(selected_)].Draw();
		}
		cursor_.Draw();
	}
}
