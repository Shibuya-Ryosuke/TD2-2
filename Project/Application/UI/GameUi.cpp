#include "GameUi.h"
#include "../Object/Player/PlayerHealth.h"
#include "../Object/Boss/Boss.h"
#include <algorithm>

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
		bossHpGauge_.Load(folder + "boss_hpgage.png", { 563.0f, 995.0f }, Anchor::Left);
		bossHpFrame_.Load(folder + "boss_hpFrame.png", { 1010.0f, 990.0f });

		ParamEditor::BeginGroup("インゲームUI");
		ParamEditor::BeginGroup("プレイヤー");
		playerIcon_.RegisterParams("顔");
		playerHpBase_.RegisterParams("ハートの後ろの板");
		heartEmpty_.RegisterParams("空のハート");
		hearts_[0].RegisterParams("ハート 位置は1個目");
		ParamEditor::RegisterValue("ハートの間", &heartSpacing_, 0.5f, -500.0f, 500.0f);
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("ボス");
		bossIcon_.RegisterParams("顔");
		bossHpGauge_.RegisterParams("HPゲージ");
		ParamEditor::RegisterValue("ゲージの色が始まる左端のピクセル", &gaugeStartX_, 1.0f, 0.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージの色が終わる右端のピクセル", &gaugeEndX_, 1.0f, 0.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージが追いつく速さ", &gaugeFollowSpeed_, 0.01f, 0.0f, 20.0f);
		bossHpFrame_.RegisterParams("HPの枠");
		ParamEditor::EndGroup();
		ParamEditor::EndGroup();
	}

	//今のHPに合わせる
	void GameUi::Update(const PlayerHealth& health, const Boss& boss, float deltaTime) {
		// ハートは残っている数だけ。2個目からは1個目の見た目をまねて、間をあけて並べる
		heartCount_ = std::clamp(health.GetHearts(), 0, PlayerConfig::kMaxHearts);
		for (size_t i = 1; i < hearts_.size(); ++i) {
			hearts_[i].CopyLook(hearts_[0]);
			hearts_[i].Position() = hearts_[0].GetPosition() + heartSpacing_ * static_cast<float>(i);
		}

		// ボスのHPの割合。ゲージは本当の割合に少しずつ追いつく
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

		playerIcon_.Update();
		playerHpBase_.Update();
		heartEmpty_.Update();
		for (UiSprite& heart : hearts_) {
			heart.Update();
		}
		bossIcon_.Update();
		bossHpGauge_.Update();
		bossHpFrame_.Update();
	}

	//後ろから順に描く
	void GameUi::Draw() {
		playerHpBase_.Draw();
		heartEmpty_.Draw();
		for (int32_t i = 0; i < heartCount_; ++i) {
			hearts_[static_cast<size_t>(i)].Draw();
		}
		playerIcon_.Draw();

		bossHpGauge_.Draw();
		bossHpFrame_.Draw();
		bossIcon_.Draw();
	}
}
