#include "GameUi.h"
#include "../Object/Player/PlayerHealth.h"
#include "../Object/Boss/Boss.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App {
	//画像を読み込んで、調整する値をParamEditorに出す
	void GameUi::Initialize() {
		const std::string folder = "Resources/ApplicationResources/UI/InGame/";

		// 最初の並び。左上にプレイヤー、下の真ん中にボス
		playerIcon_.Load(folder + "playericon.png", { 110.0f, 100.0f });
		playerHpBase_.Load(folder + "player_hpbase.png", { 440.0f, 100.0f });
		heartEmpty_.Load(folder + "player_hpnull.png", { 440.0f, 100.0f });
		for (UiSprite& heart : hearts_) {
			heart.Load(folder + "player_hpicon.png", { 291.5f, 94.0f });
		}
		bossIcon_.Load(folder + "bossicon.png", { 470.0f, 980.0f });
		// 怒りアイコンは画面と同じ大きさの画像なので、アイコンの所だけ切り出して顔に重なる所に置く
		const std::array<const char*, 4> angerFiles = { "bossicon_tyoiangly.png", "bossicon_maaangly.png", "bossicon_kekkouangly.png", "bossicon_tyouangly.png" };
		for (size_t i = 0; i < angerIcons_.size(); ++i) {
			angerIcons_[i].Load(folder + angerFiles[i], { 475.5f, 970.5f });
			angerIcons_[i].SetCrop({ 1060.0f, 27.0f }, { 1178.0f, 142.0f });
			angerIcons_[i].SetScale({ 1.2f, 1.2f });
		}
		bossHpGauge_.Load(folder + "boss_hpgage.png", { 563.0f, 995.0f }, Anchor::Left);
		bossHpFrame_.Load(folder + "boss_hpFrame.png", { 1010.0f, 990.0f });

		// 制限時間の時計は上の真ん中
		timerBase_.Load(folder + "timerbase.png", { 960.0f, 110.0f });

		// 操作方法は画面と同じ大きさの画像なので、コントローラーは真ん中に重ねる
		// ラベルは押したときに小さくするので、ラベルの所だけ切り出して、その真ん中に置く
		controller_.Load(folder + "controller.png", { 960.0f, 540.0f });
		labels_[kMoveLabel].sprite.Load(folder + "controller_idou.png", { 109.0f, 772.0f });
		labels_[kMoveLabel].cropLeftTop = { 26.0f, 736.0f };
		labels_[kMoveLabel].cropRightBottom = { 192.0f, 808.0f };
		labels_[kLookLabel].sprite.Load(folder + "controller_mukikaeru.png", { 396.0f, 1008.0f });
		labels_[kLookLabel].cropLeftTop = { 270.0f, 972.0f };
		labels_[kLookLabel].cropRightBottom = { 522.0f, 1044.0f };
		labels_[kBreakLabel].sprite.Load(folder + "controller_otosu.png", { 353.0f, 899.5f });
		labels_[kBreakLabel].cropLeftTop = { 270.0f, 864.0f };
		labels_[kBreakLabel].cropRightBottom = { 436.0f, 935.0f };

		ParamEditor::BeginGroup("インゲームUI");
		ParamEditor::BeginGroup("フェード");
		ParamEditor::RegisterValue("出てくるまでの秒数", &fadeInTime_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("消えるまでの秒数", &fadeOutTime_, 0.01f, 0.0f, 5.0f);
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("プレイヤー");
		playerIcon_.RegisterParams("顔");
		playerHpBase_.RegisterParams("ハートの後ろの板");
		heartEmpty_.RegisterParams("空のハート");
		hearts_[0].RegisterParams("ハート 位置は1個目");
		ParamEditor::RegisterValue("ハートの間", &heartSpacing_, 0.5f, -500.0f, 500.0f);
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("ボス");
		bossIcon_.RegisterParams("顔");
		angerIcons_[0].RegisterParams("怒りアイコン 全段階共通");
		bossHpGauge_.RegisterParams("HPゲージ");
		ParamEditor::RegisterValue("ゲージの色が始まる左端のピクセル", &gaugeStartX_, 1.0f, 0.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージの色が終わる右端のピクセル", &gaugeEndX_, 1.0f, 0.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージが追いつく速さ", &gaugeFollowSpeed_, 0.01f, 0.0f, 20.0f);
		bossHpFrame_.RegisterParams("HPの枠");
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("制限時間");
		timerBase_.RegisterParams("時計");
		ParamEditor::RegisterValue("残り時間の文字の時計からのずれ", &timeTextOffset_, 0.5f, -500.0f, 500.0f);
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("操作方法");
		controller_.RegisterParams("コントローラー");
		const std::array<const char*, 3> labelNames = { "いどう", "むきかえる", "おとす" };
		for (size_t i = 0; i < labels_.size(); ++i) {
			ControlLabel& label = labels_[i];
			label.sprite.RegisterParams(labelNames[i]);
			ParamEditor::BeginGroup(std::string(labelNames[i]) + "の切り出し");
			ParamEditor::RegisterValue("左上のピクセル", &label.cropLeftTop, 1.0f, 0.0f, 1920.0f);
			ParamEditor::RegisterValue("右下のピクセル", &label.cropRightBottom, 1.0f, 0.0f, 1920.0f);
			ParamEditor::EndGroup();
		}
		ParamEditor::RegisterValue("押したときの大きさの倍率", &pressScale_, 0.01f, 0.1f, 2.0f);
		ParamEditor::RegisterValue("押したときの明るさの倍率", &pressBrightness_, 0.01f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("離してから戻る速さ", &pressReturnSpeed_, 0.1f, 0.1f, 60.0f);
		ParamEditor::EndGroup();
		ParamEditor::EndGroup();
	}

	//フェードを途中にせず、すぐに合わせる
	void GameUi::FinishFade() {
		statusAlpha_ = isStatusShown_ ? 1.0f : 0.0f;
		controlsAlpha_ = isControlsShown_ ? 1.0f : 0.0f;
	}

	//今のHPに合わせる
	void GameUi::Update(const PlayerHealth& health, const Boss& boss, float deltaTime) {
		// フェード
		statusAlpha_ = Fade(statusAlpha_, isStatusShown_, deltaTime);
		controlsAlpha_ = Fade(controlsAlpha_, isControlsShown_, deltaTime);

		// ハートは残っている数だけ。2個目からは1個目の見た目をまねて、間をあけて並べる
		heartCount_ = std::clamp(health.GetHearts(), 0, PlayerConfig::kMaxHearts);
		for (size_t i = 1; i < hearts_.size(); ++i) {
			hearts_[i].CopyLook(hearts_[0]);
			hearts_[i].Position() = hearts_[0].GetPosition() + heartSpacing_ * static_cast<float>(i);
		}
		UpdateGauge(boss, deltaTime);

		// HP類
		playerIcon_.SetAlpha(statusAlpha_);
		playerHpBase_.SetAlpha(statusAlpha_);
		heartEmpty_.SetAlpha(statusAlpha_);
		for (UiSprite& heart : hearts_) {
			heart.SetAlpha(statusAlpha_);
		}
		bossIcon_.SetAlpha(statusAlpha_);
		// 怒りアイコンは1枚目の位置と見た目をほかの段階もまねる
		for (size_t i = 0; i < angerIcons_.size(); ++i) {
			if (i > 0) {
				angerIcons_[i].CopyLook(angerIcons_[0]);
				angerIcons_[i].Position() = angerIcons_[0].GetPosition();
			}
			angerIcons_[i].SetAlpha(statusAlpha_);
		}
		bossHpGauge_.SetAlpha(statusAlpha_);
		bossHpFrame_.SetAlpha(statusAlpha_);
		timerBase_.SetAlpha(statusAlpha_);
		playerIcon_.Update();
		playerHpBase_.Update();
		heartEmpty_.Update();
		for (UiSprite& heart : hearts_) {
			heart.Update();
		}
		bossIcon_.Update();
		for (UiSprite& icon : angerIcons_) {
			icon.Update();
		}
		bossHpGauge_.Update();
		bossHpFrame_.Update();
		timerBase_.Update();

		// 操作方法。入力があったラベルを押したように見せる
		controller_.SetAlpha(controlsAlpha_);
		controller_.Update();
		UpdateLabel(labels_[kMoveLabel], command_.hasMovement, deltaTime);
		UpdateLabel(labels_[kLookLabel], command_.hasLook, deltaTime);
		// 知らせている間は1秒ごとに押したように見せる
		hintTimer_ += deltaTime;
		const bool isHintPulse = isBreakHint_ && std::fmod(hintTimer_, 1.0f) < 0.15f;
		UpdateLabel(labels_[kBreakLabel], command_.isBreak || isHintPulse, deltaTime);
	}

	//alphaを出すなら1へ、消すなら0へ近づける
	float GameUi::Fade(float alpha, bool isShown, float deltaTime) const {
		if (isShown) {
			if (fadeInTime_ <= 0.0f) {
				return 1.0f;
			}
			return std::min(1.0f, alpha + deltaTime / fadeInTime_);
		}
		if (fadeOutTime_ <= 0.0f) {
			return 0.0f;
		}
		return std::max(0.0f, alpha - deltaTime / fadeOutTime_);
	}

	//ラベルの押している度合いを進めて見た目に写す
	void GameUi::UpdateLabel(ControlLabel& label, bool isPressed, float deltaTime) {
		// 押している間は押しきったまま。離したら少しずつ戻る
		if (isPressed) {
			label.press = 1.0f;
		} else {
			label.press = std::max(0.0f, label.press - pressReturnSpeed_ * deltaTime);
		}
		// 押しているほど小さく、少し暗くする
		const float scale = 1.0f + (pressScale_ - 1.0f) * label.press;
		const float brightness = 1.0f + (pressBrightness_ - 1.0f) * label.press;
		label.sprite.SetCrop(label.cropLeftTop, label.cropRightBottom);
		label.sprite.SetScaleRate(scale);
		label.sprite.SetBrightness(brightness);
		label.sprite.SetAlpha(controlsAlpha_);
		label.sprite.Update();
	}

	//HPのゲージを本当のHPに少しずつ合わせる
	void GameUi::UpdateGauge(const Boss& boss, float deltaTime) {
		float targetRate = 0.0f;
		if (boss.GetMaxHp() > 0) {
			targetRate = static_cast<float>(boss.GetHp()) / static_cast<float>(boss.GetMaxHp());
		}
		targetRate = std::clamp(targetRate, 0.0f, 1.0f);
		const float step = gaugeFollowSpeed_ * deltaTime;
		if (gaugeFollowSpeed_ <= 0.0f) {
			// 速さが0ならすぐに合わせる
			gaugeRate_ = targetRate;
		} else if (gaugeRate_ > targetRate) {
			gaugeRate_ = std::max(targetRate, gaugeRate_ - step);
		} else {
			gaugeRate_ = std::min(targetRate, gaugeRate_ + step);
		}
		bossHpGauge_.SetFill(gaugeRate_, gaugeStartX_, gaugeEndX_);
	}

	//後ろから順に描く
	void GameUi::Draw() {
		// 操作方法
		controller_.Draw();
		for (ControlLabel& label : labels_) {
			label.sprite.Draw();
		}

		// プレイヤー
		playerHpBase_.Draw();
		heartEmpty_.Draw();
		for (int32_t i = 0; i < heartCount_; ++i) {
			hearts_[static_cast<size_t>(i)].Draw();
		}
		playerIcon_.Draw();

		// ボス
		bossHpGauge_.Draw();
		bossHpFrame_.Draw();
		bossIcon_.Draw();

		// 制限時間がある間は、時計と残り秒数。文字はフェードできないので、半分より薄いときは出さない
		if (isTimerShown_) {
			timerBase_.Draw();
			if (statusAlpha_ >= 0.5f) {
				PrintText("{:.1f}", timerBase_.GetPosition() + timeTextOffset_, timeLeft_);
			}
		}
		// 段階1からは、その段階の怒りアイコンを顔に重ねる
		if (angerStage_ >= 1 && angerStage_ <= static_cast<int32_t>(angerIcons_.size())) {
			angerIcons_[static_cast<size_t>(angerStage_ - 1)].Draw();
		}
	}
}
