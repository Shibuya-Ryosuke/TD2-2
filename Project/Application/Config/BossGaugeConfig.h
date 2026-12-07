#pragma once

//ボスの形態が変わるとき、HPゲージを0まで減らしきってから次の形態のHPを入れる動きの値
namespace App::BossGaugeConfig
{
	inline constexpr float kDrainSpeed = 2.5f; //形態が変わったときに0まで減らす速さで、1秒にどれだけの割合減るか
	inline constexpr float kRefillWait = 0.35f; //0になってから次の形態のHPが入り始めるまでの秒数
	inline constexpr float kRefillTime = 1.0f; //左から右へぐーんと満タンまで伸びる秒数で、形態が変わる演出のボヨン！から伸び始める
	inline constexpr float kPopTime = 0.45f; //満タンになったときのぽよんが収まる秒数
	inline constexpr float kPopAmount = 0.18f; //ぽよんで縦に伸び縮みする割合
	inline constexpr float kPopWave = 22.0f; //ぽよんぽよんの速さ
	inline constexpr float kPopFade = 8.0f; //ぽよんぽよんが収まる速さ
}
