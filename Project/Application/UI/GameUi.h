#pragma once
#include <RyoEngine.h>
#include <array>
#include "UiSprite.h"
#include "../Config/PlayerConfig.h"
#include "../Input/GameInput.h"

namespace App {
	class PlayerHealth;
	class Boss;

	//ゲーム中に出すプレイヤーのハートとボスのHPゲージと操作方法
	//HP類と操作方法はそれぞれフェードで出したり消したりできる
	class GameUi {
	public:
		//画像を読み込んで、調整する値をParamEditorに出す
		void Initialize();
		//HP類を出すか。変えるとフェードする
		void SetShowStatus(bool isShow) { isStatusShown_ = isShow; }
		//ボスの今の怒りの段階。0から数えて、1からは段階に合った怒りアイコンを重ねる
		void SetAngerStage(int32_t stage) { angerStage_ = stage; }
		//制限時間の時計を出すかと残り秒数。出すときは時計の上に残り秒数の文字を重ねる
		void SetTimer(bool isShown, float timeLeft) {
			isTimerShown_ = isShown;
			timeLeft_ = timeLeft;
		}
		//操作方法を出すか。変えるとフェードする
		void SetShowControls(bool isShow) { isControlsShown_ = isShow; }
		//このフレームのプレイヤーの入力。入力があったラベルを押したように見せる
		void SetInput(const PlayerCommand& command) { command_ = command; }
		//「おとす」を押しているようにぽんぽん光らせて、押してほしいことを知らせるか
		void SetBreakHint(bool isHint) { isBreakHint_ = isHint; }
		//フェードを途中にせず、すぐに出すか消すかに合わせる。シーンの最初に使う
		void FinishFade();
		//今のHPに合わせる。deltaTimeはフェードやゲージが追いつく速さに使う
		void Update(const PlayerHealth& health, const Boss& boss, float deltaTime);
		void Draw();

	private:
		//操作方法のラベル1つ
		struct ControlLabel {
			UiSprite sprite;                       // ラベルの画像
			RyoEngine::Vector2 cropLeftTop{};      // 画像から切り出す左上のピクセル
			RyoEngine::Vector2 cropRightBottom{};  // 画像から切り出す右下のピクセル
			float press = 0.0f;                    // 押している度合い。1で押しきっている
		};
		// ラベルの番号
		static constexpr size_t kMoveLabel = 0;  // いどう
		static constexpr size_t kLookLabel = 1;  // むきかえる
		static constexpr size_t kBreakLabel = 2; // おとす

		//alphaをtargetへフェードさせる
		float Fade(float alpha, bool isShown, float deltaTime) const;
		//ラベルの押している度合いを進めて見た目に写す
		void UpdateLabel(ControlLabel& label, bool isPressed, float deltaTime);
		//HPのゲージを本当のHPに少しずつ合わせる
		void UpdateGauge(const Boss& boss, float deltaTime);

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
		std::array<UiSprite, 4> angerIcons_; // 怒りの段階1から4で顔に重ねるアイコン。1枚目の値をほかの段階がまねる
		int32_t angerStage_ = 0;             // 今の怒りの段階

		//制限時間
		UiSprite timerBase_;               // 時計
		bool isTimerShown_ = false;        // 時計を出すか
		float timeLeft_ = 0.0f;            // 残り秒数
		RyoEngine::Vector2 timeTextOffset_ = { -28.0f, 4.0f }; // 残り秒数の文字の、時計の位置からのずれ。文字は左上の位置で置く
		UiSprite bossHpGauge_;  // HPのゲージ。枠の下に描く
		UiSprite bossHpFrame_;  // HPの枠
		float gaugeStartX_ = 37.0f;  // ゲージの画像で、色が始まる左端のピクセル
		float gaugeEndX_ = 938.0f;   // ゲージの画像で、色が終わる右端のピクセル
		float gaugeRate_ = 1.0f;     // 今見せているゲージの割合
		float gaugeFollowSpeed_ = 1.5f; // ゲージが本当のHPに追いつく速さ。1秒にどれだけの割合動くか

		//操作方法
		UiSprite controller_;                    // 雲とコントローラー
		std::array<ControlLabel, 3> labels_{};   // いどう、むきかえる、おとすのラベル
		float pressScale_ = 0.9f;        // 押したときのラベルの大きさの倍率
		float pressBrightness_ = 0.8f;   // 押したときのラベルの明るさの倍率
		float pressReturnSpeed_ = 6.0f;  // 離してから元に戻る速さ。1秒にどれだけ戻るか
		PlayerCommand command_{};        // このフレームの入力
		bool isBreakHint_ = false; // 「おとす」をぽんぽん光らせるか
		float hintTimer_ = 0.0f;    // ぽんぽん光らせる時間

		//フェード
		bool isStatusShown_ = true;    // HP類を出すか
		bool isControlsShown_ = true;  // 操作方法を出すか
		float statusAlpha_ = 1.0f;     // HP類の今の濃さ
		float controlsAlpha_ = 1.0f;   // 操作方法の今の濃さ
		float fadeInTime_ = 0.5f;      // 出てくるまでの秒数
		float fadeOutTime_ = 0.5f;     // 消えるまでの秒数
	};
}
