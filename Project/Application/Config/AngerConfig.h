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

	//湯気で、体のまわりのいろんな所から小さいもくもくが湧いて、上へのぼりながら広がって消える
	inline constexpr const char* kSteamShader = "AngerSteam"; //丸くもくもくした湯気の1つを描くシェーダー
	inline constexpr int32_t kSteamCount = 40; //同時に出せる湯気の数
	inline constexpr float kSteamRateMin = 4.0f; //いちばん弱い怒りで1秒に湧く湯気の数
	inline constexpr float kSteamRateMax = 22.0f; //いちばん強い怒りで1秒に湧く湯気の数
	inline constexpr int32_t kPuffBurst = 14; //段階が上がった瞬間にいっせいに湧く湯気の数
	inline constexpr float kSteamLife = 1.3f; //湯気が湧いてから消えるまでの秒数
	inline constexpr float kSteamLifeRandom = 0.4f; //消えるまでの秒数のばらつき
	inline constexpr float kSteamRiseSpeed = 1.6f; //湯気が上へのぼる速さ
	inline constexpr float kSteamRiseRandom = 0.8f; //のぼる速さのばらつき
	inline constexpr float kSteamSideDrift = 0.5f; //湯気が体の外へ流れる速さ
	inline constexpr float kSteamRadiusMin = 0.5f; //体のまん中から湯気が湧く所までのいちばん近い長さ
	inline constexpr float kSteamRadiusMax = 2.4f; //体のまん中から湯気が湧く所までのいちばん遠い長さで、ボスの横の幅くらい
	inline constexpr float kSteamBottom = 1.2f; //ボスの足元から湯気が湧くいちばん低い高さ
	inline constexpr float kSteamTop = 6.0f; //ボスの足元から湯気が湧くいちばん高い高さで、頭のてっぺん
	inline constexpr float kSteamStartSize = 0.7f; //湧いたときの湯気の板の1辺
	inline constexpr float kSteamEndSize = 2.0f; //消えるときの湯気の板の1辺
	inline constexpr float kSteamStrongSize = 1.4f; //いちばん強い怒りで湯気の大きさにかける倍率
	inline constexpr float kPuffSpeed = 2.2f; //プンプンで湧いた湯気がのぼる速さにかける倍率
}
