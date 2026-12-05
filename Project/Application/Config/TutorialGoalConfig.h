#pragma once
#include <RyoEngine.h>

//チュートリアルで動かせる間に画面の上に出す「ゆかをハンマーでたたこう」の画像と動きの最初の値。値はParamEditorで調整できる
namespace App::TutorialGoalConfig
{
	inline constexpr const char* kTexture = "Resources/ApplicationResources/UI/InGame/tutorial_yukatatake.png"; //ゆかをハンマーでたたこうの絵
	inline constexpr RyoEngine::Vector2 kPosition = { 960.0f, 105.0f }; //画面の左上から見た絵のまん中の位置
	inline constexpr RyoEngine::Vector2 kScale = { 1.0f, 1.0f }; //画像の大きさに掛ける倍率

	//出てくるときと引っこむとき
	inline constexpr float kShowTime = 0.45f; //上からぽよんと出てくる秒数
	inline constexpr float kShowDrop = 160.0f; //出てくるときに上から下りてくるピクセル
	inline constexpr float kPopOvershoot = 1.7f; //ぽよんと行きすぎる強さ
	inline constexpr float kHideTime = 0.3f; //上へひゅっと引っこむ秒数
	inline constexpr float kHideRise = 200.0f; //引っこむときに上がるピクセル

	//出ている間のふわふわ
	inline constexpr float kFloatHeight = 6.0f; //上下にふわふわする長さのピクセル
	inline constexpr float kFloatSpeed = 0.45f; //1秒にふわふわする回数

	//足場を壊すたびのぷるん
	inline constexpr float kJellyTime = 0.5f; //ぷるんが収まるまでの秒数
	inline constexpr float kJellyAmount = 0.12f; //ぷるんで横に伸びて縦に縮む割合
	inline constexpr float kJellyWave = 24.0f; //ぷるんぷるんの速さ
	inline constexpr float kJellyFade = 7.0f; //ぷるんぷるんが収まる速さ
}
