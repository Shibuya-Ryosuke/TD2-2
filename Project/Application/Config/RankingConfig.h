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
	inline constexpr std::array<int32_t, 3> kWaves = { { 5, 0, 0 } }; //はじける回数で、2位と3位はシャボン玉にしたのではじけない
	inline constexpr float kWaveInterval = 0.22f; //はじけてから次にはじけるまでの秒数
	inline constexpr std::array<int32_t, 3> kStars = { { 10, 6, 3 } }; //1回で出る星の数
	inline constexpr std::array<int32_t, 3> kHearts = { { 12, 6, 0 } }; //1回で出るハートの数
	inline constexpr std::array<int32_t, 3> kSparkles = { { 10, 6, 10 } }; //1回で出るキラキラの数
	//色相で、はじけるたびに交互に使う。マイナスは虹色全部。1位は虹色、2位は水色とラベンダー、3位はミントと黄色
	inline constexpr std::array<float, 3> kHueA = { { -1.0f, 0.55f, 0.42f } };
	inline constexpr std::array<float, 3> kHueB = { { -1.0f, 0.75f, 0.15f } };
	//1位を更新したときに、画面の下から噴き上がるたくさんのハート。位置と速さは1920x1080の画面のピクセル
	inline constexpr const char* kFountainShader = "PopShape"; //板にハートを描くシェーダー
	inline constexpr int32_t kFountainCount = 220; //同時に出せるハートの数
	inline constexpr float kFountainTime = 1.4f; //噴き上げ続ける秒数
	inline constexpr float kFountainRate = 150.0f; //1秒に噴き上げるハートの数
	inline constexpr float kFountainStartY = 1140.0f; //ハートが出てくる、画面の下の外の高さ
	inline constexpr float kFountainUpSpeedMin = 1500.0f; //上へ飛ぶいちばんおそい速さ
	inline constexpr float kFountainUpSpeedMax = 2300.0f; //上へ飛ぶいちばん速い速さ
	inline constexpr float kFountainSideSpeed = 260.0f; //横へ飛ぶ速さのばらつき
	inline constexpr float kFountainGravity = 1700.0f; //ハートを下へ引く強さ
	inline constexpr float kFountainDrag = 1.2f; //空気でゆっくりになる強さで、落ちるときにふわふわさせる
	inline constexpr float kFountainFallSpeed = 130.0f; //ふわふわ落ちるときのいちばん速い落ち方
	inline constexpr float kFountainSway = 60.0f; //落ちながら左右にゆれる幅
	inline constexpr float kFountainSwaySpeed = 3.0f; //左右にゆれる速さで、1秒に進むラジアン
	inline constexpr float kFountainTilt = 22.0f; //ゆれに合わせてハートがかたむく度
	inline constexpr float kFountainLife = 25.0f; //画面の下まで落ちきらなくても消す、念のための秒数
	inline constexpr float kFountainBottomY = 1080.0f; //ハートがここより下へ落ちきったら消す画面の高さ
	inline constexpr float kFountainSizeMin = 45.0f; //いちばん小さいハートの大きさ
	inline constexpr float kFountainSizeMax = 110.0f; //いちばん大きいハートの大きさ
	inline constexpr float kFountainHueMin = 0.8f; //ハートの色相のはしで、ラベンダー
	inline constexpr float kFountainHueMax = 1.05f; //ハートの色相のもう片方のはしで、ピンクから少しオレンジ寄りの赤
	inline constexpr float kFountainSaturation = 0.55f; //ハートの色の鮮やかさ
	//2位か3位に入ったときに、画面の下からふわ～っとのぼってきて、ところどころでぱちんと割れるシャボン玉。位置と速さは1920x1080の画面のピクセル
	inline constexpr const char* kBubbleShader = "Bubble"; //板にシャボン玉を描くシェーダー
	inline constexpr int32_t kBubbleCount = 70; //同時に出せるシャボン玉の数
	inline constexpr float kBubbleTime = 2.2f; //シャボン玉を出し続ける秒数
	inline constexpr float kBubbleRate = 26.0f; //1秒に出すシャボン玉の数
	inline constexpr float kBubbleStartY = 1160.0f; //シャボン玉が出てくる、画面の下の外の高さ
	inline constexpr float kBubbleRiseMin = 140.0f; //のぼるいちばんおそい速さ
	inline constexpr float kBubbleRiseMax = 300.0f; //のぼるいちばん速い速さ
	inline constexpr float kBubbleSway = 45.0f; //のぼりながら左右にゆれる幅
	inline constexpr float kBubbleSwaySpeedMin = 1.2f; //左右にゆれるいちばんおそい速さで、1秒に進むラジアン
	inline constexpr float kBubbleSwaySpeedMax = 2.4f; //左右にゆれるいちばん速い速さで、1秒に進むラジアン
	inline constexpr float kBubbleWobble = 0.06f; //ぷよぷよ縦横に伸び縮みする量
	inline constexpr float kBubbleLifeMin = 2.2f; //割れるまでのいちばん短い秒数
	inline constexpr float kBubbleLifeMax = 5.0f; //割れるまでのいちばん長い秒数
	inline constexpr float kBubbleTopY = 60.0f; //ここより上までのぼったら、時間に関係なく割れる画面の高さ
	inline constexpr float kBubblePopTime = 0.2f; //ぱちんと割れて消えるまでの秒数
	inline constexpr float kBubbleFadeIn = 0.3f; //出てから濃くなりきるまでの秒数
	inline constexpr float kBubbleSizeMin = 55.0f; //いちばん小さいシャボン玉の大きさ
	inline constexpr float kBubbleSizeMax = 150.0f; //いちばん大きいシャボン玉の大きさ
	inline constexpr float kPopPixel = 0.012f; //画面の1ピクセルを、粒を出す所での3Dの長さにした量で、小さいほど粒が大きく見える
}
