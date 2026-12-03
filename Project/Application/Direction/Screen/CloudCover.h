#pragma once
#include <RyoEngine.h>
#include "../../UI/UiSprite.h"

namespace App
{
	//落ちて雲を抜けるときに画面を雲の白でおおい、晴らす
	class CloudCover
	{
	public:
		void Initialize(float alpha); //白い板を用意してalphaの濃さから始める
		void FadeIn(); //白くおおい始める
		void FadeOut(); //晴らし始める
		void SetAlpha(float alpha); //濃さをすぐにalphaにする。カメラを切り替える一瞬の白い光に使う
		void Update(float deltaTime);
		void Draw();
		bool IsCovered() const { return alpha_ >= 1.0f; } //白くおおいきったか
		float GetAlpha() const { return alpha_; }

	private:
		UiSprite sprite_; //画面いっぱいの白
		float alpha_ = 0.0f; //今の濃さ
		bool isIn_ = false; //おおっていく途中か
	};
}
