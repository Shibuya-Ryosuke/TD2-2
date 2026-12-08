#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//タイトルの入城とクリアの空に浮かぶ積み木のお城と、まとわせる雲の数値
namespace App::CastleConfig
{
	//お城のモデル
	inline constexpr const char* kModel = "Model/castle/castle.obj"; //積み木のお城のモデル
	inline constexpr RyoEngine::Vector3 kPivot = { -0.51f, 0.0f, -40.0f }; //読みこむときにXが反転したあとの、モデルの中の土台の底のまん中
	inline constexpr float kHeight = 22.5f; //モデルの中の土台の底からいちばん上までの高さ
	inline constexpr std::array<RyoEngine::Vector3, 2> kFlagPoles = { { { 13.775f, 13.68f, -53.78f }, { 13.775f, 13.68f, -27.75f } } }; //読みこむときにXが反転したあとの、モデルの中の2本の旗の棒の根もと

	//シーンごとのお城の置き方
	struct Placement
	{
		RyoEngine::Vector3 position; //土台の底のまん中のワールドの位置
		float scale; //お城と雲の大きさの倍率
		float yawDeg; //-90で正面がカメラのいる手前を向く度数
	};

	//ふわふわ
	inline constexpr float kBobHeight = 0.25f; //お城と雲がふわふわ上下する幅
	inline constexpr float kBobSpeed = 0.7f; //ふわふわの1秒のラジアン

	//お城の下の雲
	inline constexpr float kCloudHaze = 0.3f; //遠くの雲を空の色になじませる割合
	inline constexpr float kCloudBobHeight = 0.35f; //雲ごとにずらしてふわふわする幅で、お城のモデルの長さ
	inline constexpr float kCloudBobSpeed = 0.9f; //雲のふわふわの1秒のラジアン
	inline constexpr float kCloudYawDeg = -90.0f; //雲のモデルの横に長い面をカメラへ向ける度数

	//お城の下にまとわせる雲の1つで、長さはお城のモデルの長さ
	struct CastleCloud
	{
		RyoEngine::Vector3 offset; //土台の底からの位置で、マイナスのZが手前
		float size; //雲の大きさの倍率
		float turnDeg; //向きを少しずつ変えて同じ形に見せない度数
		float phase; //ふわふわのずらし
	};
	//最後の2つは、正面の左右のはしにある積み木の飾りが雲の上につき出ないようにおおう雲
	inline constexpr std::array<CastleCloud, 7> kClouds = { {
		{ { -8.8f, 0.0f, -4.4f }, 3.4f, 5.0f, 0.0f },
		{ { 8.2f, -0.6f, -5.3f }, 3.1f, -8.0f, 1.3f },
		{ { 0.6f, -2.6f, -8.8f }, 4.1f, 0.0f, 2.6f },
		{ { -14.7f, -2.1f, 2.9f }, 2.6f, 10.0f, 3.9f },
		{ { 14.7f, -1.5f, 2.9f }, 2.4f, -5.0f, 5.2f },
		{ { -11.6f, 0.2f, -2.4f }, 2.4f, 12.0f, 0.7f },
		{ { 11.6f, 0.0f, -2.4f }, 2.3f, -10.0f, 2.0f } } };

	//タイトルの入城で、正面のまん中をあけて門までの道を見せる雲
	inline constexpr std::array<CastleCloud, 6> kGateClouds = { {
		{ { -9.4f, 0.0f, -4.6f }, 3.4f, 5.0f, 0.0f },
		{ { 9.0f, -0.4f, -5.0f }, 3.1f, -8.0f, 1.3f },
		{ { -14.7f, -2.1f, 2.9f }, 2.6f, 10.0f, 3.9f },
		{ { 14.7f, -1.5f, 2.9f }, 2.4f, -5.0f, 5.2f },
		{ { -11.6f, 0.2f, -2.4f }, 2.4f, 12.0f, 0.7f },
		{ { 11.6f, 0.0f, -2.4f }, 2.3f, -10.0f, 2.0f } } };

	//クリアでお城が消えたあと
	inline constexpr float kCloudScatterSpeed = 6.0f; //お城が消えたあとに雲が外へ流れる速さで、お城のモデルの長さ
}
