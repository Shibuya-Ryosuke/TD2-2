#include "ResultUi.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App {
	namespace {
		//ボタンの土台と押した画像で、ボタン2つが入る所
		constexpr Vector2 kButtonLeftTop = { 117.0f, 614.0f };
		constexpr Vector2 kButtonRightBottom = { 485.0f, 874.0f };
		//上のタイトルと下のリトライの間の高さで、ゲームオーバーで上下を入れかえるときにここで切り分ける
		constexpr float kButtonSplitY = 744.0f;
	}

	//画像を読み込んで、調整する値をParamEditorに出す
	void ResultUi::Initialize(bool isClear) {
		isClear_ = isClear;
		selected_ = 0;
		elapsed_ = 0.0f;
		tiltTimer_ = 0.0f;
		motion_.Reset(2);
		const std::string folder = "Resources/ApplicationResources/UI/Result/";

		// 見出しは文字の所だけ切り出す。ゲームオーバーは傾く支点の右下の角に置く
		if (isClear_) {
			heading_.Load(folder + "gameclear.png", { 688.0f, 215.0f });
			heading_.SetCrop({ 80.0f, 98.0f }, { 1296.0f, 332.0f });
		} else {
			heading_.Load(folder + "gameover.png", { 1513.0f, 264.0f }, Anchor::RightBottom);
			heading_.SetCrop({ 407.0f, 130.0f }, { 1513.0f, 264.0f });
		}
		// ボタンの土台と押した画像は、同じ所を切り出して真ん中をそろえる。ぷるぷるしてもずれない
		const Vector2 buttonCenter = (kButtonLeftTop + kButtonRightBottom) * 0.5f;
		buttons_.Load(folder + "resulthudnone.png", buttonCenter);
		buttons_.SetCrop(kButtonLeftTop, kButtonRightBottom);
		pushedButtons_[0].Load(folder + "resulttitle_ispush.png", buttonCenter);
		pushedButtons_[0].SetCrop(kButtonLeftTop, kButtonRightBottom);
		pushedButtons_[1].Load(folder + "resulretry_ispush.png", buttonCenter);
		pushedButtons_[1].SetCrop(kButtonLeftTop, kButtonRightBottom);
		//ゲームオーバーは、押していないボタンの絵を上のタイトルと下のリトライに切り分け、リトライを1つ上、タイトルを1つ下に置く
		const Vector2 titleRightBottom = { kButtonRightBottom.x, kButtonSplitY };
		const Vector2 retryLeftTop = { kButtonLeftTop.x, kButtonSplitY };
		const Vector2 retryCenter = (retryLeftTop + kButtonRightBottom) * 0.5f;
		const Vector2 titleCenter = (kButtonLeftTop + titleRightBottom) * 0.5f;
		swappedButtons_[0].Load(folder + "resulthudnone.png", retryCenter - cursorSpacing_);
		swappedButtons_[0].SetCrop(retryLeftTop, kButtonRightBottom);
		swappedButtons_[1].Load(folder + "resulthudnone.png", titleCenter + cursorSpacing_);
		swappedButtons_[1].SetCrop(kButtonLeftTop, titleRightBottom);
		// カーソルはポーズの画像の三角の所だけ切り出す
		cursor_.Load("Resources/ApplicationResources/UI/Pause/pausecursol.png", cursorFirstPosition_);
		cursor_.SetCrop({ 604.0f, 579.0f }, { 683.0f, 652.0f });

		// 置き方が変わったので、前に保存した位置を使わないように名前を変えている
		ParamEditor::BeginGroup(isClear_ ? "ゲームクリアUI" : "ゲームオーバーUI");
		heading_.RegisterParams(isClear_ ? "見出し 位置は真ん中" : "見出し 位置は傾く支点");
		buttons_.RegisterParams("押していないボタン 位置は真ん中");
		pushedButtons_[0].RegisterParams("選んでいるボタン タイトル 位置は真ん中");
		pushedButtons_[1].RegisterParams("選んでいるボタン リトライ 位置は真ん中");
		cursor_.RegisterParams("カーソル 位置は下で決める");
		ParamEditor::BeginGroup("カーソルの動き");
		ParamEditor::RegisterValue("いちばん上のボタンのときのカーソルの真ん中", &cursorFirstPosition_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("ボタン1つ分のずれ", &cursorSpacing_, 0.5f, -1000.0f, 1000.0f);
		ParamEditor::RegisterValue("左右に揺れる幅", &cursorSwingWidth_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("1秒に揺れる回数", &cursorSwingSpeed_, 0.01f, 0.0f, 10.0f);
		ParamEditor::EndGroup();
		if (!isClear_) {
			ParamEditor::BeginGroup("腐った柱の傾き");
			ParamEditor::RegisterValue("着地してから傾き始めるまでの秒数", &tiltDelay_, 0.01f, 0.0f, 10.0f);
			ParamEditor::RegisterValue("段数", &tiltSteps_, 0.1f, 0, 20);
			ParamEditor::RegisterValue("1段で傾く角度", &tiltStepAngle_, 0.1f, 0.0f, 90.0f);
			ParamEditor::RegisterValue("1段で傾く秒数", &tiltStepTime_, 0.01f, 0.01f, 2.0f);
			ParamEditor::RegisterValue("段と段の間に止まる秒数", &tiltPause_, 0.01f, 0.0f, 5.0f);
			ParamEditor::RegisterValue("がたつきの幅の角度", &creakAngle_, 0.01f, 0.0f, 10.0f);
			ParamEditor::RegisterValue("がたつく秒数", &creakTime_, 0.01f, 0.0f, 2.0f);
			ParamEditor::RegisterValue("がたつく速さ", &creakSpeed_, 0.5f, 0.0f, 200.0f);
			ParamEditor::RegisterFlag("右に傾く", &isTiltRight_);
			ParamEditor::EndGroup();
		}
		motion_.RegisterParams();
		ParamEditor::EndGroup();

		// 出たフレームから絵が合うようにしておく。まだ出てこない
		UpdateSprites(0.0f);
	}

	//選んでいるボタンに合わせる。初めて呼んだときに上から出てくる
	void ResultUi::Update(int32_t selected, float deltaTime) {
		selected_ = selected;
		motion_.Appear();
		UpdateSprites(deltaTime);
	}

	//動きと選んでいるボタンに合わせて絵を置く
	void ResultUi::UpdateSprites(float deltaTime) {
		motion_.Update(deltaTime);
		elapsed_ += deltaTime;

		// 出てくる、飛んでいく動きのずらしと縦横の伸び縮み。見出しとボタンで少しずらす
		Vector2 headingOffset{};
		Vector2 headingStretch{};
		motion_.Make(kHeadingItem, headingOffset, headingStretch);
		heading_.SetOffset(headingOffset);
		heading_.SetStretch(headingStretch);
		Vector2 buttonOffset{};
		Vector2 buttonStretch{};
		motion_.Make(kButtonItem, buttonOffset, buttonStretch);
		buttons_.SetOffset(buttonOffset);
		buttons_.SetStretch(buttonStretch);
		for (UiSprite& button : pushedButtons_) {
			button.SetOffset(buttonOffset);
			button.SetStretch(buttonStretch);
		}
		//ゲームオーバーは上をリトライにするので、押した絵もタイトルは1つ下へ、リトライは1つ上へずらす
		for (UiSprite& button : swappedButtons_) {
			button.SetOffset(buttonOffset);
			button.SetStretch(buttonStretch);
		}
		if (IsRetryFirst()) {
			pushedButtons_[0].SetOffset(buttonOffset + cursorSpacing_);
			pushedButtons_[1].SetOffset(buttonOffset - cursorSpacing_);
		}
		cursor_.SetOffset(buttonOffset);
		cursor_.SetStretch(buttonStretch);

		// ゲームオーバーの見出しは、着地してから腐った柱のように傾く
		if (!isClear_ && motion_.HasLanded(kHeadingItem)) {
			tiltTimer_ += deltaTime;
		}
		heading_.SetRotateOffset(isClear_ ? 0.0f : MakeTilt(tiltTimer_));

		// カーソルは選んでいるボタンの行へ。左右にゆらゆら揺らす
		const float swing = std::sin(elapsed_ * cursorSwingSpeed_ * 2.0f * std::numbers::pi_v<float>) * cursorSwingWidth_;
		cursor_.Position() = cursorFirstPosition_ + cursorSpacing_ * static_cast<float>(selected_) + Vector2{ swing, 0.0f };

		heading_.Update();
		buttons_.Update();
		for (UiSprite& button : pushedButtons_) {
			button.Update();
		}
		for (UiSprite& button : swappedButtons_) {
			button.Update();
		}
		cursor_.Update();
	}

	//着地してからの秒数で、腐った柱の傾きのラジアンを作る
	//1段ごとに、すばやく傾いて止まり、ギシッとがたついて、少し止まってから次の段へ
	float ResultUi::MakeTilt(float time) const {
		const float t = time - tiltDelay_;
		if (t < 0.0f || tiltSteps_ <= 0) {
			return 0.0f;
		}
		// 1段にかかる秒数と、今何段目か
		const float cycle = std::max(0.01f, tiltStepTime_ + tiltPause_);
		const int32_t step = static_cast<int32_t>(t / cycle);
		float angle = 0.0f;
		float within = t - cycle * static_cast<float>(step);
		if (step >= tiltSteps_) {
			// 全部傾いたらそのまま。最後のがたつきだけ続ける
			angle = tiltStepAngle_ * static_cast<float>(tiltSteps_);
			within = t - cycle * static_cast<float>(tiltSteps_ - 1);
		} else {
			// 今の段は、最初が速くて最後にゆっくり止まるように傾く
			const float x = std::clamp(within / tiltStepTime_, 0.0f, 1.0f);
			const float ease = 1.0f - (1.0f - x) * (1.0f - x);
			angle = tiltStepAngle_ * (static_cast<float>(step) + ease);
		}
		// 傾き終わってからのがたつき。だんだん小さくなる
		const float afterStep = within - tiltStepTime_;
		if (afterStep >= 0.0f && afterStep < creakTime_ && creakTime_ > 0.0f) {
			const float fade = 1.0f - afterStep / creakTime_;
			angle += creakAngle_ * std::sin(afterStep * creakSpeed_) * fade;
		}
		// 度をラジアンにして、左に傾くときは反対向きに回す
		const float radian = angle * std::numbers::pi_v<float> / 180.0f;
		return isTiltRight_ ? radian : -radian;
	}

	//後ろから順に描く
	void ResultUi::Draw() {
		// 出てくる前と飛んでいったあとは描かない
		if (!motion_.IsVisible()) {
			return;
		}
		heading_.Draw();
		//同じ絵を1フレームに2回描くと最後の置き方で2つとも描かれるので、ゲームオーバーは切り分けた別の絵を描く
		if (IsRetryFirst()) {
			for (UiSprite& button : swappedButtons_) {
				button.Draw();
			}
		} else {
			buttons_.Draw();
		}
		//選んでいるボタンだけ押した画像を重ねる。ゲームオーバーは上がリトライ
		if (selected_ >= 0 && selected_ < kButtonCount) {
			int32_t pushed = selected_;
			if (IsRetryFirst()) {
				pushed = kButtonCount - 1 - selected_;
			}
			pushedButtons_[static_cast<size_t>(pushed)].Draw();
		}
		cursor_.Draw();
	}
}
