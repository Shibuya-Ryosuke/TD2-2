#pragma once
#include <RyoEngine.h>
#include <array>
#include "../Screen/BlackFade.h"

namespace App
{
	//黒い画面のまん中でプレイヤーのアイコンがくるっと回り、右下の「ロード中」のドットが1つずつ増えるロード画面
	//見せる秒数がたったら黒へ消えていく
	class LoadingScreen
	{
	public:
		void Initialize(); //黒と文字とドットとアイコンを用意する
		//ドットとアイコンを進め、見せる秒数がたって読み込みも終わっていれば黒へ消えていく
		void Update(float deltaTime, bool isLoaded);
		void Draw(); //黒、文字、ドット、アイコン、消えていく黒の順に描く
		bool IsFinished() const; //黒へ消えきったか

	private:
		void PlaceIcon(); //今の秒数でアイコンを回す

		BlackFade background_; //いちばん後ろの黒
		BlackFade fadeOut_; //最後に手前からかぶせる黒
		RyoEngine::Sprite text_; //ロード中の文字
		std::array<RyoEngine::Sprite, 3> dots_; //文字の後ろのドット
		RyoEngine::Sprite icon_; //まん中のアイコン
		RyoEngine::Vector2 screenScale_ = { 1.0f, 1.0f }; //文字の画像を作った画面から今の画面への倍率
		float timer_ = 0.0f; //始まってからの秒数
		float fadeTimer_ = 0.0f; //黒へ消え始めてからの秒数
	};
}
