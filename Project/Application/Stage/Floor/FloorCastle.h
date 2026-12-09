#pragma once
#include <RyoEngine.h>
#include <memory>
#include "CastleFlags.h"

namespace App
{
	class Floor;

	//ゲームの1つの層の床に、柵のようにぴったりはまるお城か、お城のない柵だけ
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

		void Initialize(); //お城と柵だけのモデルを作る
		void SetFenceOnly(bool isFenceOnly) { isFenceOnly_ = isFenceOnly; } //お城のない柵だけにするか。柵だけのときは旗も出さない
		void SetBuild(float build) { build_ = build; } //お城が床から積み上がった割合で、1で積み上がりきり
		//floorにぴったりはめる。clipTopより上は描かず、nearAlphaの濃さでカメラに近い手前と右の壁を透かす
		void Place(const Floor& floor, float clipTop, float nearAlpha);
		void Hide() { isPlaced_ = false; } //床がないので描かない
		//ボスの顔の旗をプレイヤーの顔の旗にするか。spinDeg度だけ棒のまわりに回して、scaleの大きさにする
		void SetFlags(bool isPlayer, float spinDeg, float scale) { flags_.Set(isPlayer, spinDeg, scale); }
		void SetFocus(bool isFocused, const RyoEngine::Vector3& focus) { isFocused_ = isFocused; focus_ = focus; } //演出で見ている所で、カメラからそこまでの間の壁を透かす
		RyoEngine::Vector3 GetFlagPosition(size_t index) const { return flags_.GetClothPosition(*model_, index); } //index本目の旗の布のまん中
		RyoEngine::Vector3 GetFlagFace(size_t index) const { return flags_.GetClothFace(*model_, index); } //index本目の旗の顔の面の水平の向き
		//pointを中心にhalfSizeの広さのものが、床の外のまわりの壁か柵に重なっているか
		bool Overlaps(const RyoEngine::Vector3& point, float halfSize) const;
		void Draw();

	private:
		std::unique_ptr<RyoEngine::Model> model_{}; //不透明で描くお城で、透かす手前の壁は描かない
		std::unique_ptr<RyoEngine::Model> nearModel_{}; //同じお城を半透明にして、透かす手前の壁だけをうすく描く
		std::unique_ptr<RyoEngine::Model> fenceModel_{}; //柵だけのモデルで、お城と同じように描く
		std::unique_ptr<RyoEngine::Model> fenceNearModel_{}; //柵だけのモデルの、透かす手前の壁を描く方
		bool isFenceOnly_ = false; //お城のない柵だけにするか
		float build_ = 1.0f; //お城が床から積み上がった割合
		bool isNearShown_ = false; //透かす手前の壁を描くか
		bool isPlaced_ = false; //床にはめていて見えるか
		CastleFlags flags_; //奥の左右の角の旗
		bool isFocused_ = false; //演出で見ている所があるか
		RyoEngine::Vector3 focus_{}; //演出で見ている所
		RyoEngine::Vector3 innerMin_{}; //床の内がわの、いちばん小さいXとZ
		RyoEngine::Vector3 innerMax_{}; //床の内がわの、いちばん大きいXとZ
		RyoEngine::Vector3 outerMin_{}; //まわりの壁か柵の外がわの、いちばん小さいXとYとZ
		RyoEngine::Vector3 outerMax_{}; //まわりの壁か柵の外がわの、いちばん大きいXとYとZ
	};
}
