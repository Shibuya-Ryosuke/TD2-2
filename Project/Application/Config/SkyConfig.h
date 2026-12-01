#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//ゲームシーンなどの背景の天球と、そのまえに浮かぶ雲
namespace App::SkyConfig
{
	//天球
	inline constexpr const char* kSkyDomeModel = "Model/SkyDome/SkyDome.obj"; //内側から見る天球のモデル
	inline constexpr const char* kSkyDomeShader = "SkyClamp"; //画像を縦にくり返さず上と下の色をのばす天球のシェーダー
	inline constexpr float kSkyDomeGameRadius = 84.0f; //ゲームの正射影のカメラで、床と奥の雲までつつむ天球の半径
	inline constexpr float kSkyDomeGameCenter = 15.5f; //ゲームの正射影のカメラで、カメラから天球の中心までの長さで、半径と足してカメラの遠い面100より手前
	inline constexpr float kSkyDomeDepth = 60.0f; //遠近法のカメラで使う天球の半径で、カメラの遠い面より手前
	inline constexpr float kSkyScrollSpeed = 0.004f; //1秒に雲が横に流れる量で1で1周
	inline constexpr float kSkyTextureFill = 0.97f; //ゲームの正射影のカメラで、画像の上から下までのうち画面の上から下に入れる割合で1より大きいとはしが反対側に回り込む
	inline constexpr float kSkyPerspectiveFill = 0.77f; //タイトルとクリアの遠近法のカメラで、画像の上から下のうち画面の上から下に入れる割合

	//背景の雲で、空と一緒にカメラについてきて画面の同じ所に浮かび、横に長い面をいつもカメラに向ける
	inline constexpr const char* kCloudModel = "Model/cloud/cloud.obj"; //雲のモデル
	inline constexpr const char* kCloudShader = "CloudSoft"; //上がまっ白で下と奥に空の色の影がうつる雲のシェーダー
	inline constexpr float kCloudFaceYawDeg = -90.0f; //モデルの横に長い面をカメラに向けるために回す度数
	inline constexpr float kCloudBobHeight = 0.01f; //ふわふわ上下する幅で、画面の縦の半分を1とした割合
	inline constexpr float kCloudBobSpeed = 0.6f; //ふわふわの速さ
	inline constexpr float kCloudSwayWidth = 0.015f; //横にゆっくり流れる幅で、画面の横の半分を1とした割合
	inline constexpr float kCloudSwaySpeed = 0.1f; //横に流れる速さ
	inline constexpr float kCloudTurnDeg = 6.0f; //向きをゆっくりゆらす度数で、立体に見せる
	inline constexpr float kCloudTurnSpeed = 0.3f; //向きをゆらす速さ

	//奥行きの段で、奥ほど小さく、空の色になじませる
	struct CloudLayer
	{
		float depth; //カメラからの奥行きで、ステージより奥、カメラの遠い面100より手前
		float haze; //空の色になじむ割合で、0でまっ白と影のまま
	};
	inline constexpr std::array<CloudLayer, 3> kCloudLayers = { {
		{ 78.0f, 0.0f },
		{ 84.0f, 0.3f },
		{ 90.0f, 0.55f },
	} };

