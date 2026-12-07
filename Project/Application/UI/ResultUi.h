#pragma once
#include <RyoEngine.h>
#include <array>
#include "UiSprite.h"
#include "UiInOutMotion.h"

namespace App {
	//ゲームオーバーとゲームクリアの見出しとボタン
	//画像は画面と同じ大きさなので、見出しとボタンとカーソルはそれぞれ絵の所だけ切り出して置く
	//切り出すと伸び縮みがその部品を中心にかかるので、着地したあとにぷるぷるできる
	//選んでいるボタンの押した画像とカーソルの出し方はポーズと同じ。カーソルの画像もポーズのものを使う
	//ゲームオーバーのときは、着地した見出しが腐った柱のように下の角を支点にカクカクと傾く
	class ResultUi {
	public:
		static constexpr int32_t kButtonCount = 2; // ボタンの数。上から タイトル、リトライ

		//画像を読み込んで、調整する値をParamEditorに出す
		//isClearがtrueならゲームクリアの見出し、falseならゲームオーバーの見出し。ボタンはどちらも同じ
		void Initialize(bool isClear);
		//selectedは上から数えた選んでいるボタン。初めて呼んだときに上から出てくる
		void Update(int32_t selected, float deltaTime);
		void Draw();
		//左へ飛んでいくのを始める
		void Leave() { motion_.Leave(); }
		//出てきて選べるか
		bool IsReady() const { return motion_.IsReady(); }
		//飛んでいき終わったか
		bool IsGone() const { return motion_.IsGone(); }

		bool IsRetryFirst() const { return !isClear_; } //ゲームオーバーのときは上のボタンをリトライにする

	private:
		//動きと選んでいるボタンに合わせて絵を置く
		void UpdateSprites(float deltaTime);
		//着地してからの秒数で、腐った柱の傾きのラジアンを作る
		float MakeTilt(float time) const;

		// 部品の番号。見出しが先に、ボタンが少し遅れて動く
		static constexpr int32_t kHeadingItem = 0;
		static constexpr int32_t kButtonItem = 1;

		bool isClear_ = false;   // ゲームクリアか
		UiSprite heading_;       // 「ゲームクリア」か「ゲームオーバー…」の文字
		UiSprite buttons_;       // 押していないボタン2つの画像
		std::array<UiSprite, kButtonCount> pushedButtons_; // 選んでいるときのボタン。上から順
		UiSprite cursor_;        // 選んでいるボタンの横の三角
		std::array<UiSprite, kButtonCount> swappedButtons_; //ゲームオーバーで、押していないボタンの絵を上下に切り分けて入れかえたもの。上がリトライ、下がタイトル

		UiInOutMotion motion_;   // 上からぷりんと出てきて、選んだら左へ飛んでいく動き
		int32_t selected_ = 0;   // 選んでいるボタン
		float elapsed_ = 0.0f;   // 出てからの秒数。カーソルを揺らすのに使う
		float tiltTimer_ = 0.0f; // 見出しが着地してからの秒数。傾きに使う

		// ParamEditorで調整する値
		RyoEngine::Vector2 cursorFirstPosition_ = { 65.5f, 670.5f }; // いちばん上のボタンを選んでいるときのカーソルの真ん中
		RyoEngine::Vector2 cursorSpacing_ = { 0.0f, 147.0f };       // ボタン1つ分でカーソルがずれる量
		float cursorSwingWidth_ = 8.0f;  // カーソルが左右に揺れる幅のピクセル
		float cursorSwingSpeed_ = 2.0f;  // カーソルが1秒に何回揺れるか

		// 腐った柱の傾き。ゲームオーバーのときだけ
		float tiltDelay_ = 0.3f;         // 着地してから傾き始めるまでの秒数
		int32_t tiltSteps_ = 3;          // 何段に分けて傾くか
		float tiltStepAngle_ = 4.0f;     // 1段で傾く角度の度
		float tiltStepTime_ = 0.08f;     // 1段で傾く秒数
		float tiltPause_ = 0.35f;        // 段と段の間に止まる秒数
		float creakAngle_ = 0.6f;        // 傾いたあとにがたつく幅の度
		float creakTime_ = 0.2f;         // がたつく秒数
		float creakSpeed_ = 40.0f;       // がたつく速さ
		bool isTiltRight_ = true;        // 右に傾くか。左にするときは見出しのアンカーも左下にする
	};
}
