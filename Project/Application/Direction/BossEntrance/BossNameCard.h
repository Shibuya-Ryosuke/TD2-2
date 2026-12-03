#pragma once
#include <RyoEngine.h>
#include "../../UI/UiSprite.h"

namespace App
{
	//ボスが威嚇したときに、ボスの名前をドン！と大きく出してバンと縮め、ぷるんと揺らして、消すときはふわっと消す
	class BossNameCard
	{
	public:
		void Initialize(); //名前の絵を切り出して見えなくしておく
		void Show(); //ドン！と出す
		void Hide(); //ふわっと消し始める
		void HideNow(); //すぐに消す
		void Update(float deltaTime);
		void Draw();

	private:
		UiSprite sprite_; //名前の所だけ切り出した絵
		RyoEngine::Vector2 center_{}; //名前のまん中の画面の位置
		bool isShown_ = false; //出しているか
		float timer_ = 0.0f; //出してからの秒数
		float alpha_ = 0.0f; //今の濃さ
	};
}
