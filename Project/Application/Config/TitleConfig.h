#pragma once
#include <RyoEngine.h>
#include <array>
#include "CastleConfig.h"
#include "SkyConfig.h"

//タイトルでプレイヤーが一面の雲のフィールドで呼吸して待ち、スタートで右奥のお城へスキップして、雲のふちでつるっと足をすべらせて頭から落ちる演出の数値
namespace App::TitleConfig
{
	//最初のカメラ
	inline constexpr RyoEngine::Vector3 kEye = { 0.4f, 2.6f, -8.8f }; //待っているときのカメラの位置で、プレイヤーは左、お城は右奥
	inline constexpr RyoEngine::Vector3 kTarget = { 0.6f, 1.9f, 0.0f }; //待っているときにカメラが見る所

	//プレイヤー
	inline constexpr RyoEngine::Vector3 kPlayer = { -2.6f, 0.0f, 0.6f }; //画面の左の足元
	inline constexpr float kIdleFaceTurn = 25.0f; //待っているときにカメラの方からお城の方へ少しだけ向ける度

	//スタートからの流れで、お城の方を向く、スキップ、ふちでつるっ、落ちる
	inline constexpr float kTurnTime = 0.4f; //うれしそうにぴょんと跳ねてお城の方を向く秒数
	inline constexpr float kWalkTime = 1.9f; //雲のふちまでスキップで歩く秒数
	inline constexpr float kWalkDistance = 4.2f; //雲のふちまで歩く長さ
	inline constexpr float kSlipTime = 0.3f; //ふちで足がつるっとすべって前へつんのめる秒数
	inline constexpr float kSlipSlide = 0.7f; //つるっとすべる間に前へ出る長さで、ふちの外へ出る
	inline constexpr float kSlipDropRatio = 0.4f; //すべる間のこの割合から下へ落ち始める
	inline constexpr float kPlayerGravity = 9.0f; //落ちるプレイヤーの重力
	inline constexpr float kPlayerMaxFallSpeed = 5.0f; //落ちるプレイヤーのいちばん速い速さで、じたばたが見えるくらい
	inline constexpr float kHeadFirstTime = 0.2f; //つんのめりから頭から落ちる姿勢になるまでの秒数
	inline constexpr float kFlipDelay = 0.4f; //頭から落ち始めてから前回りを始めるまでの秒数
	inline constexpr float kFlipTime = 0.6f; //前回りでくるっと仰向けになるまでの秒数
	inline constexpr float kTransitionDelay = 1.5f; //落ち始めてから場面切り替えを始めるまでの秒数

	//スタートしたら、歩くプレイヤーを横から追うカメラ
	inline constexpr float kSideBlendTime = 0.7f; //最初のカメラから横のカメラへ移る秒数
	inline constexpr float kSideDistance = 11.0f; //足元から歩く向きの右へ離す長さ
	inline constexpr float kSideUp = 2.6f; //足元からの高さで、雲の上の面より上
	inline constexpr float kSideLook = 1.2f; //カメラが見る所の足元からの高さ
	inline constexpr float kSideLead = 1.2f; //カメラが見る所を歩く向きの前へずらす長さ
	inline constexpr float kFallFollowRatio = 0.92f; //落ちるプレイヤーをカメラの高さが追う割合で、見る所はぴったり追うので少し見下ろしていく
	inline constexpr float kFallAhead = 2.5f; //落ちていくときにカメラを歩く向きの前へ出す長さで、雲のふちの外から見て雲と重ならない
	inline constexpr float kFallAheadDepth = 1.5f; //この深さまで落ちたらカメラが前へ出きる

	//右奥の空に浮かぶお城で、プレイヤーとのあいだの半分くらいの近さ
	inline constexpr CastleConfig::Placement kCastle = { { 4.7f, -1.0f, 18.3f }, 0.4f, -75.0f };

	//一面の雲のフィールドで、プレイヤーの足元からお城の方へは上の面がそろった雲が続き、お城の手前で終わってすき間の空が見える
	//最初の2つはお城の方へ長い向きをそろえた歩く所の雲で、ほかはまわりに横に長く並べた雲
	inline constexpr std::array<SkyConfig::IslandCloud, 23> kIsland = { {
		{ { -3.44f, -0.03f, -1.43f }, 2.2f, 112.4f, 2.7f },
		{ { -1.76f, -0.03f, 2.63f }, 2.2f, 112.4f, 3.4f },
		{ { -14.4f, -0.15f, 8.71f }, 2.27f, 202.5f, 3.5f },
		{ { -9.78f, -0.16f, 6.8f }, 1.97f, 204.5f, 4.8f },
		{ { -5.15f, -0.1f, 4.9f }, 1.94f, 195.9f, 4.9f },
		{ { 4.09f, -0.03f, 1.09f }, 2.18f, 210.1f, 5.8f },
		{ { 8.71f, -0.19f, -0.82f }, 2.16f, 196.9f, 0.1f },
		{ { -12.85f, -0.04f, 5.91f }, 2.11f, 197.5f, 1.5f },
		{ { -8.23f, -0.15f, 4.0f }, 1.91f, 201.5f, 5.1f },
		{ { 1.02f, -0.2f, 0.19f }, 2.11f, 202.4f, 4.0f },
		{ { 5.64f, -0.1f, -1.72f }, 2.08f, 210.4f, 6.0f },
		{ { 10.26f, -0.22f, -3.62f }, 2.24f, 199.5f, 1.4f },
		{ { -16.04f, -0.04f, 4.74f }, 2.02f, 206.7f, 2.4f },
		{ { -11.42f, -0.13f, 2.83f }, 2.24f, 209.7f, 5.1f },
		{ { -6.79f, -0.08f, 0.92f }, 1.9f, 209.0f, 2.8f },
		{ { 2.45f, -0.13f, -2.89f }, 2.29f, 195.6f, 3.8f },
		{ { 7.07f, -0.1f, -4.8f }, 2.21f, 195.8f, 2.0f },
		{ { -14.6f, -0.23f, 1.66f }, 2.29f, 196.3f, 1.5f },
		{ { -9.98f, -0.04f, -0.25f }, 1.94f, 207.2f, 1.1f },
		{ { -5.36f, -0.15f, -2.16f }, 2.12f, 197.5f, 4.4f },
		{ { -0.74f, -0.2f, -4.06f }, 1.95f, 196.3f, 2.5f },
		{ { 3.89f, -0.1f, -5.97f }, 1.99f, 209.9f, 4.8f },
		{ { 8.51f, -0.27f, -7.88f }, 2.02f, 197.8f, 2.4f } } };
}
