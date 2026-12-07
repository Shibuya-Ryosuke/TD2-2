#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//ボスの色はそのままに、つやつやのコーティングで見るからに硬そうに見せ、落ちてカキーン、変身でキラーン、最後にパリーンと剥がれる値
namespace App::BossCoatConfig
{
	//光り方
	inline constexpr float kShineFade = 0.6f; //カキーンやキラーンのピカッが消えるまでの秒数
	inline constexpr float kFallShine = 1.0f; //落下ダメージのカキーンのピカッの強さ
	inline constexpr float kFormShine = 1.0f; //変身のキラーンのピカッの強さ
	inline constexpr float kEntranceShine = 0.8f; //登場で合体しきったときのキラーンのピカッの強さ

	//落下のカキーンで散るコーティングのかけらと火花で、形態の番号ごとにだんだん増やす
	inline constexpr std::array<int32_t, 4> kFallChips = { { 6, 10, 15, 22 } }; //かけらの数
	inline constexpr std::array<int32_t, 4> kFallSparks = { { 8, 12, 16, 22 } }; //火花の数
	inline constexpr std::array<float, 4> kFallChipSpeed = { { 3.5f, 4.5f, 5.5f, 6.5f } }; //かけらが飛ぶ速さ
	inline constexpr float kFocusHeight = 2.2f; //足元からかけらが飛び出す所までの高さ

	//剥がれる演出
	inline constexpr float kBreakZoomTime = 0.4f; //カメラがボスへ寄りきる秒数
	inline constexpr float kBreakCrackStart = 0.4f; //ひびが走り始める秒数
	inline constexpr float kBreakCrackEnd = 1.4f; //ひびが全身に走りきる秒数
	inline constexpr float kBreakTime = 1.55f; //パリーンと割れる秒数で、ひびのあとは一瞬止まる
	inline constexpr float kBreakReturnStart = 2.2f; //カメラが戻り始める秒数
	inline constexpr float kBreakEnd = 2.5f; //タコ殴りが始まる秒数
	inline constexpr float kBreakZoom = 0.55f; //いつもの広さに対して寄ったときの広さ
	inline constexpr float kCrackPokeInterval = 0.22f; //ひびが走る間にピキッと小さくつぶれる間の秒数
	inline constexpr float kCrackPokeSquash = 0.04f; //ピキッと小さくつぶれる量
	inline constexpr float kCrackShake = 0.06f; //ピキッのたびに画面が揺れる強さ
	inline constexpr float kTrembleInterval = 0.1f; //割れたあと「え…」とぷるぷるする間の秒数
	inline constexpr float kTrembleSquash = 0.06f; //ぷるぷるでつぶれる量
	inline constexpr int32_t kBreakChips = 46; //パリーンで飛ぶかけらの数
	inline constexpr int32_t kBreakSparks = 40; //パリーンで飛ぶ火花の数
	inline constexpr float kBreakChipSpeed = 9.0f; //パリーンでかけらが飛ぶ速さ
	inline constexpr float kBreakShake = 0.7f; //パリーンで画面が揺れる強さ

	//コーティングのかけら
	inline constexpr const char* kChipTexture = "Model/Tsumiki/white.png"; //かけらの白い画像
	inline constexpr RyoEngine::Vector4 kChipColor = { 1.0f, 0.98f, 1.0f, 1.0f }; //かけらの色
	inline constexpr RyoEngine::Vector3 kChipGlow = { 1.0f, 1.0f, 1.0f }; //かけらの光る色
	inline constexpr float kChipGlowPower = 0.5f; //かけらの光る強さ
	inline constexpr float kChipSize = 0.22f; //かけらの大きさ
	inline constexpr float kChipThin = 0.25f; //かけらの厚さの割合で、うすい板にする
	inline constexpr float kChipLife = 1.1f; //かけらが消えるまでの秒数
	inline constexpr RyoEngine::Vector4 kSparkColor = { 1.0f, 0.95f, 0.7f, 1.0f }; //火花の色
	inline constexpr RyoEngine::Vector3 kSparkGlow = { 1.0f, 0.9f, 0.55f }; //火花の光る色
	inline constexpr float kSparkGlowPower = 1.6f; //火花の光る強さ
	inline constexpr float kSparkSize = 0.1f; //火花の大きさ
	inline constexpr float kSparkLife = 0.45f; //火花が消えるまでの秒数
	inline constexpr float kSparkSpeedRate = 1.6f; //かけらの速さに対する火花の速さ
	inline constexpr float kGravity = 16.0f; //かけらと火花が落ちる重さ
	inline constexpr float kUpRate = 0.7f; //飛ぶ向きを上へ寄せる割合
	inline constexpr int32_t kMaxPieces = 160; //一度に出しておけるかけらと火花の数
}
