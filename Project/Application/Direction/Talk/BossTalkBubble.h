#pragma once
#include <RyoEngine.h>
#include "../../UI/UiSprite.h"
#include "TalkTail.h"

namespace App
{
	//戦っている間、ボスの頭の上へ時々出すとげとげのふきだし。文字は今は「ゆるさないぞ！！」だけ
	//待つ秒数が過ぎたらドン！と出てガタガタ揺れ、しばらく出したらしゅっと消えて、また待つ
	class BossTalkBubble
	{
	public:
		//ふきだしの絵を読み、秒数や大きさをParamEditorに出す
		void Initialize();
		//すぐに消して、待つところからやり直す
		void HideNow();
		//1フレーム進めて、ボスの足元bossFeetから頭の位置を画面に映し、そこへ付いていく。isActiveでない間は出さず、出ていたら消し始める
		void Update(float deltaTime, bool isActive, const RyoEngine::Camera& camera, const RyoEngine::Vector3& bossFeet);
		void Draw();

	private:
		//今のふきだし
		enum class State
		{
			Wait, //出していなくて、次に出すまで待っている
			Open, //ドン！と出ている途中
			Show, //出している
			Close, //しゅっと消えている途中
		};

		void SetState(State state); //ふきだしを変える
		float GetScale() const; //今の大きさの倍率
		float GetAlpha() const; //今の濃さ
		RyoEngine::Vector2 GetShake() const; //出た瞬間のガタガタ
		static RyoEngine::Vector2 ToScreen(const RyoEngine::Camera& camera, const RyoEngine::Vector3& world); //3Dの位置を画面のピクセルの位置へ変える

		UiSprite base_; //ふきだし
		UiSprite line_; //セリフ
		RyoEngine::Vector2 headScreen_{}; //ボスの頭の画面の位置
		bool isPlaced_ = false; //頭の画面の位置を一度でも決めたか
		TalkTail tail_; //ふきだしからボスへ並べる丸
		State state_ = State::Wait;
		float timer_ = 0.0f; //今のふきだしに入ってからの秒数

		//ParamEditorでずらす値
		float waitTime_ = 6.0f; //消えてから次に出すまでの秒数
		float showTime_ = 2.5f; //出しておく秒数
		float openTime_ = 0.14f; //ドン！と縮みきるまでの秒数
		float closeTime_ = 0.15f; //しゅっと消えるまでの秒数
		float scale_ = 0.5f; //ふきだしの大きさ
		float headHeight_ = 6.3f; //ボスの足元から頭までの高さ
		RyoEngine::Vector2 offset_ = { 0.0f, -120.0f }; //ボスの頭の画面の位置から、ふきだしのまん中をずらすピクセル
		RyoEngine::Vector2 lineOffset_{}; //ふきだしの中でセリフをずらすピクセル
		float lineScale_ = 1.0f; //ふきだしの大きさに対するセリフの大きさの倍率
	};
}
