#include "GameUi.h"
#include "../Object/Player/PlayerHealth.h"
#include "../Object/Boss/Boss.h"
#include "../Object/Boss/Phase/BossPhaseTable.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App {
	namespace {
		constexpr char kInGameUiFolder[] = "Resources/ApplicationResources/UI/InGame/";
		constexpr std::array<const char*, 4> kBossGaugeFiles = {
			"boss_hpgage.png", "bosshp_second.png", "bosshp_third.png", "bosshp_forth.png"
		};
		constexpr float kBossGaugeTop = 70.0f;
		constexpr float kBossGaugeBottom = 148.0f;
		//通常の顔と絵の幅・高さ・余白がそろう範囲。怒りマークの分も含む
		constexpr Vector2 kAngerCropTopLeft = { 1040.0f, 23.0f };
		constexpr Vector2 kAngerCropBottomRight = { 1188.0f, 161.0f };
		constexpr Vector2 kBossIconSize = { 179.0f, 167.0f };
		constexpr Vector2 kDefenseFillTopLeft = { 1670.0f, 785.0f };
		constexpr Vector2 kDefenseFillBottomRight = { 1853.0f, 1033.0f };
		constexpr Vector2 kDefensePivot = { 1878.0f, 1058.0f };
		constexpr Vector4 kDefenseNumberColor = { 0.18f, 0.49f, 0.63f, 1.0f };
	}

	//画像を読み込んで、調整する値をParamEditorに出す
	void GameUi::Initialize() {
		const std::string folder = kInGameUiFolder;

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
			angerIcons_[i].Load(folder + angerFiles[i], bossIcon_.GetPosition());
			angerIcons_[i].SetCrop(kAngerCropTopLeft, kAngerCropBottomRight);
		}
		bossHpGauge_.Load(folder + kBossGaugeFiles[0], { 563.0f, 1000.5f }, Anchor::Left);
		bossHpGauge_.SetScale({ 901.0f / 729.0f, 97.0f / 78.0f });
		bossHpFrame_.Load(folder + "boss_hpFrame.png", { 1010.0f, 990.0f });
		// ボスの名前は画面と同じ大きさの画像なので、文字の所だけ切り出してHPの枠の上に置く
		bossName_.Load(folder + "bossname.png", { 841.0f, 903.0f });
		remainBadge_.Initialize();
		InitializeDefenseGauge();
		bossName_.SetCrop({ 1006.0f, 18.0f }, { 1581.0f, 66.0f });
		bossName_.SetScale({ 1.0f, 1.0f });

		// 制限時間の時計は上の真ん中
		timerBase_.Load(folder + "timerbase.png", { 960.0f, 110.0f });
		// 残り秒数の数字は、時計の文字盤の真ん中あたりに十、一の位で並べる
		const std::array<float, 2> digitX = { 942.0f, 978.0f };
		for (size_t i = 0; i < timeDigits_.size(); ++i) {
			timeDigits_[i].Load("Resources/ApplicationResources/UI/Number/0.png", { digitX[i], 126.0f });
			timeDigits_[i].SetScale({ 0.35f, 0.35f });
		}
		shownDigits_ = { -1, -1 };
		// 9秒からは時計の真ん中に1桁で出す
		countDigit_.Load("Resources/ApplicationResources/UI/Number/0.png", { 960.0f, 126.0f });
		countDigit_.SetScale({ 0.4f, 0.4f });
		shownCountDigit_ = -1;
		zeroElapsed_ = 0.0f;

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
		ParamEditor::BeginGroup("怒りアイコン 全段階共通");
		ParamEditor::RegisterFlag("表示する", &showAngerIcon_);
		ParamEditor::EndGroup();
		bossHpGauge_.RegisterParams("HPゲージ");
		ParamEditor::RegisterValue("ゲージの色が始まる左端のピクセル", &gaugeStartX_, 1.0f, 0.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージの色が終わる右端のピクセル", &gaugeEndX_, 1.0f, 0.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージが追いつく速さ", &gaugeFollowSpeed_, 0.01f, 0.0f, 20.0f);
		bossHpFrame_.RegisterParams("HPの枠");
		bossName_.RegisterParams("HPの所に出す名前の文字");
		remainBadge_.RegisterParams();
		ParamEditor::BeginGroup("防御低下ゲージ");
		ParamEditor::RegisterFlag("倍率の数字を表示する", &isDefenseNumberShown_);
		ParamEditor::RegisterValue("倍率の数字の位置", &defenseNumberCenter_, 1.0f, 0.0f, 1920.0f);
		ParamEditor::RegisterValue("全体の位置のずれ", &defenseOffset_, 1.0f, -1920.0f, 1920.0f);
		ParamEditor::RegisterValue("全体のスケール", &defenseScale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::RegisterValue("表示が追いつく秒数", &defenseFollowTime_, 0.01f, 0.0f, 3.0f);
		ParamEditor::EndGroup();
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("制限時間");
		timerBase_.RegisterParams("時計");
		timeDigits_[0].RegisterTransformParams("数字 十の位");
		timeDigits_[1].RegisterTransformParams("数字 一の位");
		countDigit_.RegisterTransformParams("数字 一桁のとき");
		ParamEditor::RegisterColor("通常の色", &timeDigitColor_);
		ParamEditor::RegisterColor("残り9〜4秒の色", &countColor_);
		ParamEditor::RegisterColor("残り3〜0秒の色", &finalColor_);
		ParamEditor::RegisterValue("残り9〜4秒の大きめの倍率", &countPeakScale_, 0.01f, 0.1f, 5.0f);
		ParamEditor::RegisterValue("残り9〜4秒の震えの幅", &countShake_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("残り3〜0秒の大きめの倍率", &finalPeakScale_, 0.01f, 0.1f, 5.0f);
		ParamEditor::RegisterValue("残り3〜0秒の震えの幅", &finalShake_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("0秒で等倍に戻るまでの秒数", &zeroShrinkTime_, 0.01f, 0.0f, 10.0f);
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

	void GameUi::InitializeDefenseGauge() {
		const auto load = [](UiSprite& sprite, const char* file, const Vector2& topLeft, const Vector2& bottomRight) {
			sprite.Load(std::string(kInGameUiFolder) + file, topLeft, Anchor::LeftTop);
			sprite.SetCrop(topLeft, bottomRight);
		};
		load(defenseBase_, "defense_arrow_base.png", { 1650.0f, 775.0f }, kDefensePivot);
		load(defenseShield_, "defense_shield.png", { 1715.0f, 840.0f }, { 1810.0f, 964.0f });
		load(defenseLabel_, "defense_bougyoteika.png", { 1605.0f, 711.0f }, { 1795.0f, 851.0f });
		defenseMaxLabel_.Load(std::string(kInGameUiFolder) + "max.png", { 1762.5f, 887.0f });
		defenseMaxLabel_.SetCrop({ 1678.0f, 866.0f }, { 1847.0f, 908.0f });
		defenseFill_.Load(std::string(kInGameUiFolder) + "defense_arrow_fill.png",
			{ kDefenseFillTopLeft.x, kDefenseFillBottomRight.y }, Anchor::LeftBottom);
		defenseCross_.Load("Resources/ApplicationResources/UI/Number/kake.png", {});
		defenseCross_.SetCrop({ 33.0f, 34.0f }, { 172.0f, 173.0f });
		defenseCross_.SetScale({ 0.16f, 0.16f });
		defenseCross_.SetColor(kDefenseNumberColor);
		defenseDot_.LoadWhite({}, { 5.0f, 5.0f }, kDefenseNumberColor);
		for (UiSprite& digit : defenseDigits_) {
			digit.Load("Resources/ApplicationResources/UI/Number/0.png", {});
			digit.SetScale({ 0.18f, 0.18f });
			digit.SetColor(kDefenseNumberColor);
		}
		defenseShownDigits_.fill(-1);
	}

	void GameUi::UpdateDefenseGauge(float deltaTime) {
		defenseAlpha_ = Fade(defenseAlpha_, isDefenseShown_, deltaTime);
		if (defenseRate_ != defenseTargetRate_) {
			defenseFromRate_ = defenseShownRate_;
			defenseTargetRate_ = defenseRate_;
			defenseElapsed_ = 0.0f;
		}
		defenseElapsed_ = std::min(defenseElapsed_ + deltaTime, defenseFollowTime_);
		const float t = defenseFollowTime_ > 0.0f ? defenseElapsed_ / defenseFollowTime_ : 1.0f;
		defenseShownRate_ = std::lerp(defenseFromRate_, defenseTargetRate_, t * t * (3.0f - 2.0f * t));

		const float fill = defenseMaxRate_ > 1.0f ? std::clamp((defenseShownRate_ - 1.0f) / (defenseMaxRate_ - 1.0f), 0.0f, 1.0f) : 0.0f;
		// 矢印の先端は固定して、水面より下の範囲だけ元の絵から切り出す
		const float waterY = std::round(std::lerp(kDefenseFillBottomRight.y, kDefenseFillTopLeft.y, fill));
		defenseFill_.SetCrop({ kDefenseFillTopLeft.x, waterY }, kDefenseFillBottomRight);
		// 盾がダメージの計算へ飛び出したときは、ゲージ全体をピカッと光らせてすぐ戻す
		defenseFlash_ = std::max(defenseFlash_ - deltaTime, 0.0f);
		float flash = 1.0f;
		if (BossDamageConfig::kGaugeFlashTime > 0.0f) {
			const float rest = defenseFlash_ / BossDamageConfig::kGaugeFlashTime;
			flash = 1.0f + (BossDamageConfig::kGaugeFlashBrightness - 1.0f) * rest * rest;
		}
		for (UiSprite* sprite : { &defenseBase_, &defenseShield_, &defenseLabel_ }) {
			ApplyDefenseTransform(*sprite);
			sprite->SetAlpha(defenseAlpha_);
			sprite->SetBrightness(flash);
			sprite->Update();
		}
		ApplyDefenseTransform(defenseFill_);
		defenseFill_.SetBrightness(flash);
		defenseFill_.SetAlpha(waterY < kDefenseFillBottomRight.y ? defenseAlpha_ : 0.0f);
		defenseFill_.Update();
		defenseMaxLabel_.SetBrightness(flash);
		UpdateDefenseMaxLabel(fill >= 1.0f, deltaTime);
		UpdateDefenseNumber();
	}

	//満タンになったら中央から弾ませ、そのあとはゆっくり伸び縮みさせる
	void GameUi::UpdateDefenseMaxLabel(bool isFull, float deltaTime) {
		if (!isFull || defenseAlpha_ <= 0.0f) {
			defenseMaxLabelTime_ = 0.0f;
			defenseMaxLabel_.SetAlpha(0.0f);
			return;
		}
		constexpr float popTime = 0.24f;
		constexpr float pulsePeriod = 1.2f;
		defenseMaxLabelTime_ += deltaTime;
		const float t = std::min(defenseMaxLabelTime_ / popTime, 1.0f);
		const float pop = EaseOutBack(t, 0.45f, 1.0f, 3.2f);
		const float pulseTime = std::max(0.0f, defenseMaxLabelTime_ - popTime);
		const float pulse = 1.0f + 0.06f * std::sin(pulseTime * (2.0f * std::numbers::pi_v<float> / pulsePeriod));
		ApplyDefenseTransform(defenseMaxLabel_);
		defenseMaxLabel_.SetScaleRate(defenseScale_ * pop * pulse);
		defenseMaxLabel_.SetAlpha(defenseAlpha_ * std::min(defenseMaxLabelTime_ / 0.06f, 1.0f));
		defenseMaxLabel_.Update();
	}

	//右下を支点に、位置と画像を同じ倍率で伸縮する
	void GameUi::ApplyDefenseTransform(UiSprite& sprite) const {
		sprite.SetScaleRate(defenseScale_);
		sprite.SetOffset(defenseOffset_ + (sprite.GetPosition() - kDefensePivot) * (defenseScale_ - 1.0f));
	}

	void GameUi::UpdateDefenseNumber() {
		defenseDigitCount_ = 0;
		if (!isDefenseNumberShown_ || defenseAlpha_ <= 0.0f) {
			return;
		}
		const std::string digits = std::to_string(std::lround(defenseShownRate_ * 100.0f));
		defenseDigitCount_ = digits.size();
		constexpr float digitSpacing = 23.0f;
		constexpr float dotSpacing = 10.0f;
		const Vector2& center = defenseNumberCenter_;
		float x = center.x - (static_cast<float>(defenseDigitCount_) * digitSpacing + dotSpacing) * 0.5f;
		defenseCross_.Position() = { x, center.y };
		ApplyDefenseTransform(defenseCross_);
		defenseCross_.SetAlpha(defenseAlpha_);
		defenseCross_.Update();
		for (size_t i = 0; i < defenseDigitCount_; ++i) {
			if (i == defenseDigitCount_ - 2) {
				defenseDot_.Position() = { x + (digitSpacing + dotSpacing) * 0.5f, center.y + 11.0f };
				ApplyDefenseTransform(defenseDot_);
				defenseDot_.SetAlpha(defenseAlpha_);
				defenseDot_.Update();
				x += dotSpacing;
			}
			x += digitSpacing;
			UiSprite& digit = defenseDigits_[i];
			SetDigitTexture(digit, defenseShownDigits_[i], digits[i] - '0');
			digit.Position() = { x, center.y };
			ApplyDefenseTransform(digit);
			digit.SetAlpha(defenseAlpha_);
			digit.Update();
		}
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
		// 残りの形態の数は、ゲージが次の形態へ伸び始めるボヨン！で減らす
		const int32_t phaseCount = static_cast<int32_t>(BossPhaseTable::GetPhases().size());
		remainBadge_.Update(bossHpFrame_.GetPosition(), phaseCount - 1 - gaugeMotion_.GetShownPhase(), statusAlpha_, deltaTime);

		// HP類
		playerIcon_.SetAlpha(statusAlpha_);
		playerHpBase_.SetAlpha(statusAlpha_);
		heartEmpty_.SetAlpha(statusAlpha_);
		for (UiSprite& heart : hearts_) {
			heart.SetAlpha(statusAlpha_);
		}
		// ボスの顔は防御低下ゲージのとなりに置いているので、ゲージがはけている場面では顔もはける
		const float bossFaceAlpha = std::min(statusAlpha_, defenseAlpha_);
		bossIcon_.SetAlpha(bossFaceAlpha);
		if (IsAngerIconShown()) {
			UiSprite& angerIcon = angerIcons_[static_cast<size_t>(angerStage_ - 1)];
			const Vector2 cropSize = kAngerCropBottomRight - kAngerCropTopLeft;
			const Vector2 scale = bossIcon_.GetScale();
			angerIcon.CopyLook(bossIcon_, false);
			angerIcon.Position() = bossIcon_.GetPosition();
			angerIcon.SetScale({ scale.x * kBossIconSize.x / cropSize.x, scale.y * kBossIconSize.y / cropSize.y });
			angerIcon.SetAlpha(bossFaceAlpha);
			angerIcon.Update();
		}
		bossHpGauge_.SetAlpha(statusAlpha_);
		bossHpFrame_.SetAlpha(statusAlpha_);
		bossName_.SetAlpha(statusAlpha_);
		timerBase_.SetAlpha(statusAlpha_);
		playerIcon_.Update();
		playerHpBase_.Update();
		heartEmpty_.Update();
		for (UiSprite& heart : hearts_) {
			heart.Update();
		}
		bossIcon_.Update();
		bossHpGauge_.Update();
		bossHpFrame_.Update();
		bossName_.Update();
		timerBase_.Update();
		UpdateTimeDigits(deltaTime);
		UpdateDefenseGauge(deltaTime);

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

	//残り秒数の数字を合わせる
	void GameUi::UpdateTimeDigits(float deltaTime) {
		// 小数点以下は切り上げて、2桁に収める
		timeSeconds_ = std::clamp(static_cast<int32_t>(std::ceil(timeLeft_)), 0, 99);

		// 10秒以上は2桁で出す
		SetDigitTexture(timeDigits_[0], shownDigits_[0], timeSeconds_ / 10);
		SetDigitTexture(timeDigits_[1], shownDigits_[1], timeSeconds_ % 10);
		for (UiSprite& digit : timeDigits_) {
			digit.SetColor(timeDigitColor_);
			digit.SetAlpha(statusAlpha_);
			digit.Update();
		}

		// 9秒からは1桁で出す。9〜4秒と3〜0秒で色と動きを変える
		SetDigitTexture(countDigit_, shownCountDigit_, timeSeconds_ % 10);
		const bool isFinal = timeSeconds_ <= 3;
		const float peakScale = isFinal ? finalPeakScale_ : countPeakScale_;
		const float shake = isFinal ? finalShake_ : countShake_;

		// 0〜1で、1なら大きめ、0なら等倍
		float grow = 0.0f;
		if (timeSeconds_ > 0) {
			// 数字が切り替わった瞬間が1で、次の数字に近づくほど0へ
			zeroElapsed_ = 0.0f;
			grow = std::clamp(timeLeft_ - static_cast<float>(timeSeconds_ - 1), 0.0f, 1.0f);
		} else {
			// 0秒は決めた秒数で等倍まで縮んで、あとはそのまま
			zeroElapsed_ += deltaTime;
			grow = 0.0f;
			if (zeroShrinkTime_ > 0.0f) {
				grow = 1.0f - std::clamp(zeroElapsed_ / zeroShrinkTime_, 0.0f, 1.0f);
			}
		}
		countDigit_.SetScaleRate(1.0f + (peakScale - 1.0f) * grow);

		// 大きいほど強く震える。決めた幅の中でランダムに位置をずらす
		std::uniform_real_distribution<float> range(-1.0f, 1.0f);
		const float shakeWidth = shake * grow;
		countDigit_.SetOffset({ range(random_) * shakeWidth, range(random_) * shakeWidth });
		countDigit_.SetColor(isFinal ? finalColor_ : countColor_);
		countDigit_.SetAlpha(statusAlpha_);
		countDigit_.Update();
	}

	//数字の画像を、変わったときだけ差し替える
	void GameUi::SetDigitTexture(UiSprite& sprite, int32_t& shownDigit, int32_t digit) {
		if (digit == shownDigit) {
			return;
		}
		shownDigit = digit;
		sprite.SetTexture("Resources/ApplicationResources/UI/Number/" + std::to_string(digit) + ".png");
	}

	//HPのゲージを本当のHPに少しずつ合わせる。形態が変わったら0まで減らしきってから、次の形態のHPを左からぐーんと入れてぽよんとゆらす
	void GameUi::UpdateGauge(const Boss& boss, float deltaTime) {
		const int32_t phaseIndex = boss.GetPhaseController().GetIndex();
		const bool hasGauge = phaseIndex >= 0 && phaseIndex < static_cast<int32_t>(kBossGaugeFiles.size());
		float targetRate = 0.0f;
		if (hasGauge && boss.GetMaxHp() > 0) {
			targetRate = static_cast<float>(boss.GetHp()) / static_cast<float>(boss.GetMaxHp());
		}
		//形態が変わったら0まで減らしきってから、左からぐーんと次の形態のHPを入れる
		gaugeMotion_.Update(phaseIndex, targetRate, gaugeFollowSpeed_, deltaTime);
		//形態が変わったら次の形態のゲージの画像にかえる
		if (phaseIndex != gaugePhase_) {
			gaugePhase_ = phaseIndex;
			if (hasGauge) {
				bossHpGauge_.SetTexture(std::string(kInGameUiFolder) + kBossGaugeFiles[static_cast<size_t>(phaseIndex)]);
			}
		}
		bossHpGauge_.SetFill(gaugeMotion_.GetRate(), { gaugeStartX_, kBossGaugeTop }, { gaugeEndX_, kBossGaugeBottom });
		const Vector2 pop = { 1.0f, gaugeMotion_.GetPopStretch() };
		bossHpGauge_.SetStretch(pop);
		bossHpFrame_.SetStretch(pop);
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
		bossHpFrame_.Draw();
		bossName_.Draw();
		bossHpGauge_.Draw();
		UiSprite& bossFace = IsAngerIconShown() ? angerIcons_[static_cast<size_t>(angerStage_ - 1)] : bossIcon_;
		bossFace.Draw();

		// 制限時間がある間は、時計と残り秒数。10秒以上は2桁、9秒からは真ん中に1桁
		if (isTimerShown_) {
			timerBase_.Draw();
			if (timeSeconds_ >= 10) {
				timeDigits_[0].Draw();
				timeDigits_[1].Draw();
			} else {
				countDigit_.Draw();
			}
		}
		// HPゲージの右はしに、あと何回形態が変わるか
		remainBadge_.Draw();
		if (defenseAlpha_ > 0.0f) {
			defenseBase_.Draw();
			defenseFill_.Draw();
			defenseShield_.Draw();
			defenseLabel_.Draw();
			defenseMaxLabel_.Draw();
			if (defenseDigitCount_ > 0) {
				defenseCross_.Draw();
				defenseDot_.Draw();
				for (size_t i = 0; i < defenseDigitCount_; ++i) {
					defenseDigits_[i].Draw();
				}
			}
		}
	}

	bool GameUi::IsAngerIconShown() const {
		return showAngerIcon_ && angerStage_ >= 1 && angerStage_ <= static_cast<int32_t>(angerIcons_.size());
	}

	//今見えているUIの画面の四角を集める
	void GameUi::CollectScreenRects(std::vector<UiRect>& rects) const {
		rects.clear();
		UiRect rect{};
		//雲とコントローラーは画面と同じ大きさの画像なので、描いてある所だけにする
		if (controller_.GetScreenRect({ 0.0f, 689.0f }, { 602.0f, 1080.0f }, rect)) {
			rects.push_back(rect);
		}
		for (const ControlLabel& label : labels_) {
			if (label.sprite.GetScreenRect(rect)) {
				rects.push_back(rect);
			}
		}
		const UiSprite& bossFace = IsAngerIconShown() ? angerIcons_[static_cast<size_t>(angerStage_ - 1)] : bossIcon_;
		const std::array<const UiSprite*, 7> sprites = { &playerHpBase_, &heartEmpty_, &playerIcon_, &bossHpFrame_, &bossName_, &bossHpGauge_, &bossFace };
		for (const UiSprite* sprite : sprites) {
			if (sprite->GetScreenRect(rect)) {
				rects.push_back(rect);
			}
		}
		if (isTimerShown_ && timerBase_.GetScreenRect(rect)) {
			rects.push_back(rect);
		}
		for (const UiSprite* sprite : { &defenseBase_, &defenseLabel_, &defenseMaxLabel_ }) {
			if (sprite->GetScreenRect(rect)) {
				rects.push_back(rect);
			}
		}
		if (defenseDigitCount_ > 0 && defenseCross_.GetScreenRect(rect)) {
			rects.push_back(rect);
		}
		for (size_t i = 0; i < defenseDigitCount_; ++i) {
			if (defenseDigits_[i].GetScreenRect(rect)) {
				rects.push_back(rect);
			}
		}
	}
}
