#pragma once
#include <array>
#include <cstdint>

//クリアシーンのランキングの絵と、3位までに入ったときの演出の値
namespace App::RankingConfig
{
	inline constexpr const char* kFolder = "Resources/ApplicationResources/UI/Ranking/"; //ランキングの絵のフォルダ
	inline constexpr const char* kRibbon = "rankingribbon.png"; //らんきんぐのリボン
	inline constexpr std::array<const char*, 3> kRankLabels = { { "1st.png", "2nd.png", "3rd.png" } }; //順位の文字
	inline constexpr const char* kYourLabel = "thisisyourtime.png"; //あなたのタイムの文字
	inline constexpr const char* kNewRecord = "newrecord.png"; //きろくこうしんのハート
	inline constexpr const char* kComma = "timeyounoten.png"; //タイムのカンマ
	inline constexpr const char* kDigitFolder = "Resources/ApplicationResources/UI/Number/"; //0.pngから9.pngがあるフォルダ

	//3位までに入ったときに、行と自分のタイムがぷるんと弾む
	inline constexpr float kJelly = 0.28f; //弾んだときにつぶれる割合
	inline constexpr float kJellyFade = 5.0f; //ぷるんぷるんが収まる速さ
	inline constexpr float kJellyWave = 20.0f; //ぷるんぷるんの速さ

	//きろくこうしんのハート
	inline constexpr float kNewRecordPopTime = 0.35f; //ぽんと出てくる秒数
	inline constexpr float kNewRecordBob = 6.0f; //ふわふわ上下する幅のピクセル
	inline constexpr float kNewRecordBobSpeed = 3.0f; //ふわふわの速さで、1秒に進むラジアン

	//順位ごとにはじける粒。上から1位、2位、3位
	inline constexpr std::array<int32_t, 3> kWaves = { { 5, 2, 1 } }; //はじける回数
	inline constexpr float kWaveInterval = 0.22f; //はじけてから次にはじけるまでの秒数
	inline constexpr std::array<int32_t, 3> kStars = { { 10, 6, 3 } }; //1回で出る星の数
	inline constexpr std::array<int32_t, 3> kHearts = { { 12, 6, 0 } }; //1回で出るハートの数
	inline constexpr std::array<int32_t, 3> kSparkles = { { 10, 6, 10 } }; //1回で出るキラキラの数
	//色相で、はじけるたびに交互に使う。マイナスは虹色全部。1位は虹色、2位は水色とラベンダー、3位はミントと黄色
	inline constexpr std::array<float, 3> kHueA = { { -1.0f, 0.55f, 0.42f } };
	inline constexpr std::array<float, 3> kHueB = { { -1.0f, 0.75f, 0.15f } };
	inline constexpr float kPopPixel = 0.012f; //画面の1ピクセルを、粒を出す所での3Dの長さにした量で、小さいほど粒が大きく見える
}
