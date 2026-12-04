#pragma once
#include <RyoEngine.h>
#include <array>
#include "../../Config/TalkConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	//ふきだしのふちから話す人の方へ、大きい順に小さい丸を並べるしっぽ
	//丸はふきだしの絵を縦横べつべつに縮めて作るので、ふきだしと同じ色と形になる
	class TalkTail
	{
	public:
		//ふきだしの絵を読む
		void Load(const TalkConfig::TalkImage& image);
		//まん中がcenterで大きさの半分がhalfのふきだしから、speakerの四角へ向けて丸を並べ、濃さalphaにする
		void Place(const RyoEngine::Vector2& center, const RyoEngine::Vector2& half, const UiRect& speaker, float alpha);
		void Draw();

	private:
		std::array<UiSprite, TalkConfig::kTailDotSizes.size()> dots_; //ふきだしに近い方から並べた丸
		RyoEngine::Vector2 imageSize_{}; //切り出したふきだしの絵の大きさ
		bool isShown_ = false; //丸を出すか
	};
}
