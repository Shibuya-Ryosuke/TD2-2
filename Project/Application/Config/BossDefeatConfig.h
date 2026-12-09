#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//第四形態のHPが0になったボスのやられ演出
//タコ殴りのあと座ったまま頭の上を星が回ってくらくら、ふらふら立つ、お城の旗を見上げる、旗がプレイヤーの顔に変わる、
//プレイヤーがわーいわーい、ボスがほっぺに手を当てて真っ青になる、棒みたいに後ろへバターン、の順に見せる
namespace App::BossDefeatConfig
{
	//それぞれの場面の秒数
	inline constexpr float kDizzyTime = 1.6f; //座ったまま頭の上を星が回ってくらくらする
	inline constexpr float kGetUpTime = 1.3f; //くらくらしたままふらふら立ち上がる
	inline constexpr float kLookUpTime = 1.1f; //体ごと旗の方へ向いて見上げる。カメラは正面のまま
	inline constexpr float kFlagTime = 2.4f; //ハートがはじけて旗が変わる
	inline constexpr float kCheerTime = 2.2f; //プレイヤーがわーいわーい
	inline constexpr float kShockTime = 1.8f; //ボスがほっぺに手を当てて真っ青になる
	inline constexpr float kFallTime = 0.9f; //棒みたいに後ろへ倒れる
	inline constexpr float kRestTime = 1.7f; //倒れたまま見せてから終わる。この間にチーンを鳴らして、終わるまでに音を消す
	inline constexpr float kChimeDelay = 0.64f; //倒れたままになってから、倒れた音が終わる頃にチーンを鳴らすまでの秒数
	inline constexpr float kChimeFadeStart = 1.15f; //倒れたままになってから、チーンの音を小さくし始める秒数で、終わるときに0になる

	//カメラ
	inline constexpr float kFovY = 1.0f; //縦の画角のラジアン
	inline constexpr float kShotSpeed = 6.0f; //目当てへ寄っていく速さ
	inline constexpr float kBossShotDistance = 8.0f; //ボスの正面からの距離
	inline constexpr float kBossShotHeight = 2.2f; //ボスを映すカメラの高さ
	inline constexpr float kBossShotTarget = 3.2f; //見る、ボスの足元からの高さ
	inline constexpr float kBossHeadHeight = 5.2f; //ボスの頭の、足元からの高さ
	inline constexpr float kFlagShotDistance = 5.0f; //旗から顔の面の正面へ下がる距離
	inline constexpr float kFlagShotLow = 0.3f; //旗を少し下から見上げる傾きで、横に1進むと下がる長さ
	inline constexpr float kFlagShotPush = 1.2f; //旗の場面でゆっくり寄る距離
	inline constexpr float kPlayerShotDistance = 4.2f; //プレイヤーの正面からの距離
	inline constexpr float kCameraWallInset = 0.6f; //柵を透かさずにボスとプレイヤーを映すために、カメラを床のふちからこれだけ内側までに寄せる長さで、旗の場面は寄せない
	inline constexpr float kPlayerShotHeight = 1.8f; //プレイヤーを映すカメラの高さ
	inline constexpr float kPlayerShotTarget = 1.8f; //見る、プレイヤーの足元からの高さ
	inline constexpr float kShockShotDistance = 4.6f; //ガーンの顔のアップのボスの正面からの距離
	inline constexpr float kShockShotPush = 0.8f; //ガーンの間にじわっと寄る距離
	inline constexpr float kFallShotDistance = 11.0f; //倒れるのを映すボスの正面からの距離
	inline constexpr float kFallShotSide = 4.0f; //倒れるのを映すときに横へずらす距離
	inline constexpr float kFallShotHeight = 3.5f; //倒れるのを映すカメラの高さ

	//くらくらとふらふら
	inline constexpr float kDizzyBlendTime = 0.4f; //叩かれた座りこみからくらくらになるまでの秒数
	inline constexpr float kDizzySpeed = 5.0f; //頭と体がぐるぐる回る速さで、1秒に進むラジアン
	inline constexpr float kDizzyHeadRoll = 14.0f; //くらくらで頭が左右にかしぐ度
	inline constexpr float kDizzyHeadNod = 10.0f; //くらくらで頭が前後に揺れる度
	inline constexpr float kDizzyBodyRoll = 5.0f; //くらくらで上半身が左右に揺れる度
	inline constexpr float kDizzyBodyLean = 4.0f; //くらくらで上半身が前後に揺れる度
	inline constexpr float kWobbleRate = 0.7f; //立ったあとのふらふらを、座ったときのくらくらの何倍にするか

	//くらくらの間に頭の上を回る星
	inline constexpr int32_t kStarCount = 5; //回る星の数
	inline constexpr float kStarRadius = 1.1f; //星が回る輪の半径
	inline constexpr float kStarHeight = 3.0f; //首から星の輪までの高さ
	inline constexpr float kStarSize = 0.55f; //星の大きさ
	inline constexpr float kStarSpeed = 4.0f; //星が回る速さで、1秒に進むラジアン
	inline constexpr float kStarBob = 0.15f; //星が上下にゆれる高さ
	inline constexpr float kStarFadeTime = 0.3f; //星が出たり消えたりする秒数
	inline constexpr const char* kStarShader = "PopShape"; //板に星を描くシェーダー
	inline constexpr std::array<RyoEngine::Vector4, 5> kStarColors = { { //パステルの黄、ピンク、水色、ミント、ラベンダー
		{ 1.0f, 0.92f, 0.5f, 1.0f },
		{ 1.0f, 0.62f, 0.8f, 1.0f },
		{ 0.6f, 0.88f, 1.0f, 1.0f },
		{ 0.65f, 1.0f, 0.78f, 1.0f },
		{ 0.82f, 0.7f, 1.0f, 1.0f } } };

