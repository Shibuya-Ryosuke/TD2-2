#pragma once
#include <RyoEngine.h>

//6つのパーツに分けたボスの、モデルと関節の位置と大きさ
namespace App::BossRigConfig
{
	inline constexpr const char* kBody = "Model/boss/Body/bossBody.obj"; //胴体
	inline constexpr const char* kHead = "Model/boss/Head/bossHead.obj"; //頭
	inline constexpr const char* kLeftArm = "Model/boss/LeftArm/bossLeftArm.obj"; //左腕
	inline constexpr const char* kRightArm = "Model/boss/RightArm/bossRightArm.obj"; //右腕
	inline constexpr const char* kLeftFeet = "Model/boss/LeftFeet/bossLeftFeet.obj"; //左足
	inline constexpr const char* kRightFeet = "Model/boss/RightFeet/bossRightFeet.obj"; //右足

	inline constexpr float kScale = 1.5f; //高さ4のパーツを高さ6のボスに合わせる倍率
	inline constexpr RyoEngine::Vector3 kFlashColor = { 1.0f, 0.92f, 0.96f }; //白く光るときの色

	//関節の位置で、読みこむときにXが反転したあとのパーツのモデルの中の位置
	inline constexpr RyoEngine::Vector3 kPelvisPivot = { 0.0f, 1.14f, 0.0f }; //胴体の下で、上半身はここを中心に傾く
	inline constexpr RyoEngine::Vector3 kNeckPivot = { 0.0f, 2.46f, 0.0f }; //首
	inline constexpr RyoEngine::Vector3 kLeftShoulderPivot = { -0.72f, 2.25f, 0.0f }; //左の肩
	inline constexpr RyoEngine::Vector3 kRightShoulderPivot = { 0.72f, 2.25f, 0.0f }; //右の肩
	inline constexpr RyoEngine::Vector3 kLeftHipPivot = { -0.39f, 1.15f, 0.05f }; //左の足のつけ根
	inline constexpr RyoEngine::Vector3 kRightHipPivot = { 0.39f, 1.15f, 0.05f }; //右の足のつけ根

	//左の足のモデルを囲む箱で、右の足はXを反対にする。足が床にうまらないように一番低い所を調べるのに使う
	inline constexpr RyoEngine::Vector3 kLeftLegMin = { -0.715f, 0.01f, -0.235f };
	inline constexpr RyoEngine::Vector3 kLeftLegMax = { -0.065f, 1.24f, 0.515f };
}
