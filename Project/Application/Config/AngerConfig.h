#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//床を壊すほどボスが怒って防御力が下がり、落としたときのダメージが増える値と、怒りの見た目の値
namespace App::AngerConfig
{
	//怒りの段階1つ
	struct AngerStep
	{
		int32_t minBroken; //その層でハンマーで壊したマスがこの数からこの段階
		float damageRate; //落としたときの落下ダメージにかける倍率
	};
	inline constexpr std::array<AngerStep, 5> kSteps = { {
		{ 0, 1.0f },
		{ 5, 1.5f },
		{ 10, 2.0f },
		{ 15, 3.0f },
		{ 20, 4.0f } } };

	//見た目
	inline constexpr const char* kBossShader = "BossAnger"; //黒以外を赤くして怒りの明滅を足すボスのシェーダー
	inline constexpr float kLevelEaseSpeed = 3.0f; //見た目の怒りが今の段階へ近づく1秒の割合
	inline constexpr float kPuffTime = 0.7f; //段階が上がった瞬間のプンプンの秒数

	//湯気
	inline constexpr const char* kSteamShader = "AngerSteam"; //頭の上でもくもく立ちのぼる湯気のシェーダー
	inline constexpr int32_t kSteamCount = 3; //湯気の板の数
	inline constexpr float kSteamHeadHeight = 5.6f; //ボスの足元から湯気が出始める頭のてっぺんまでの高さ
	inline constexpr float kSteamSpread = 0.9f; //湯気の板を横に並べる間かく
	inline constexpr float kSteamMinSize = 2.2f; //いちばん弱い怒りの湯気の板の1辺
	inline constexpr float kSteamMaxSize = 4.2f; //いちばん強い怒りの湯気の板の1辺
	inline constexpr float kPuffGrow = 0.6f; //プンプンの瞬間に湯気が大きくなる割合
}
