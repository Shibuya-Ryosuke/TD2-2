#pragma once
#include <RyoEngine.h>
#include <array>
#include "UiSprite.h"
#include "UiInOutMotion.h"

namespace App {
	//タイトル画面の「はじめる」と「やめる」
	//上下で選んで、選んでいる方はsinで大きくなったり小さくなったりする
	class TitleUi {
	public:
		//このフレームで決定したもの
		enum class Choice {
			None,  // まだ決めていない
			Start, // はじめる
			Quit,  // やめる
		};

		//画像を読み込んで、調整する値をParamEditorに出す
		void Initialize();
		//canChooseがtrueになったら上から出てきて、出きってから入力で選べる。選んだら左へ飛んでいく。見た目は毎フレーム合わせる
		Choice Update(bool canChoose, float deltaTime);
		void Draw();
		//出てくる、飛んでいく動き。タイトルロゴを同じ動きにするのに使う
		const UiInOutMotion& GetMotion() const { return motion_; }

	private:
		//入力で選んでいるボタンを動かして、決定したものを返す
		Choice UpdateInput();
		//選んでいるボタンをstepだけ上下にずらす。はしで回り込む
		void Move(int32_t step);

	private:
		static constexpr int32_t kButtonCount = 2; // ボタンの数。上から はじめる、やめる

		std::array<UiSprite, kButtonCount> buttons_; // 上から はじめる、やめる
		UiInOutMotion motion_; // 上からぷりんと出てきて、選んだら左へスライムみたいに飛んでいく動き
		int32_t selected_ = 0;      // 選んでいるボタン
		float elapsed_ = 0.0f;      // 選んでからの秒数。揺れに使う
		bool isStickHeld_ = true;   // 右スティックを倒したままか

		// ParamEditorで調整する値
		float swingScale_ = 0.06f;          // 選んでいるときに大きさが変わる幅。0.06なら1倍から上下に6%
		float swingSpeed_ = 1.2f;           // 選んでいるときに1秒に何回大きくなったり小さくなったりするか
		float unselectedBrightness_ = 0.75f; // 選んでいない方の明るさの倍率
		float stickThreshold_ = 0.5f;       // 右スティックをこれ以上倒したら1つ動く
		float stickRelease_ = 0.3f;         // 右スティックをこれより戻したら次に倒せる
	};
}
