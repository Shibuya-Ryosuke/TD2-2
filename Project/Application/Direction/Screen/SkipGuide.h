#pragma once
#include <RyoEngine.h>
#include "../../UI/UiSprite.h"

namespace App
{
	//飛ばせる演出の間だけ、画面の左上に「Aボタンでスキップ」をふわっと出して、ゆっくり明滅させる
	class SkipGuide
	{
	public:
		void Initialize(); //絵を読みこんで見えなくしておく
		void Show(); //出し始める。もう出ていれば何もしない
		void Hide(); //消し始める
		void Update(float deltaTime);
		void Draw();

	private:
		UiSprite sprite_; //画面と同じ大きさの案内の絵
		bool isShown_ = false; //出しているか
		float timer_ = 0.0f; //出し始めてからの秒数
		float alpha_ = 0.0f; //今の濃さ
	};
}
