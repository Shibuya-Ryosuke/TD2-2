#pragma once
#include <RyoEngine.h>
#include <cstdint>

//チュートリアルの数値で、空から降ってきて足場を壊し、壊しすぎて床が全部抜けて下へ落ちるまで
namespace App::TutorialConfig
{
	inline constexpr int32_t kStartX = 3; //プレイヤーが降ってくるマス
	inline constexpr int32_t kStartZ = 3;

	//タイトルから来たプレイヤーをじたばた空から落として尻もち、通常のカメラに戻す
	inline constexpr float kIntroHeight = 10.4f;
	inline constexpr float kIntroFallTime = 1.25f;
	inline constexpr float kIntroPullBackTime = 1.10f;
	inline constexpr float kIntroSitTime = 0.45f;
	inline constexpr float kIntroOrthoSize = 3.8f;
	inline constexpr float kIntroPitch = -0.23f;
	inline constexpr float kIntroCameraLead = 5.2f;
	inline constexpr float kIntroFocusHeight = 0.9f;
	inline constexpr float kIntroLandJiggle = 1.6f; //尻もちで足場が揺れる強さ
	inline constexpr float kIntroLandShake = 0.3f; //尻もちで画面が揺れる強さ

	//足場を壊す。壊すたびに床がだんだん強く揺れる
	inline constexpr int32_t kBreakCount = 5; //全部の床が抜けるまでに壊す数
	inline constexpr float kBreakJiggle = 0.5f; //1つ目を壊したときに床が揺れる強さで、壊した数だけ掛ける
	inline constexpr float kBreakShake = 0.06f; //1つ目を壊したときに画面が揺れる強さで、壊した数だけ掛ける

	//壊しすぎて床全部が赤くなってガタガタ揺れ、お城のいわなだれが起きる
	inline constexpr float kRumbleDelay = 0.6f; //最後のハンマーから揺れ始めるまでの秒数
	inline constexpr float kRumbleTime = 1.6f; //床全部が揺れている秒数
	inline constexpr float kRumbleShake = 0.25f; //揺れている間に画面を揺らす強さ
	inline constexpr float kRumbleShakeInterval = 0.3f; //画面を揺らし直す間の秒数
	inline constexpr float kTileShakeDistance = 0.1f; //床のタイルの揺れ幅
	inline constexpr float kTileShakeFrequency = 14.0f; //床のタイルが1秒に揺れる回数
	inline constexpr float kRockslideLevel = 1.0f; //いわなだれの怒りの強さ
	inline constexpr float kSecondRockslideTime = 0.7f; //揺れ始めてから2回目のいわなだれまでの秒数

	//外から波のように床が抜けて、最後に足元が抜ける
	inline constexpr float kWaveTime = 1.0f; //いちばん外のマスからプレイヤーのとなりのマスまで抜けていく秒数
	inline constexpr float kFootDelay = 0.35f; //となりのマスが抜けてから足元が抜けるまでの秒数

	//穴に落ちたら下でボヨンとはね返して、決まった所へ尻もちで戻す
	inline constexpr float kLaunchWindupTime = 0.3f; //足場がぐっと沈んでためる秒数
	inline constexpr float kLaunchWindupSink = 0.5f; //ためるときに沈む深さ
	inline constexpr float kLaunchTime = 1.1f; //吹っ飛んでいる秒数
	inline constexpr float kLaunchHeight = 8.0f; //吹っ飛ぶ高さ
	inline constexpr float kLaunchSpinSpeed = 14.0f; //吹っ飛びながら回る1秒のラジアン
	inline constexpr float kLaunchJiggle = 3.0f; //ボヨン！で足場がはねる強さ
	inline constexpr float kLaunchLandJiggle = 1.6f; //尻もちで足場が揺れる強さ
	inline constexpr float kLaunchShake = 0.3f; //ボヨン！と尻もちで画面が揺れる強さ
	inline constexpr float kLaunchSitTime = 0.45f; //戻ってから尻もちをついている秒数
	inline constexpr float kRescueDropTime = 0.7f; //穴に落ちてから下ではね返されるまでの秒数
	inline constexpr float kRescueDropDepth = 9.0f; //穴に落ちて下ではね返されるまでに落ちる深さ
}
