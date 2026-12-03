#pragma once
#include <RyoEngine.h>

//ゲームの各層の床に、柵のようにぴったりはめるお城の値
//モデルの中の長さは、読みこむときにXが反転したあと、Yで-90度回して大きい門と時計塔を奥へ向けたときのもの
namespace App::StageCastleConfig
{
	inline constexpr const char* kModel = "Model/stageCastle/stageCastle.obj"; //床のまわりをかこむお城
	inline constexpr const char* kShader = "StageCastle"; //下の層の上を切ったり、手前の壁を透かしたりするシェーダー
	inline constexpr float kYawDeg = -90.0f; //大きい門と時計塔を奥へ向ける度数

	//回したあとのモデルの中で、床がはまる内側
	inline constexpr float kInnerLeft = 27.46f; //左の壁の内側のX
	inline constexpr float kInnerRight = 52.54f; //右の壁の内側のX
	inline constexpr float kInnerNear = -25.54f; //手前の壁の内側のZ
	inline constexpr float kInnerFar = -2.4f; //奥のお城の正面のふちのZで、土台がないのでお城のすぐ前まで床を広げる
	inline constexpr float kFloorTop = 1.1f; //まわりの壁の下の高さで、ここを床の上の面にそろえる

	//下の層のお城は、今の層の床にかからないように上を切る
	inline constexpr float kBelowClipMargin = 0.6f; //今の層の床の上の面から、下の層のお城を切る所までの深さ

	//カメラに近い手前と右の壁の近くにプレイヤーかボスがいるときは、その壁を透かす
	inline constexpr float kNearRange = 3.0f; //手前か右の床のふちからこの長さまでにいたら透かす
	inline constexpr float kNearWallDepth = 1.2f; //手前と右の床のふちからさらに外で、透かす壁の厚み
	inline constexpr float kNearAlpha = 0.35f; //透かしたときの濃さ
	inline constexpr float kNearFadeSpeed = 8.0f; //透かしたり戻したりする速さ
}
