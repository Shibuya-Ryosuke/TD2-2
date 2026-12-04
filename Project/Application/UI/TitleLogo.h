#pragma once
#include <RyoEngine.h>
#include "UiSprite.h"
#include "UiInOutMotion.h"

namespace App
{
	//タイトル画面のロゴ。はじめるとやめると同じ動きで上から出てきて左へはけていき、待っている間はふわふわして、ときどきぴょこんと跳ねる
	class TitleLogo
	{
	public:
		void Initialize(); //画像を読み込んで、位置と動きをParamEditorに出す
		void Update(const UiInOutMotion& motion, float deltaTime); //motionの出てくる、はける動きに、ふわふわとぴょこんを重ねる
		void Draw(const UiInOutMotion& motion); //motionで見えている間だけ描く

	private:
		void MakeIdle(RyoEngine::Vector2& offset, RyoEngine::Vector2& stretch, float& tilt) const; //ふわふわとぴょこんのずらしと伸び縮みと傾き

		UiSprite sprite_; //ロゴの絵
		float time_ = 0.0f; //出てきてからの秒数

		//ParamEditorで調整する値
		float floatHeight_ = 0.0f; //上下にふわふわする長さのピクセル
		float floatSpeed_ = 0.0f; //1秒にふわふわする回数
		float swayAngle_ = 0.0f; //左右にゆらゆら傾くラジアン
		float swaySpeed_ = 0.0f; //1秒にゆらゆらする回数
		float hopInterval_ = 0.0f; //ぴょこんの間の秒数
		float hopTime_ = 0.0f; //跳ねて戻るまでの秒数
		float hopHeight_ = 0.0f; //跳ねる高さのピクセル
		float hopSquash_ = 0.0f; //跳ねる前と着いたときにつぶれる割合
	};
}
