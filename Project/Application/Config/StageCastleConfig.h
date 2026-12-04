#pragma once
#include <RyoEngine.h>
#include <array>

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
	inline constexpr float kFocusAlpha = 0.2f; //演出で見ている所の手前の壁を透かす濃さ

	//お城の中の旗は最初から隠し、かわりにボスの顔の旗を奥の左右の角に2本立てる。ボスをやっつけたらプレイヤーの顔の旗に変える
	inline constexpr const char* kBossFlagModel = "Model/stageCastle/flag/flagSet.obj"; //棒と玉と布とボスの顔の旗
	inline constexpr const char* kPlayerFlagModel = "Model/stageCastle/flag/flagPlayerSet.obj"; //棒と玉と布とプレイヤーの顔の旗
	inline constexpr const char* kFlagMaterialMark = "Flag"; //お城の中で、名前にこれが入る材質を旗として隠す
	//お城のモデルの中の、もとの旗の棒の根もとで、ここにボスとプレイヤーの旗の棒の根もとをそろえる。読むとXが反対になる
	inline constexpr std::array<RyoEngine::Vector3, 2> kFlagPoles = { { { 1.005f, 13.01f, -53.0f }, { 1.005f, 13.01f, -26.96f } } };
	inline constexpr RyoEngine::Vector3 kBossFlagPole = { -1.76f, 13.82f, -56.41f }; //ボスの旗のモデルの中の、棒の根もと
	inline constexpr RyoEngine::Vector3 kPlayerFlagPole = { 1.005f, 13.01f, -53.0f }; //プレイヤーの旗のモデルの中の、棒の根もと
	inline constexpr float kPlayerFlagScale = 2.0f; //プレイヤーの旗を、ボスの旗と同じ大きさにする倍率
	inline constexpr RyoEngine::Vector3 kFlagFaceSide = { -1.0f, 0.0f, 0.0f }; //お城の中で、旗の顔がついている面が向いている向き
	inline constexpr RyoEngine::Vector3 kFlagClothOffset = { 0.0f, 2.0f, -2.2f }; //棒の根もとから、ボスの旗の布のまん中まで
}
