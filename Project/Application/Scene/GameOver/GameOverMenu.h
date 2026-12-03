#pragma once
#include <cstdint>
#include "../../UI/ResultUi.h"

namespace App
{
	//タイトルに戻るか、ボス戦の最初からやり直すかのゲームオーバーのメニュー。並びは画像に合わせている
	class GameOverMenu
	{
	public:
		//このフレームで選ばれたもの
		enum class Choice
		{
			None, //まだ選んでいない
			Title, //タイトルにもどる
			Retry, //ボス戦の最初からやり直す
		};

		//ゲームオーバーの絵を読み込む
		void Initialize();
		//上下で選んで決定したものを返す
		Choice Update();
		//メニューを描く
		void Draw();

	private:
		//選んでいる項目をstepだけ上下にずらしてはしで回り込む
		void Move(int32_t step);
		//入力で選んでいる項目を動かして、決定したものを返す
		Choice UpdateInput();

		int32_t selected_ = 0; //上から数えた選んでいる項目
		bool isStickHeld_ = true; //右スティックを倒したままか
		ResultUi ui_; //ゲームオーバーの絵
	};
}
