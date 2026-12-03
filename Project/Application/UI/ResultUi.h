#pragma once
#include <RyoEngine.h>
#include <array>
#include "UiSprite.h"

namespace App {
	//ゲームオーバーとゲームクリアの見出しとボタン
	//画像は画面と同じ大きさで、置く位置に描いてあるので真ん中に重ねる
	//選んでいるボタンの押した画像とカーソルの出し方はポーズと同じ。カーソルの画像もポーズのものを使う
	class ResultUi {
	public:
		static constexpr int32_t kButtonCount = 2; // ボタンの数。上から タイトル、リトライ

		//画像を読み込んで、調整する値をParamEditorに出す
		//isClearがtrueならゲームクリアの見出し、falseならゲームオーバーの見出し。ボタンはどちらも同じ
		void Initialize(bool isClear);
		//selectedは上から数えた選んでいるボタン
		void Update(int32_t selected, float deltaTime);
		void Draw();

	private:
		bool isClear_ = false;   // ゲームクリアか
		UiSprite heading_;       // 「ゲームクリア」か「ゲームオーバー…」の文字
		UiSprite buttons_;       // 押していないボタン2つの画像
		std::array<UiSprite, kButtonCount> pushedButtons_; // 選んでいるときのボタン。上から順
		UiSprite cursor_;        // 選んでいるボタンの横の三角

		int32_t selected_ = 0;   // 選んでいるボタン
		float elapsed_ = 0.0f;   // 出てからの秒数。カーソルを揺らすのに使う

		// ParamEditorで調整する値
		RyoEngine::Vector2 cursorFirstPosition_ = { 382.0f, 595.0f }; // いちばん上のボタンを選んでいるときのカーソルの位置
		RyoEngine::Vector2 cursorSpacing_ = { 0.0f, 147.0f };       // ボタン1つ分でカーソルがずれる量
		float cursorSwingWidth_ = 8.0f;  // カーソルが左右に揺れる幅のピクセル
		float cursorSwingSpeed_ = 2.0f;  // カーソルが1秒に何回揺れるか
	};
}
