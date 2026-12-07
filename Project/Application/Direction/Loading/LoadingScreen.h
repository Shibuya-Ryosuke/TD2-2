#pragma once
#include <RyoEngine.h>
#include <array>
#include "../Screen/BlackFade.h"

namespace App
{
	//白い画面のまん中でプレイヤーの2枚の絵が交互に切り替わるロード画面
	//見せる秒数がたったら黒へ消えていく
	class LoadingScreen
	{
	public:
		void Initialize(); //背景と文字とドットとアニメーションを用意する
		//アニメーションを進め、見せる秒数がたって読み込みも終わっていれば黒へ消えていく
		void Update(float deltaTime, bool isLoaded);
		void Draw(); //背景、文字、ドット、プレイヤー、消えていく黒の順に描く
		bool IsFinished() const; //黒へ消えきったか

	private:
		RyoEngine::Sprite background_; //画面いっぱいの白い背景
		BlackFade fadeOut_; //最後に手前からかぶせる黒
		RyoEngine::Sprite text_; //ロード中の文字
		std::array<RyoEngine::Sprite, 3> dots_; //文字の後ろのドット
		std::array<RyoEngine::Sprite, 2> animationFrames_; //まん中に出すプレイヤーの絵
		float timer_ = 0.0f; //始まってからの秒数
		float fadeTimer_ = 0.0f; //黒へ消え始めてからの秒数
	};
}
