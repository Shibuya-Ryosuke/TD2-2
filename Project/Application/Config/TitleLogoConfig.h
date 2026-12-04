#pragma once
#include <RyoEngine.h>

//タイトル画面のロゴの画像と、最初の位置と、ふわふわとぴょこんの動きの最初の値。値はParamEditorで調整できる
namespace App::TitleLogoConfig
{
	inline constexpr const char* kTexture = "Resources/ApplicationResources/UI/Title/titlelogo.png"; //ロゴの画像
	inline constexpr RyoEngine::Vector2 kPosition = { 590.0f, 270.0f }; //画面の左上のロゴのまん中の位置
	inline constexpr RyoEngine::Vector2 kScale = { 1.4f, 1.4f }; //画像の大きさに掛ける倍率

	//何もしていないときのふわふわ
	inline constexpr float kFloatHeight = 10.0f; //上下にふわふわする長さのピクセル
	inline constexpr float kFloatSpeed = 0.5f; //1秒にふわふわする回数
	inline constexpr float kSwayAngle = 0.025f; //左右にゆらゆら傾くラジアン
	inline constexpr float kSwaySpeed = 0.33f; //1秒にゆらゆらする回数

	//ときどき、ぴょこんと跳ねてぷるんとする
	inline constexpr float kHopInterval = 3.5f; //ぴょこんの間の秒数
	inline constexpr float kHopTime = 0.35f; //跳ねて戻るまでの秒数
	inline constexpr float kHopHeight = 28.0f; //跳ねる高さのピクセル
	inline constexpr float kHopSquash = 0.12f; //跳ねる前と着いたときにつぶれる割合
	inline constexpr float kJellyFade = 6.0f; //着いたあとのぷるんぷるんが収まる速さ
	inline constexpr float kJellyWave = 20.0f; //ぷるんぷるんの速さ
}
