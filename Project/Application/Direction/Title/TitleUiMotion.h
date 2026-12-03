#pragma once
#include <RyoEngine.h>
#include <cstdint>

namespace App
{
	//タイトルのはじめるとやめるのボタンの動きで、上からぷりんみたいにぽよーんと出てきて、選んだらスライムみたいに左へびよーんと飛んでいく
	//ボタンごとの位置のずらしと縦横の大きさの倍率を作るだけで、絵はTitleUiが持つ
	class TitleUiMotion
	{
	public:
		//今の動き
		enum class State
		{
			Hidden, //まだ出ていない
			Appear, //上から出てくる
			Leave, //左へ飛んでいく
			Gone, //飛んでいった
		};

		void Reset(); //出ていない所へ戻す
		void Appear(); //上から出てくるのを始める
		void Leave(); //左へ飛んでいくのを始める
		void Update(float deltaTime); //動きを進める

		//index番目のボタンの、位置のずらしのピクセルと縦横の大きさの倍率
		void Make(int32_t index, RyoEngine::Vector2& offset, RyoEngine::Vector2& scale) const;

		State GetState() const { return state_; }
		bool IsReady() const; //出てきてボタンを選べるか
		bool IsVisible() const; //描くか

	private:
		void MakeAppear(float time, RyoEngine::Vector2& offset, RyoEngine::Vector2& scale) const; //出てくる途中
		void MakeLeave(float time, RyoEngine::Vector2& offset, RyoEngine::Vector2& scale) const; //飛んでいく途中

		State state_ = State::Hidden; //今の動き
		float timer_ = 0.0f; //今の動きを始めてからの秒数
	};
}
