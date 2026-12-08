#pragma once
#include <RyoEngine.h>
#include <array>
#include <random>
#include <vector>
#include "UiSprite.h"
#include "BossGaugeMotion.h"
#include "RemainBadge.h"
#include "../Config/PlayerConfig.h"
#include "../Config/BossDamageConfig.h"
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
		void SetDefenseRate(bool isShown, float rate, float maxRate) {
			isDefenseShown_ = isShown;
			defenseRate_ = rate;
			defenseMaxRate_ = maxRate;
		}
		//制限時間の時計を出すかと残り秒数。出すときは時計の上に残り秒数の文字を重ねる
		void SetTimer(bool isShown, float timeLeft) {
			isTimerShown_ = isShown;
			timeLeft_ = timeLeft;
		}
		//時計が画面のどこに出ているか。見えていなければfalse
		bool GetTimerRect(UiRect& rect) const { return timerBase_.GetScreenRect(rect); }
		//右下の防御低下ゲージの盾の画面の四角。出ていなければfalse
		bool GetDefenseShieldRect(UiRect& rect) const { return defenseShield_.GetScreenRect(rect); }
		//ダメージの計算へ盾が飛び出したので、防御低下ゲージをピカッと光らせる
		void FlashDefense() { defenseFlash_ = BossDamageConfig::kGaugeFlashTime; }
		//操作方法を出すか。変えるとフェードする
		void SetShowControls(bool isShow) { isControlsShown_ = isShow; }
		//このフレームのプレイヤーの入力。入力があったラベルを押したように見せる
		void SetInput(const PlayerCommand& command) { command_ = command; }
		//「おとす」を押しているようにぽんぽん光らせて、押してほしいことを知らせるか
		void SetBreakHint(bool isHint) { isBreakHint_ = isHint; }
		//trueの間はボスのHPゲージを0のまま待たせ、形態が変わる演出のボヨン！でfalseにすると満タンへ伸び始める
		void SetGaugeHold(bool isHold) { gaugeMotion_.SetHold(isHold); }
		//エディタで試すときに、ボスのHPゲージをphaseIndexの形態の満タンにすぐ合わせる
		void SnapGauge(int32_t phaseIndex) { gaugeMotion_.Snap(phaseIndex); }
		//フェードを途中にせず、すぐに出すか消すかに合わせる。シーンの最初に使う
		void FinishFade();
		//今のHPに合わせる。deltaTimeはフェードやゲージが追いつく速さに使う
		void Update(const PlayerHealth& health, const Boss& boss, float deltaTime);
		void Draw();
		//今見えているUIの画面の四角を集める。ふきだしをUIにかぶせないために使う
		void CollectScreenRects(std::vector<UiRect>& rects) const;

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
		//残り秒数の数字を合わせる。10秒からは一の位だけを時計の真ん中に出して、毎秒大きく出てから縮める
		void UpdateTimeDigits(float deltaTime);
		//数字の画像を、変わったときだけ差し替える
		void SetDigitTexture(UiSprite& sprite, int32_t& shownDigit, int32_t digit);
		//HPのゲージを本当のHPに少しずつ合わせる
		void UpdateGauge(const Boss& boss, float deltaTime);
		void InitializeDefenseGauge();
		void UpdateDefenseGauge(float deltaTime);
		void UpdateDefenseMaxLabel(bool isFull, float deltaTime);
		void UpdateDefenseNumber();
		void ApplyDefenseTransform(UiSprite& sprite) const;
		bool IsAngerIconShown() const;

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
		std::array<UiSprite, 4> angerIcons_; // 怒りの段階1から4で通常の顔と差し替える
		int32_t angerStage_ = 0;             // 今の怒りの段階
		bool showAngerIcon_ = true;

		//防御低下。落下ダメージの倍率に合わせて矢印の水面を動かす
		UiSprite defenseBase_;
		UiSprite defenseFill_;
		UiSprite defenseShield_;
		UiSprite defenseLabel_;
		UiSprite defenseMaxLabel_;
		UiSprite defenseCross_;
		UiSprite defenseDot_;
		std::array<UiSprite, 4> defenseDigits_;
		std::array<int32_t, 4> defenseShownDigits_;
		size_t defenseDigitCount_ = 0;
		bool isDefenseNumberShown_ = false;
		bool isDefenseShown_ = false;
		float defenseAlpha_ = 0.0f;
		float defenseRate_ = 1.0f;
		float defenseMaxRate_ = 1.0f;
		float defenseShownRate_ = 1.0f;
		float defenseFromRate_ = 1.0f;
		float defenseTargetRate_ = 1.0f;
		float defenseElapsed_ = 0.0f;
		float defenseFollowTime_ = 0.3f;
		float defenseMaxLabelTime_ = 0.0f;
		float defenseScale_ = 1.0f;
		float defenseFlash_ = 0.0f;          // 防御低下ゲージがピカッと光っている残りの秒数
		RyoEngine::Vector2 defenseOffset_{};
		RyoEngine::Vector2 defenseNumberCenter_ = { 1628.0f, 899.0f };

		//制限時間
		UiSprite timerBase_;               // 時計
		bool isTimerShown_ = false;        // 時計を出すか
		float timeLeft_ = 0.0f;            // 残り秒数
		std::array<UiSprite, 2> timeDigits_;              // 10秒以上のときの数字。十の位、一の位の順
		std::array<int32_t, 2> shownDigits_ = { -1, -1 }; // 桁ごとに今の画像の数字。変わったときだけ差し替える
		UiSprite countDigit_;                             // 9秒からの、時計の真ん中に出す1桁の数字
		int32_t shownCountDigit_ = -1;                    // 1桁の数字の今の画像の数字
		int32_t timeSeconds_ = 0;                         // 出す秒数。小数点以下は切り上げ
		float zeroElapsed_ = 0.0f;                        // 0秒になってからの秒数
		std::mt19937 random_{ std::random_device{}() };   // 震えに使う乱数

		// 数字の色
		RyoEngine::Vector4 timeDigitColor_ = { 0.85f, 0.3f, 0.5f, 1.0f };   // 10秒以上
		RyoEngine::Vector4 countColor_ = { 1.0f, 0.55f, 0.2f, 1.0f };       // 残り9〜4秒
		RyoEngine::Vector4 finalColor_ = { 1.0f, 0.2f, 0.2f, 1.0f };        // 残り3〜0秒
		// 残り9〜4秒の動き
		float countPeakScale_ = 1.3f;  // 数字が切り替わった瞬間の大きさの倍率。次の数字までに等倍へ縮む
		float countShake_ = 0.0f;      // 震えの幅のピクセル
		// 残り3〜0秒の動き
		float finalPeakScale_ = 1.6f;  // 数字が切り替わった瞬間の大きさの倍率
		float finalShake_ = 4.0f;      // 震えの幅のピクセル
		float zeroShrinkTime_ = 0.5f;  // 0秒になってから等倍に戻るまでの秒数
		UiSprite bossHpGauge_;  // HPのゲージ。枠の下に描く
		UiSprite bossHpFrame_;  // HPの枠
		UiSprite bossName_;     // 「ツミキング」の文字

    float gaugeStartX_ = 1173.0f; // ゲージの画像で、色が始まる左端のピクセル
		float gaugeEndX_ = 1902.0f;   // ゲージの画像で、色が終わる右端のピクセル
		int32_t gaugePhase_ = 0;      // 今出しているゲージの画像の形態。第5形態からはゲージを描かない
		BossGaugeMotion gaugeMotion_; //今見せているゲージの割合と、形態が変わったときに0まで減らしてから次のHPを入れる動き
		RemainBadge remainBadge_; //ボスのHPゲージの右はしの、あと何回形態が変わるかの×の数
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
