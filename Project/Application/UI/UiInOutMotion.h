#pragma once
#include <RyoEngine.h>
#include <cstdint>

namespace App
{
	//UIの部品が上からぷりんみたいにぽよーんと出てきて、選んだらスライムみたいに左へびよーんと飛んでいく動き
	//部品ごとの位置のずらしと縦横の大きさの倍率を作るだけで、絵は使う側が持つ
	//番号の大きい部品ほど少し遅れて動く。動きの値はParamEditorで調整できる
	class UiInOutMotion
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

		//動きの値をParamEditorの今のグループの中に出す
		void RegisterParams();
		//出ていない所へ戻す。itemCountは動かす部品の数
		void Reset(int32_t itemCount);
		void Appear(); //上から出てくるのを始める
		void Leave(); //左へ飛んでいくのを始める
		void Update(float deltaTime); //動きを進める

		//index番目の部品の、位置のずらしのピクセルと縦横の大きさの倍率
		void Make(int32_t index, RyoEngine::Vector2& offset, RyoEngine::Vector2& scale) const;

		State GetState() const { return state_; }
		bool IsReady() const; //出てきて選べるか
		bool IsVisible() const; //描くか
		bool IsGone() const { return state_ == State::Gone; } //飛んでいき終わったか
		bool HasLanded(int32_t index) const; //index番目の部品が上からおりて着いたか。飛んでいく間も着いたことにする

	private:
		void MakeAppear(float time, RyoEngine::Vector2& offset, RyoEngine::Vector2& scale) const; //出てくる途中
		void MakeLeave(float time, RyoEngine::Vector2& offset, RyoEngine::Vector2& scale) const; //飛んでいく途中

		State state_ = State::Hidden; //今の動き
		float timer_ = 0.0f; //今の動きを始めてからの秒数
		int32_t itemCount_ = 1; //動かす部品の数

		// ParamEditorで調整する値
		float stagger_ = 0.12f; //次の部品が遅れて動き出す秒数
		float dropHeight_ = 700.0f; //出てくるときに上からおりてくる長さのピクセル
		float dropTime_ = 0.28f; //上からおりて着くまでの秒数
		float jellyPower_ = 0.3f; //着いたときにつぶれる割合
		float jellyFade_ = 5.5f; //ぽよんぽよんが収まる速さ
		float jellyWave_ = 22.0f; //ぽよんぽよんの速さ
		float readyTime_ = 0.35f; //出始めてから選べるようになるまでの秒数
		float pullTime_ = 0.12f; //飛んでいく前に右へぎゅっとためる秒数
		float pullDistance_ = 30.0f; //ためるときに右へずれる長さのピクセル
		float pullSquash_ = 0.2f; //ためるときに横につぶれる割合
		float flyTime_ = 0.4f; //左へ飛んで画面の外へ出るまでの秒数
		float flyDistance_ = 1300.0f; //左へ飛ぶ長さのピクセル
		float flyStretch_ = 0.6f; //飛ぶときに横へのびる割合
		float flyWobble_ = 14.0f; //飛びながら縦にぷるぷるする速さ
	};
}
