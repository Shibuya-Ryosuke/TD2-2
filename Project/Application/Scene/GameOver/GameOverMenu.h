#pragma once
#include <cstdint>
#include "../../UI/ResultUi.h"

namespace App
{
	//タイトルに戻るか、ボス戦の最初からやり直すかのゲームオーバーとゲームクリアのメニュー。並びは画像に合わせている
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

		//絵を読み込む。isClearがtrueならゲームクリアの見出しにする
		void Initialize(bool isClear);
		//上下で選んで決定したものを返す
		Choice Update();
		//メニューを描く
		void Draw();
		//選んで、絵が飛んでいき始めたか
		bool IsDecided() const { return decided_ != Choice::None; }

	private:
		//選んでいる項目をstepだけ上下にずらしてはしで回り込む
		void Move(int32_t step);
		//入力で選んでいる項目を動かして、決定したものを返す
		Choice UpdateInput();

		int32_t selected_ = 0; //上から数えた選んでいる項目
		bool isStickHeld_ = true; //右スティックを倒したままか
		Choice decided_ = Choice::None; //決定したもの。絵が飛んでいき終わってから返す
		ResultUi ui_; //ゲームオーバーかゲームクリアの絵
	};
}
