#pragma once
#include <RyoEngine.h>

namespace App
{
	//1x1の黒い画像を画面いっぱいに広げて、濃さを変えて暗転させる
	class BlackFade
	{
	public:
		//黒い画像を読みこんで、透明から始める
		void Initialize(const char* texturePath);
		//0で見えない、1で真っ黒
		void SetAlpha(float alpha);
		float GetAlpha() const { return alpha_; }
		//少しでも見えるときだけ、ほかのものより手前に描く
		void Draw();

	private:
		RyoEngine::Sprite sprite_; //画面いっぱいの黒
		float alpha_ = 0.0f; //濃さ
	};
}