	//見上げる
	inline constexpr float kLookTurnTime = 0.45f; //旗の方へ体ごとくるっと向くまでの秒数
	inline constexpr float kLookUpNod = -45.0f; //頭を上へ向ける度
	inline constexpr float kLookUpLean = -12.0f; //上半身をそらす度

	//旗が変わる
	inline constexpr int32_t kHeartWaves = 5; //ハートをはじけさせる回数
	inline constexpr float kHeartStart = 0.25f; //旗の場面に入ってから最初のハートまでの秒数
	inline constexpr float kHeartInterval = 0.16f; //ハートをはじけさせる間の秒数
	inline constexpr float kHeartPower = 3.0f; //1回のハートの強さ
	inline constexpr float kHeartSize = 1.4f; //ハートの大きさの倍率
	inline constexpr float kSwapAt = 0.55f; //旗の場面に入ってから旗が変わり始めるまでの秒数
	inline constexpr float kSpinTime = 0.8f; //旗がくるっと回りきるまでの秒数
	inline constexpr int32_t kSpinTurns = 2; //旗が回る回数
	inline constexpr float kSpinPopScale = 1.6f; //旗がぽんと出るときにいちばん大きくなる倍率
	inline constexpr float kSwapFlash = 0.35f; //旗が変わった瞬間に画面が白く光る強さ
	inline constexpr float kSwapShake = 0.3f; //旗が変わった瞬間に画面が揺れる強さ

	//プレイヤーのわーいわーい
	inline constexpr int32_t kCheerJumps = 2; //跳ねる回数
	inline constexpr float kCheerJumpTime = 0.5f; //1回跳ねている秒数
	inline constexpr float kCheerJumpGap = 0.3f; //着いてから次に跳ぶまでの秒数
	inline constexpr float kCheerJumpHeight = 1.4f; //跳ねる高さ
	inline constexpr float kCheerPink = 1.0f; //わーいの間の、まわりのピンクのふんわりの強さ
	inline constexpr float kScreenFadeSpeed = 5.0f; //画面のピンクが出たり消えたりする速さ

	//ガーンと倒れる
	inline constexpr float kPaleTime = 0.35f; //真っ青になりきるまでの秒数
	inline constexpr float kHandsTime = 0.15f; //ほっぺに手を当てるまでの秒数
	inline constexpr float kShockTremble = 3.0f; //ガーンでぶるぶる震える度
	inline constexpr float kShockShake = 0.25f; //ガーンの瞬間に画面が揺れる強さ
	inline constexpr float kStiffenTime = 0.2f; //倒れる前に石みたいにピンとかたまる秒数
	inline constexpr float kFallTilt = -88.0f; //倒れきったときの度で、マイナスで後ろ
	inline constexpr float kFallBounce = 6.0f; //倒れて跳ね返る度
	inline constexpr float kFallShake = 0.6f; //倒れて床に当たったときに画面が揺れる強さ
	inline constexpr float kFallJiggle = 2.0f; //倒れて床に当たったときに足場がぷるんとなる強さ
	inline constexpr float kFallLift = 1.0f; //倒れきったときに持ち上げる高さで、体の厚みの半分。背中が床にうまらない

	//シェーダー
	inline constexpr const char* kBossShader = "BossDefeat"; //やられたボスのパーツのシェーダー
	inline constexpr const char* kScreenShader = "DefeatScreen"; //画面のピンクのふんわりと白い光のポストエフェクト

	//倒れたときの土ぼこりと、キラキラ
	inline constexpr const char* kSmokeName = "BossDefeatSmoke"; //倒れたときの土ぼこりのパーティクルの名前
	inline constexpr const char* kSparkleName = "BossDefeatSparkle"; //旗とわーいのキラキラのパーティクルの名前
	inline constexpr uint32_t kSmokeCount = 8; //倒れたときに出る土ぼこりの数
	inline constexpr uint32_t kSparkleCount = 24; //1回のキラキラの数
	inline constexpr RyoEngine::Vector4 kSmokeColorA = { 0.85f, 0.8f, 0.78f, 0.7f }; //土ぼこりの明るい色
	inline constexpr RyoEngine::Vector4 kSmokeColorB = { 0.95f, 0.9f, 0.92f, 0.5f }; //土ぼこりのうすい色
	inline constexpr RyoEngine::Vector4 kSparkleColorA = { 1.0f, 0.85f, 0.95f, 1.0f }; //キラキラのピンク
	inline constexpr RyoEngine::Vector4 kSparkleColorB = { 1.0f, 0.95f, 0.6f, 1.0f }; //キラキラの黄色
}
