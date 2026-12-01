#pragma once
#include <RyoEngine.h>
#include <cstdint>

//クリアのハート型の大爆発、光の輪、白いフラッシュ、飛び散る積み木の数値
namespace App::ShowcaseFxConfig
{
	//ハート型の大爆発
	inline constexpr const char* kBlastShader = "HeartBlast"; //カメラを向いた板に燃えさかる炎のハートを描くシェーダー
	inline constexpr float kBlastTime = 2.2f; //ドンと広がって燃えさかってから消えきるまでの秒数
	inline constexpr float kBlastGrowTime = 0.22f; //いちばん大きくなるまでの秒数
	inline constexpr float kBlastStartScale = 0.25f; //最初の大きさの割合
	inline constexpr float kBlastIntensity = 1.6f; //炎の明るさで、1より大きいとブルームでにじむ
	inline constexpr float kBlastRise = 0.8f; //消えていく間に上へのぼる長さの、大きさに対する割合の10分の1

	//光の輪
	inline constexpr const char* kRingShader = "BlastRing"; //カメラを向いた板に広がる輪を描くシェーダー
	inline constexpr uint32_t kRingPoolSize = 4; //同時に出せる輪の数
	inline constexpr float kRainbowRingTime = 1.1f; //虹の輪が広がりきるまでの秒数
	inline constexpr float kRainbowRingThickness = 0.07f; //虹の輪の太さで、板の半分を1とした割合
	inline constexpr float kGoldRingTime = 0.35f; //カキーンの金の輪が広がりきるまでの秒数
	inline constexpr float kGoldRingThickness = 0.12f; //金の輪の太さ
	inline constexpr float kRingIntensity = 2.0f; //輪の明るさ

	//画面の白いフラッシュ
	inline constexpr const char* kFlashShader = "ScreenFlash"; //画面全体をまっ白に光らせるポストエフェクト
	inline constexpr float kFlashRise = 0.04f; //いちばん白くなるまでの秒数
	inline constexpr float kFlashTime = 0.5f; //光ってから消えきるまでの秒数

	//お城から飛び散る積み木
	inline constexpr uint32_t kDebrisCount = 44; //積み木の数
	inline constexpr float kDebrisSizeMin = 1.0f; //いちばん小さい積み木の1辺
	inline constexpr float kDebrisSizeMax = 2.6f; //いちばん大きい積み木の1辺
	inline constexpr float kDebrisSpeedMin = 5.0f; //外へ飛ぶ速さの最小
	inline constexpr float kDebrisSpeedMax = 15.0f; //外へ飛ぶ速さの最大
	inline constexpr float kDebrisLift = 9.0f; //上へ飛ぶ速さ
	inline constexpr float kDebrisGravity = 12.0f; //積み木の重力
	inline constexpr float kDebrisSpin = 420.0f; //1秒に回るいちばん大きい度
	inline constexpr float kDebrisSpread = 0.35f; //お城の高さに対して、飛び出す場所を散らす割合
	inline constexpr float kDebrisLife = 3.2f; //飛び散ってから見えなくなるまでの秒数
}
