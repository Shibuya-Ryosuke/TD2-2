#pragma once
#include <RyoEngine.h>
#include <array>

//頭と体と両腕と両足に分けたプレイヤーのモデルをコードで動かすときの数値
namespace App::RigConfig
{
	//分けたパーツのモデル
	inline constexpr const char* kHeadModel = "Model/player/Head/playerHead.obj";
	inline constexpr const char* kBodyModel = "Model/player/Body/Body.obj";
	inline constexpr const char* kLeftArmModel = "Model/player/LeftArm/playerLeftArm.obj";
	inline constexpr const char* kRightArmModel = "Model/player/RightArm/playerRightArm.obj";
	inline constexpr const char* kLeftLegModel = "Model/player/LeftFeet/playerLeftFeet.obj";
	inline constexpr const char* kRightLegModel = "Model/player/RightFeet/playerRightFeet.obj";

	//読みこんだあとに面の向きを直す、Body.objの服とリボンのマテリアルの名前
	inline constexpr std::array<const char*, 2> kFlippedBodyMaterials = { { "マテリアル.003", "マテリアル.007" } };

	//関節の位置で、読みこむときにXが反転したあとのモデルの中の位置
	inline constexpr RyoEngine::Vector3 kTiltPivot = { -0.09f, 1.20f, -0.05f }; //体全体を後ろへ倒すときの中心
	inline constexpr RyoEngine::Vector3 kWaistPivot = { -0.09f, 1.28f, -0.05f }; //腰で、上半身は足のつけ根と同じ高さを中心に傾く
	inline constexpr RyoEngine::Vector3 kNeckPivot = { -0.10f, 2.40f, -0.03f }; //首
	inline constexpr RyoEngine::Vector3 kLeftShoulderPivot = { -0.13f, 2.00f, -0.57f }; //左の肩で、腕のつけ根のまん中
	inline constexpr RyoEngine::Vector3 kRightShoulderPivot = { -0.11f, 2.02f, 0.47f }; //右の肩で、腕のつけ根のまん中
	inline constexpr RyoEngine::Vector3 kLeftHipPivot = { -0.02f, 1.28f, -0.34f }; //左の足のつけ根で、足のいちばん上のまん中
	inline constexpr RyoEngine::Vector3 kRightHipPivot = { -0.02f, 1.28f, 0.24f }; //右の足のつけ根で、足のいちばん上のまん中
	inline constexpr RyoEngine::Vector3 kLeftHand = { -0.12f, 1.37f, -1.19f }; //左手の先
	inline constexpr RyoEngine::Vector3 kRightHand = { 0.03f, 1.26f, 1.11f }; //右手の先
}
