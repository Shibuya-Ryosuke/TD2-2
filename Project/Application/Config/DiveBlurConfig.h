#pragma once

//ボスが落ちた穴へプレイヤーが飛びこんで落ちる間に、まん中のプレイヤーだけくっきり残して外をぼかすポストエフェクトの値
namespace App::DiveBlurConfig
{
	inline constexpr const char* kShader = "DiveBlur"; //ぼかすポストエフェクトのシェーダー
	inline constexpr float kRise = 0.15f; //飛びこんでからぼけきるまでの秒数
	inline constexpr float kFade = 0.35f; //着地してからぼけが消えるまでの秒数
	inline constexpr float kRadius = 0.03f; //いちばんぼかすときにまわりの色を拾う広さで、画面の縦を1とした長さ
	inline constexpr float kClearRadius = 0.16f; //まん中のくっきり残す丸の半径で、画面の縦を1とした長さ
	inline constexpr float kSoftWidth = 0.22f; //くっきりからぼけきるまでの幅で、画面の縦を1とした長さ
	inline constexpr float kCenterX = 0.5f; //くっきり残す丸の中心の横の位置で、0が左で1が右
	inline constexpr float kCenterY = 0.5f; //くっきり残す丸の中心の縦の位置で、0が上で1が下
}
