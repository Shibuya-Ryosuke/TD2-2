#pragma once
#include <RyoEngine.h>
#include <array>
#include "UiSprite.h"
#include "../Config/PlayerConfig.h"

namespace App {
	class PlayerHealth;
	class Boss;

	//ゲーム中にずっと出すプレイヤーのハートとボスのHPゲージ
	class GameUi {
	public:
		//画像を読み込んで、調整する値をParamEditorに出す
		void Initialize();
		//今のHPに合わせる。deltaTimeはゲージが追いつく速さに使う
		void Update(const PlayerHealth& health, const Boss& boss, float deltaTime);
		void Draw();

	private:
		//プレイヤー
		UiSprite playerIcon_;   // プレイヤーの顔
		UiSprite playerHpBase_; // ハートの後ろの板
		UiSprite heartEmpty_;   // 空のハート5個の画像
		std::array<UiSprite, PlayerConfig::kMaxHearts> hearts_; // 残っているハート。1個目の値をほかのハートがまねる
		RyoEngine::Vector2 heartSpacing_ = { 75.0f, 0.0f };      // ハートとハートの間
		int32_t heartCount_ = 0;                                 // 今描くハートの数

		//ボス
		UiSprite bossIcon_;     // ボスの顔
		UiSprite bossHpGauge_;  // HPのゲージ。枠の下に描く
		UiSprite bossHpFrame_;  // HPの枠
		float gaugeStartX_ = 37.0f;  // ゲージの画像で、色が始まる左端のピクセル
		float gaugeEndX_ = 938.0f;   // ゲージの画像で、色が終わる右端のピクセル
		float gaugeRate_ = 1.0f;     // 今見せているゲージの割合
		float gaugeFollowSpeed_ = 1.5f; // ゲージが本当のHPに追いつく速さ。1秒にどれだけの割合動くか
	};
}
