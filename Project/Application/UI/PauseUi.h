#pragma once
#include <RyoEngine.h>
#include <array>
#include <string>
#include "UiInOutMotion.h"
#include "UiSprite.h"
#include "../Direction/Pause/PauseIcon.h"

namespace App {
	//ポーズメニューの絵。画像は画面と同じ大きさで、置く位置に描いてあるので真ん中に重ねる
	//ボタンは上から順に番号をつけて、選んでいる番号の押した画像とカーソルを出す
	class PauseUi {
	public:
		static constexpr int32_t kButtonCount = 3; // ボタンの数。PauseMenuの項目と同じ順

		//画像を読み込んで、調整する値をParamEditorに出す
		void Initialize();
		//開いた瞬間に呼ぶ。ボタンの登場とカーソルの揺れを最初から始める
		void Reset();
		//selectedは上から数えた選んでいるボタン
		void Update(int32_t selected, float deltaTime);
		void Draw();

	private:
		UiSprite background_;  // 後ろのゲームを暗くする板
		UiSprite title_;       // 「ポーズ」の文字
		PauseIcon icon_; //文字の横で動くプレイヤーのアイコン
		UiSprite buttons_;     // 押していないボタン3つの画像
		std::array<UiSprite, kButtonCount> pushedButtons_; // 選んでいるときのボタン。上から順
		UiSprite cursor_;      // 選んでいるボタンの横の三角
		UiInOutMotion buttonMotion_; // ボタンだけを右から出して弾ませる

		int32_t selected_ = 0;   // 選んでいるボタン
		float elapsed_ = 0.0f;   // 開いてからの秒数。カーソルを揺らすのに使う

		// ParamEditorで調整する値
		RyoEngine::Vector2 cursorFirstPosition_ = { 960.0f, 341.5f }; // いちばん上のボタンを選んでいるときのカーソルの位置
		RyoEngine::Vector2 cursorSpacing_ = { 0.0f, 198.5f };       // ボタン1つ分でカーソルがずれる量
		float cursorSwingWidth_ = 8.0f;  // カーソルが左右に揺れる幅のピクセル
		float cursorSwingSpeed_ = 2.0f;  // カーソルが1秒に何回揺れるか
	};
}
