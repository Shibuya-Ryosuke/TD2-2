#pragma once
#include <RyoEngine.h>
#include <array>

//ゲームの各層の床に、柵のようにぴったりはめるお城の値
//モデルの中の長さは、読みこむときにXが反転したあと、Yで-90度回して大きい門と時計塔を奥へ向けたときのもの
namespace App::StageCastleConfig
{
	inline constexpr const char* kModel = "Model/stageCastle/stageCastle.obj"; //床のまわりをかこむお城
	inline constexpr const char* kFenceModel = "Model/stageCastle/stageCastleFenceOnly.obj"; //お城と同じ置き方で、まわりの柵だけのモデル
	inline constexpr float kBuildTime = 1.2f; //ボスを倒す層の柵がお城になるとき、床から屋根まで積み上がる秒数
	inline constexpr float kModelTop = 16.41f; //お城のモデルのいちばん上の高さ
	inline constexpr float kBuildMark = 30000.0f; //積み上げている間に描く高さへ足す印で、シェーダーと同じ値
	inline constexpr const char* kShader = "StageCastle"; //下の層の上を切り、透かす手前の壁は描かない不透明のシェーダー
	inline constexpr const char* kNearShader = "StageCastleNear"; //透かす手前の壁だけを半透明でうすく描くシェーダー
	inline constexpr float kYawDeg = -90.0f; //大きい門と時計塔を奥へ向ける度数

	//回したあとのモデルの中で、床がはまる内側
	inline constexpr float kInnerLeft = 27.46f; //左の壁の内側のX
	inline constexpr float kInnerRight = 52.54f; //右の壁の内側のX
	inline constexpr float kInnerNear = -25.54f; //手前の壁の内側のZ
	inline constexpr float kInnerFar = -2.4f; //奥のお城の正面のふちのZで、土台がないのでお城のすぐ前まで床を広げる
	inline constexpr float kFenceInnerFar = -1.12f; //柵だけのモデルの、奥の柵の内側のZ
	inline constexpr float kFloorTop = 1.1f; //まわりの壁の下の高さで、ここを床の上の面にそろえる

	//回したあとのモデルの中で、まわりの壁のいちばん外がわと上下で、槍やミサイルが柵に重なったかを見る箱に使う
	inline constexpr float kOuterLeft = 25.62f; //お城の左の壁の外のX
	inline constexpr float kOuterRight = 55.13f; //お城の右の壁の外のX
	inline constexpr float kOuterNear = -27.41f; //お城の手前の壁の外のZ
	inline constexpr float kOuterFar = 2.5f; //お城の奥の外のZ
	inline constexpr float kOuterBottom = 0.65f; //お城のいちばん下の高さ
	inline constexpr float kFenceOuterLeft = 25.6f; //柵だけのモデルの左の柵の外のX
	inline constexpr float kFenceOuterRight = 54.58f; //柵だけのモデルの右の柵の外のX
	inline constexpr float kFenceOuterFar = 0.77f; //柵だけのモデルの奥の柵の外のZ
	inline constexpr float kFenceTop = 4.84f; //柵だけのモデルのいちばん上の高さ

	//下の層のお城は、今の層の床にかからないように上を切る
	inline constexpr float kBelowClipMargin = 0.6f; //今の層の床の上の面から、下の層のお城を切る所までの深さ

	//カメラに近い手前と右の壁は、いちばん手前の列の床や穴が見えるように、いつも透かす
	//ここからの3つは、回したあとのモデルの中の長さ
	inline constexpr float kNearOverhang = 1.0f; //手前と右の壁の家の屋根が床の上へはみ出す分も透かすように、壁の内側から床の方へ広げる長さ
	inline constexpr float kFrontNearStart = 29.9f; //手前の壁はこのXより右だけ透かし、左はしの家は透かさない
	inline constexpr float kRightNearEnd = -3.15f; //右の壁はこのZより手前だけ透かし、奥の塔と家は透かさない
	inline constexpr float kNearAlpha = 0.35f; //透かしたときの濃さ
	inline constexpr float kNearFadeSpeed = 8.0f; //層が始まったときに透かしていく速さ
	inline constexpr float kFocusAlpha = 0.2f; //演出で見ている所の手前の壁を透かす濃さ

	//お城の中の旗は最初から隠し、かわりにボスの顔の旗を奥の左右の角に2本立てる。ボスをやっつけたらプレイヤーの顔の旗に変える
	inline constexpr const char* kBossFlagModel = "Model/stageCastle/flag/flagSet.obj"; //棒と玉と布とボスの顔の旗
	inline constexpr const char* kPlayerFlagModel = "Model/stageCastle/flag/flagPlayerSet.obj"; //棒と玉と布とプレイヤーの顔の旗
	inline constexpr const char* kFlagMaterialMark = "Flag"; //お城の中で、名前にこれが入る材質を旗として隠す
	inline constexpr const char* kHiddenShader = "HiddenMesh"; //隠す旗のメッシュに付けて、何も描かないようにするシェーダー
	//お城のモデルの中の、もとの旗の棒の根もとで、ここにボスとプレイヤーの旗の棒の根もとをそろえる。読むとXが反対になる
	inline constexpr std::array<RyoEngine::Vector3, 2> kFlagPoles = { { { 1.005f, 13.01f, -53.0f }, { 1.005f, 13.01f, -26.96f } } };
	inline constexpr RyoEngine::Vector3 kBossFlagPole = { -1.76f, 13.82f, -56.41f }; //ボスの旗のモデルの中の、棒の根もと
	inline constexpr RyoEngine::Vector3 kPlayerFlagPole = { 1.005f, 13.01f, -53.0f }; //プレイヤーの旗のモデルの中の、棒の根もと
	inline constexpr float kPlayerFlagScale = 2.0f; //プレイヤーの旗を、ボスの旗と同じ大きさにする倍率
	inline constexpr RyoEngine::Vector3 kFlagFaceSide = { -1.0f, 0.0f, 0.0f }; //お城の中で、旗の顔がついている面が向いている向き
	inline constexpr RyoEngine::Vector3 kFlagClothOffset = { 0.0f, 2.0f, -2.2f }; //棒の根もとから、ボスの旗の布のまん中まで
}
