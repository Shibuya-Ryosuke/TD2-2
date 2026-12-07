#pragma once
#include <RyoEngine.h>
#include <memory>
#include "CastleFlags.h"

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
		//ボスの顔の旗をプレイヤーの顔の旗にするか。spinDeg度だけ棒のまわりに回して、scaleの大きさにする
		void SetFlags(bool isPlayer, float spinDeg, float scale) { flags_.Set(isPlayer, spinDeg, scale); }
		void SetFocus(bool isFocused, const RyoEngine::Vector3& focus) { isFocused_ = isFocused; focus_ = focus; } //演出で見ている所で、カメラからそこまでの間の壁を透かす
		RyoEngine::Vector3 GetFlagPosition(size_t index) const { return flags_.GetClothPosition(*model_, index); } //index本目の旗の布のまん中
		RyoEngine::Vector3 GetFlagFace(size_t index) const { return flags_.GetClothFace(*model_, index); } //index本目の旗の顔の面の水平の向き
		void Draw();

	private:
		std::unique_ptr<RyoEngine::Model> model_{}; //不透明で描くお城で、透かす手前の壁は描かない
		std::unique_ptr<RyoEngine::Model> nearModel_{}; //同じお城を半透明にして、透かす手前の壁だけをうすく描く
		bool isNearShown_ = false; //透かす手前の壁を描くか
		bool isPlaced_ = false; //床にはめていて見えるか
		CastleFlags flags_; //奥の左右の角の旗
		bool isFocused_ = false; //演出で見ている所があるか
		RyoEngine::Vector3 focus_{}; //演出で見ている所
	};
}
