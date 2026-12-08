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
	inline constexpr float kFarEdgeDot = 0.1f; //ふちの外向きとカメラの水平な向きの内積がこれより大きいふちを、奥のふちとしてなだれを起こす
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

	//積み木にまぜて、ひと目でお城とわかるパーツをひとかたまりのまま回しながら降らせる
	//塔のかけらは積み木3段に三角の屋根と旗、城壁のかけらは横に3つ並べた積み木の上に凸が2つ、屋根は大きい三角だけ
	inline constexpr int32_t kPieceCount = 6; //同時に出せるパーツの数
	inline constexpr int32_t kPiecesMin = 2; //いちばん弱い怒りのパーツの数
	inline constexpr int32_t kPiecesMax = 5; //いちばん強い怒りのパーツの数
	inline constexpr float kPieceBlock = 1.1f; //パーツの積み木の1辺
	inline constexpr float kPieceDropSpeed = 14.0f; //パーツの降り始めの下への速さで、重いのでかけらより速い
	inline constexpr float kPieceGravity = 30.0f; //パーツにかかる重力
	inline constexpr float kPieceSpin = 90.0f; //パーツが1秒に回るいちばん大きい度で、重いのでゆっくり
	inline constexpr const char* kRoofModel = "Model/Tsumiki/sankaku.obj"; //三角の屋根のモデルで、突起のてっぺんと同じ
	inline constexpr const char* kRoofTexture = "Model/Tsumiki/red.png"; //三角の屋根の絵
	inline constexpr RyoEngine::Vector3 kRoofModelSize = { 0.961068f, 1.723748f, 3.514028f }; //三角の屋根のモデルの大きさで、Xが厚み、Zが三角の幅
	inline constexpr float kRoofModelBottom = 0.696364f; //三角の屋根のモデルの原点から底までの高さ
	inline constexpr float kRoofWidthRate = 1.3f; //屋根の三角の幅で、積み木の1辺に対する倍率
	inline constexpr float kRoofHeightRate = 0.9f; //屋根の高さで、積み木の1辺に対する倍率
	inline constexpr float kBigRoofRate = 2.2f; //屋根だけのパーツの大きさで、積み木の1辺に対する倍率
	inline constexpr float kPoleHeightRate = 0.8f; //旗の棒の長さで、積み木の1辺に対する倍率
	inline constexpr float kPoleWidthRate = 0.08f; //旗の棒の太さで、積み木の1辺に対する倍率
	inline constexpr RyoEngine::Vector3 kFlagRate = { 0.45f, 0.3f, 0.06f }; //旗の大きさで、積み木の1辺に対する倍率
}