	//雲1つの置き方
	struct CloudSpot
	{
		float screenX; //画面の横の位置で、左はし-1から右はし1
		float screenY; //画面の縦の位置で、下はし-1から上はし1
		float size; //画面の縦の半分に映す長さに対する大きさ
		int32_t layer; //奥行きの段で、0がいちばん手前
		float depth; //段の中で奥へずらす長さで、かたまりの中の重なりの順番を決める
		float phase; //ふわふわと横の流れとゆれのずらし
	};
	//3つか4つの雲を重ねたかたまりを、画面の下とはしと上と奥に置いて、画面の外へはみ出させる
	inline constexpr std::array<CloudSpot, 44> kCloudSpots = { {
		{ -0.97f, -0.90f, 0.220f, 0, 0.0f, 0.0f },
		{ -0.77f, -0.88f, 0.187f, 0, 0.8f, 1.4f },
		{ -0.87f, -0.75f, 0.198f, 0, 1.6f, 2.7f },
		{ -0.67f, -0.81f, 0.154f, 0, 2.4f, 4.1f },
		{ 0.75f, -0.94f, 0.230f, 0, 0.0f, 5.5f },
		{ 0.95f, -0.92f, 0.196f, 0, 0.8f, 0.6f },
		{ 0.85f, -0.79f, 0.207f, 0, 1.6f, 1.9f },
		{ 1.06f, -0.84f, 0.161f, 0, 2.4f, 3.3f },
		{ -1.11f, 0.07f, 0.190f, 0, 0.0f, 4.7f },
		{ -0.94f, 0.08f, 0.162f, 0, 0.8f, 6.1f },
		{ -1.03f, 0.19f, 0.171f, 0, 1.6f, 1.1f },
		{ -0.86f, 0.15f, 0.133f, 0, 2.4f, 2.5f },
		{ 0.93f, 0.19f, 0.190f, 0, 0.0f, 3.9f },
		{ 1.10f, 0.20f, 0.162f, 0, 0.8f, 5.3f },
		{ 1.01f, 0.31f, 0.171f, 0, 1.6f, 0.3f },
		{ 1.18f, 0.27f, 0.133f, 0, 2.4f, 1.7f },
		{ -0.73f, 0.78f, 0.150f, 1, 0.0f, 3.1f },
		{ -0.60f, 0.79f, 0.128f, 1, 0.8f, 4.5f },
		{ -0.67f, 0.87f, 0.135f, 1, 1.6f, 5.8f },
		{ -0.53f, 0.84f, 0.105f, 1, 2.4f, 0.9f },
		{ 0.59f, 0.82f, 0.150f, 1, 0.0f, 2.3f },
		{ 0.72f, 0.83f, 0.128f, 1, 0.8f, 3.7f },
		{ 0.65f, 0.91f, 0.135f, 1, 1.6f, 5.0f },
		{ 0.79f, 0.88f, 0.105f, 1, 2.4f, 0.1f },
		{ -0.06f, -1.05f, 0.170f, 1, 0.0f, 1.5f },
		{ 0.09f, -1.03f, 0.145f, 1, 0.8f, 2.8f },
		{ 0.01f, -0.94f, 0.153f, 1, 1.6f, 4.2f },
		{ 0.16f, -0.98f, 0.119f, 1, 2.4f, 5.6f },
		{ -0.51f, -0.64f, 0.130f, 1, 0.0f, 0.7f },
		{ -0.40f, -0.63f, 0.111f, 1, 0.8f, 2.1f },
		{ -0.46f, -0.56f, 0.117f, 1, 1.6f, 3.4f },
		{ -0.34f, -0.59f, 0.091f, 1, 2.4f, 4.8f },
		{ -0.01f, 0.95f, 0.110f, 2, 0.0f, 6.2f },
		{ 0.08f, 0.96f, 0.093f, 2, 0.8f, 1.2f },
		{ 0.04f, 1.02f, 0.099f, 2, 1.6f, 2.6f },
		{ 0.38f, 0.57f, 0.090f, 2, 0.0f, 4.0f },
		{ 0.46f, 0.57f, 0.076f, 2, 0.8f, 5.4f },
		{ 0.42f, 0.62f, 0.081f, 2, 1.6f, 0.5f },
		{ -0.40f, 0.51f, 0.090f, 2, 0.0f, 1.8f },
		{ -0.32f, 0.51f, 0.076f, 2, 0.8f, 3.2f },
		{ -0.36f, 0.56f, 0.081f, 2, 1.6f, 4.6f },
		{ 0.57f, -0.52f, 0.100f, 2, 0.0f, 5.9f },
		{ 0.66f, -0.51f, 0.085f, 2, 0.8f, 1.0f },
		{ 0.62f, -0.45f, 0.090f, 2, 1.6f, 2.4f },
	} };

	//タイトルとゲームオーバーで足元に並べる雲の島
	inline constexpr float kIslandCloudTop = 1.45f; //雲のモデルの原点からいちばん上の面までの高さ
	inline constexpr float kIslandBobHeight = 0.03f; //雲の島の1つずつがふわふわ上下する幅
	inline constexpr float kIslandBobSpeed = 0.8f; //雲の島のふわふわの1秒のラジアン

	//雲の島の雲1つの置き方
	struct IslandCloud
	{
		RyoEngine::Vector3 top; //雲のいちばん上の面のまん中のワールドの位置
		float size; //雲の大きさの倍率
		float turnDeg; //向きを少しずつ変えて同じ形に見せない度数
		float phase; //ふわふわのずらし
	};
}
