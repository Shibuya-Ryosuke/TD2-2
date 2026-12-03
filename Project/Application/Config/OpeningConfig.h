#pragma once
#include <RyoEngine.h>

//ゲームの始まりで、雲を抜けて落ちてきたプレイヤーが着地し、ボスの登場を見て驚き、いつものカメラに戻るまで
namespace App::OpeningConfig
{
	//ボスの登場を映すカメラ
	inline constexpr float kFollowSpeed = 5.0f; //映すまん中と広さが目当てへ寄っていく速さ
	inline constexpr float kTorsoFollowSpeed = 9.0f; //落ちてくる胴体を追うときに寄っていく速さ
	inline constexpr float kTorsoOrthoSize = 7.0f; //落ちてくる胴体を追うときの広さ
	inline constexpr float kLookUpPitch = -0.3f; //胴体が高い所にあるときに見上げるラジアン
	inline constexpr float kBossOrthoSize = 6.0f; //ボスに寄ったときの広さ
	inline constexpr float kRoarOrthoSize = 5.0f; //威嚇するボスにもっと寄ったときの広さ
	inline constexpr float kChestHeight = 2.5f; //ボスの足元から映すまん中までの高さ
	inline constexpr float kBothOrthoSize = 8.5f; //プレイヤーとボスの二人を映すときの広さ

	//プレイヤーが驚いて構える
	inline constexpr float kStartleTime = 0.9f; //驚いてから戻り始めるまでの秒数
	inline constexpr float kStartleHopTime = 0.35f; //ビクッと跳ねている秒数
	inline constexpr float kStartleHopHeight = 0.7f; //ビクッと跳ねる高さ

	//いつものカメラへ戻る
	inline constexpr float kReturnTime = 1.2f; //いつもの映し方へ戻る秒数
}
