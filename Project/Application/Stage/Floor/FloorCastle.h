#pragma once
#include <RyoEngine.h>
#include <memory>

namespace App
{
	class Floor;

	//ゲームの1つの層の床に、柵のようにぴったりはまるお城
	//大きい門と時計塔を奥に向けて、床の大きさに合わせて縮め、床の暗さと透け方に合わせる
	class FloorCastle
	{
	public:
		FloorCastle() = default;
		~FloorCastle() = default;

		//モデルを持つのでコピーとムーブを禁止する
		FloorCastle(const FloorCastle&) = delete;
		FloorCastle& operator=(const FloorCastle&) = delete;
		FloorCastle(FloorCastle&&) = delete;
		FloorCastle& operator=(FloorCastle&&) = delete;

		void Initialize(); //お城のモデルを作る
		//floorにぴったりはめる。clipTopより上は描かず、nearAlphaの濃さでカメラに近い手前と右の壁を透かす
		void Place(const Floor& floor, float clipTop, float nearAlpha);
		void Hide() { isPlaced_ = false; } //床がないので描かない
		void Draw();

	private:
		std::unique_ptr<RyoEngine::Model> model_{};
		bool isPlaced_ = false; //床にはめていて見えるか
	};
}
