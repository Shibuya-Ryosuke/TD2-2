#pragma once
#include <cstdint>
#include "../../UI/PauseUi.h"

namespace App
{
	//ゲームに戻る、リトライ、タイトルに戻るのポーズメニュー。並びは画像に合わせている
	class PauseMenu
	{
	public:
		//このフレームで選ばれたもの
		enum class Choice
		{
			None, //まだ選んでいない
			Resume, //ゲームにもどる
			Retry, //インゲームの最初からやり直す
			Title, //タイトルにもどる
		};

		//ポーズの絵を読み込む
		void Initialize();
		//いちばん上を選んだ状態で開く
		void Open();
		//閉じる
		void Close() { isOpen_ = false; }
		bool IsOpen() const { return isOpen_; }

		//上下で選んで決定したものを返す
		Choice Update();
		//開いている間だけメニューを描く
		void Draw();

	private:
		//入力で選んでいる項目を動かして、決定したものを返す
		Choice UpdateInput();
		//選んでいる項目をstepだけ上下にずらしてはしで回り込む
		void Move(int32_t step);

		bool isOpen_ = false;
		int32_t selected_ = 0; //上から数えた選んでいる項目
		bool isStickHeld_ = false; //右スティックを倒したままか
		PauseUi ui_; //ポーズの絵
	};
}
