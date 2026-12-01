#pragma once
#include <RyoEngine.h>
#include <array>
#include "CastleConfig.h"
#include "SkyConfig.h"

//タイトルでプレイヤーが雲の道のはじで呼吸して待ち、スタートで右奥のお城へスキップして、つまずいてばたっとこけ、足元の雲が薄れて落ちる演出の数値
namespace App::TitleConfig
{
	//最初のカメラ
	inline constexpr RyoEngine::Vector3 kEye = { 0.4f, 2.6f, -8.8f }; //待っているときのカメラの位置で、プレイヤーは左、お城は右奥
	inline constexpr RyoEngine::Vector3 kTarget = { 0.6f, 1.9f, 0.0f }; //待っているときにカメラが見る所

	//プレイヤー
	inline constexpr RyoEngine::Vector3 kPlayer = { -2.6f, 0.0f, 0.6f }; //画面の左の足元
	inline constexpr RyoEngine::Vector3 kWalkToward = { 4.0f, 0.0f, 8.0f }; //スキップで向かう雲の道の先
	inline constexpr float kIdleFaceTurn = 25.0f; //待っているときにカメラの方から道の方へ少しだけ向ける度

	//スタートからの流れで、道の方を向く、スキップ、つまずく、ばたっとこける、雲が薄れる、落ちる
	inline constexpr float kTurnTime = 0.4f; //うれしそうにぴょんと跳ねて道の方を向く秒数
	inline constexpr float kWalkTime = 2.0f; //スキップで歩く秒数
	inline constexpr float kWalkDistance = 4.5f; //つまずくまで歩く長さ
	inline constexpr float kStumbleTime = 0.25f; //つま先が引っかかって前へつんのめる秒数
	inline constexpr float kFlopTime = 0.2f; //手をのばしてうつ伏せにばたっと倒れる秒数
	inline constexpr float kFlopSlide = 0.6f; //つんのめってばたっと倒れるまでに前へ進む長さ
	inline constexpr float kLieTime = 0.35f; //うつ伏せのまま足をぱたぱたしてから雲が薄れ始めるまでの秒数
	inline constexpr float kFadeTime = 0.8f; //足元の雲が薄れて穴が広がりきるまでの秒数
	inline constexpr float kFallRatio = 0.45f; //穴が広がる途中で落ち始める割合
	inline constexpr float kHoleRadius = 2.8f; //広がりきった雲の穴の半径
	inline constexpr float kProneDrop = 0.78f; //うつ伏せで雲の上に体をつけるために下げる高さで、モデルの長さ
	inline constexpr float kPlayerGravity = 9.0f; //落ちるプレイヤーの重力
	inline constexpr float kPlayerMaxFallSpeed = 5.0f; //落ちるプレイヤーのいちばん速い速さで、じたばたが見えるくらい
	inline constexpr float kFlipDelay = 0.4f; //頭から落ち始めてから前回りを始めるまでの秒数
	inline constexpr float kFlipTime = 0.6f; //前回りでくるっと仰向けになるまでの秒数
	inline constexpr float kTransitionDelay = 1.5f; //落ち始めてから場面切り替えを始めるまでの秒数

	//スタートしたら、歩くプレイヤーを横から追うカメラ
	inline constexpr float kSideBlendTime = 0.7f; //最初のカメラから横のカメラへ移る秒数
	inline constexpr float kSideDistance = 11.0f; //足元から歩く向きの右へ離す長さで、雲の道の外
	inline constexpr float kSideUp = 2.6f; //足元からの高さ
	inline constexpr float kSideLook = 1.2f; //カメラが見る所の足元からの高さ
	inline constexpr float kSideLead = 1.2f; //カメラが見る所を歩く向きの前へずらす長さ
	inline constexpr float kFallFollowRatio = 0.92f; //落ちるプレイヤーをカメラの高さが追う割合で、見る所はぴったり追うので少し見下ろしていく

	//右奥の空に浮かぶお城
	inline constexpr CastleConfig::Placement kCastle = { { 12.0f, -2.0f, 36.0f }, 0.4f, -75.0f };

	//プレイヤーが立つ雲と、お城まで奥へ続く雲の道で、横に長い向きを道の向きにそろえている
	inline constexpr std::array<SkyConfig::IslandCloud, 13> kIsland = { {
		{ { -3.6f, 0.0f, 0.2f }, 2.4f, 10.0f, 0.0f },
		{ { -2.6f, -0.05f, -1.9f }, 2.0f, 100.0f, 0.9f },
		{ { -5.6f, -0.15f, 1.4f }, 1.8f, 30.0f, 1.8f },
		{ { -1.83f, -0.01f, 1.52f }, 2.19f, 128.1f, 2.7f },
		{ { 0.0f, -0.06f, 4.27f }, 2.16f, 119.4f, 3.6f },
		{ { 1.45f, -0.14f, 7.24f }, 2.13f, 113.1f, 4.5f },
		{ { 2.63f, -0.24f, 10.32f }, 2.1f, 109.1f, 5.4f },
		{ { 3.65f, -0.35f, 13.46f }, 2.07f, 107.0f, 0.3f },
		{ { 4.59f, -0.48f, 16.62f }, 2.04f, 106.6f, 1.2f },
		{ { 5.55f, -0.62f, 19.77f }, 2.01f, 107.5f, 2.1f },
		{ { 6.59f, -0.77f, 22.91f }, 1.98f, 109.6f, 3.0f },
		{ { 7.78f, -0.93f, 25.99f }, 1.95f, 112.9f, 3.9f },
		{ { 9.18f, -1.11f, 28.98f }, 1.92f, 117.2f, 4.8f } } };
}
