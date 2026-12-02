#pragma once
#include <RyoEngine.h>

namespace App
{
	//ポーズの文字の横のプレイヤーのアイコンを、顔と左右のツインテールの3枚で動かす
	//ツインテールがゆらゆらして、ときどきぴょこっと跳ね、ポーズを開き直してもカーソルを動かしても止めずにずっと続ける
	class PauseIcon
	{
	public:
		void Initialize(); //3枚の画像を読み込む
		void Update(float deltaTime); //動きを進めて3枚の位置と回転を決める
		void Draw(); //ツインテールを顔の後ろに描く

	private:
		//1枚の画像と、重ねた絵の中での置き方
		struct Part
		{
			RyoEngine::Sprite sprite; //画像
			RyoEngine::Vector2 corner{}; //重ねた絵の中での画像の左上
			RyoEngine::Vector2 pivot{}; //画像の中で回す軸
		};

		//ゆらゆらとぴょこっとを足した、今の動き
		struct Motion
		{
			float leftTwin = 0.0f; //左のツインテールの度
			float rightTwin = 0.0f; //右のツインテールの度
			float head = 0.0f; //首をかしげる度
			float lift = 0.0f; //浮く高さのピクセル
			float squash = 0.0f; //縦につぶれる割合
		};

		Motion MakeMotion() const; //今の秒数から動きを作る
		//partを、頭の軸のまわりにheadだけ回し、自分の軸のまわりにturnだけ回して画面に置く
		void Place(Part& part, float turn, const Motion& motion, const RyoEngine::Vector2& headPivot);

		Part face_; //顔
		Part leftTwin_; //左のツインテール
		Part rightTwin_; //右のツインテール
		float timer_ = 0.0f; //動き始めてからの秒数
	};
}
