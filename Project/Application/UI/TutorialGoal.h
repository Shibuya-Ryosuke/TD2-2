#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "UiSprite.h"

namespace App
{
	//チュートリアルで動かせる間に画面の上に出す「ゆかをハンマーでたたこう」
	//上からぽよんと出てふわふわし、足場を壊すたびにぷるんとして、決まった数を壊したら上へひゅっと引っこむ
	class TutorialGoal
	{
	public:
		//画像を読み込んで、位置と大きさと動きをParamEditorに出す
		void Initialize();
		//isShownで出すか引っこめるかを決め、breakCountが増えたらぷるんとさせる
		void Update(bool isShown, int32_t breakCount, float deltaTime);
		//出ている間と引っこむ途中だけ描く
		void Draw();

	private:
		//今の出方
		enum class State
		{
			Hidden, //出ていない
			Show, //出てくるところか、出ている
			Hide, //引っこむ途中
		};

		UiSprite sprite_; //ゆかをハンマーでたたこうの絵
		State state_ = State::Hidden;
		float timer_ = 0.0f; //今の出方になってからの秒数
		float time_ = 0.0f; //出始めてからの秒数で、ふわふわに使う
		float jellyTimer_ = 0.0f; //ぷるんしてからの秒数
		int32_t lastBreakCount_ = 0; //前のフレームの壊した数

		//ParamEditorで調整する値
		float floatHeight_ = 0.0f; //上下にふわふわする長さのピクセル
		float jellyAmount_ = 0.0f; //ぷるんで伸び縮みする割合
	};
}
