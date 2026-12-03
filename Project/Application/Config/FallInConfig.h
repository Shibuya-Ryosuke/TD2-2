#pragma once
#include <RyoEngine.h>

//チュートリアルの床が抜けてプレイヤーが雲を抜けて落ち、ゲームシーンの1層目に落ちてくるまでの、2つのシーンで同じにする値
//雲で画面が白くおおわれた瞬間にシーンを切り替えるので、カメラの映し方と落ちる速さをそろえる
namespace App::FallInConfig
{
	inline constexpr float kOrthoSize = 4.6f; //落ちるプレイヤーを追うときに画面の縦の半分に映す長さ
	inline constexpr float kFocusHeight = 0.9f; //プレイヤーの足元から映すまん中までの高さ
	inline constexpr float kGravity = 30.0f; //落ちる重力
	inline constexpr float kMaxFallSpeed = 20.0f; //落ちるいちばん速い速さで、切り替える前後はこの速さ
	inline constexpr float kSpinSpeed = 300.0f; //じたばた落ちながら回る1秒の度

	//雲を抜ける白
	inline constexpr RyoEngine::Vector4 kCloudColor = { 1.0f, 0.96f, 0.99f, 1.0f }; //雲の白で、少しピンク
	inline constexpr float kCoverInTime = 0.35f; //白くおおわれるまでの秒数
	inline constexpr float kCoverOutTime = 0.55f; //白が晴れるまでの秒数

	//チュートリアルの床が抜けてから
	inline constexpr float kTutorialFallTime = 1.1f; //床が抜けてから白くおおわれ始めるまでの秒数

	//ゲームシーンに落ちてくる
	inline constexpr float kGameFallHeight = 18.0f; //着地する所からどれだけ上から落ち始めるか
	inline constexpr float kLandShake = 0.45f; //尻もちで画面が揺れる強さ
	inline constexpr float kLandJiggle = 1.8f; //尻もちで足場が揺れる強さ
	inline constexpr float kSitTime = 0.7f; //尻もちをついている秒数
}
