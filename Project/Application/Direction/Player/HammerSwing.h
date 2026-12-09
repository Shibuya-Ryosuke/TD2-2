#pragma once
#include <RyoEngine.h>
#include <memory>
#include "../Showcase/FlatShadow.h"

namespace App
{
	class PlayerArms;

	//足場を壊すアニメーションの間だけ右手に持たせて、床にめり込まないように振るハンマー
	class HammerSwing
	{
	public:
		HammerSwing() = default;
		~HammerSwing() = default;

		HammerSwing(const HammerSwing&) = delete;
		HammerSwing& operator=(const HammerSwing&) = delete;

		//ハンマーを作ってプレイヤーの右手のボーンにつける
		void Initialize(RyoEngine::Model& body);

		void Start(); //振り始めにポンっと出す
		void Hide(); //置き直したときなどにすぐ消す

		//振っている間は大きくした腕の手について動き、終わったらしゅっと消える
		void Update(bool isSwinging, float floorY, const PlayerArms& arms);
		//出ている間だけ描く
		void Draw();
		void CastFlatShadow(const FlatShadow& shadow); //出ているハンマーを、影だけ落とすつぶれた形として描く
		//振り始めてからしゅっと消えるまで出ているか
		bool IsShown() const { return isShown_; }

	private:
		//床にめり込むのを直すために柄の持つ所を中心にangle度起こしたときの右手から見たハンマーの行列
		RyoEngine::Matrix4x4 MakeLocalMatrix(float angle, float scale) const;
		//その行列のときのハンマーの頭のいちばん低い高さ
		float FindLowestHeadY(const RyoEngine::Matrix4x4& local) const;
		//頭が床より下に行かないように起こす度数
		float FindLiftAngle(float floorY) const;

		std::unique_ptr<RyoEngine::Model> model_{}; //ハンマー
		RyoEngine::WorldTransform* hand_ = nullptr; //持ち主はプレイヤーのモデルの右手のボーン
		RyoEngine::WorldTransform heldHand_; //大きくした腕の手の位置に動かした右手で、ハンマーの親
		float handGrow_ = 1.0f; //大きくした腕で手が大きくなった倍率で、ハンマーの大きさはこれで割って元のままにする
		bool isShown_ = false; //出ているか
		float scale_ = 0.0f; //ポンっと出てしゅっと消える大きさの倍率
	};
}
