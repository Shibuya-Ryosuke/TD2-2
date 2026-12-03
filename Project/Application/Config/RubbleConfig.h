#pragma once
#include <RyoEngine.h>
#include <cstdint>

//足場を壊す＝ボスの積み木のお城を壊していることを伝える、いわなだれの値
//怒りの段階が上がったときだけ、床のふちから少しはなれた外を、大きい積み木のかたまりと小さいかけらが上から下へなだれ落ちていく
//怒りが強いほど積み木が増えて、画面も強く揺れる
namespace App::RubbleConfig
{
	//同時に出せる数
	inline constexpr int32_t kBigCount = 8; //大きいかたまり
	inline constexpr int32_t kChipCount = 16; //小さいかけら

	//1回壊したときのなだれで、怒りの強さで増える
	inline constexpr int32_t kBigsMin = 1; //いちばん弱い怒りの大きいかたまり
	inline constexpr int32_t kBigsMax = 2; //いちばん強い怒りの大きいかたまり
	inline constexpr int32_t kChipsMin = 2; //いちばん弱い怒りの小さいかけら
	inline constexpr int32_t kChipsMax = 4; //いちばん強い怒りの小さいかけら

	//なだれる所
	inline constexpr float kOutMin = 4.0f; //床のふちから外へはなすいちばん短い長さで、下の層とも重ならないようにする
	inline constexpr float kOutMax = 7.0f; //床のふちから外へはなすいちばん長い長さ
	inline constexpr float kSweepTime = 0.6f; //なだれが床のふちに沿って流れる秒数
	inline constexpr float kSweepJitter = 0.1f; //降り始める秒数のばらつき
	inline constexpr float kScreenMargin = 0.9f; //画面の半分に掛けて、ふちの外が画面の中に入っているかを見る割合

	//落ちてくるところ
	inline constexpr float kDropHeight = 16.0f; //床の高さからどれだけ上から降らせるか
	inline constexpr float kDropSpeed = 12.0f; //降り始めの下への速さ
	inline constexpr float kGravity = 24.0f; //落ちる重力
	inline constexpr float kSpinSpeed = 200.0f; //1秒に回るいちばん大きい度
	inline constexpr float kBigSizeMin = 1.0f; //いちばん小さい大きいかたまりの1辺
	inline constexpr float kBigSizeMax = 1.6f; //いちばん大きい大きいかたまりの1辺
	inline constexpr float kChipSizeMin = 0.25f; //いちばん小さいかけらの1辺
	inline constexpr float kChipSizeMax = 0.5f; //いちばん大きいかけらの1辺
	inline constexpr float kFallBelow = 20.0f; //床からこれだけ下まで落ちたら消える
	inline constexpr float kShrinkBelow = 12.0f; //床からこれだけ下まで落ちたら小さくなり始める
	inline constexpr float kRockLife = 4.0f; //降り始めてから必ず消えるまでの秒数

	//画面の揺れ
	inline constexpr float kShakeMin = 0.12f; //いちばん弱い怒りで壊した瞬間の揺れ
	inline constexpr float kShakeMax = 0.22f; //いちばん強い怒りで壊した瞬間の揺れ
}
