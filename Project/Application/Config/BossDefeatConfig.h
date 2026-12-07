#pragma once
#include <RyoEngine.h>
#include <cstdint>

//第四形態のHPが0になったボスのやられ演出
//寄る、よろよろ立つ、壊れたロボットみたいに痙攣、お城の旗を見上げる、旗がプレイヤーの顔に変わる、
//プレイヤーがわーいわーい、ボスがほっぺに手を当てて真っ青になる、棒みたいに後ろへバターン、の順に見せる
namespace App::BossDefeatConfig
{
	//それぞれの場面の秒数
	inline constexpr float kZoomTime = 1.3f; //ボスの正面へ寄る
	inline constexpr float kGetUpTime = 0.9f; //尻もちからよろよろ立ち上がる
	inline constexpr float kTiredBlendTime = 0.5f; //立ってから前かがみのぜぇぜぇになるまで
	inline constexpr float kTiredTime = 2.4f; //ひざに手をついてぜぇぜぇ息をする
	inline constexpr float kLookUpTime = 1.1f; //旗を見上げて、カメラが旗へ振り上がる
	inline constexpr float kFlagTime = 2.4f; //ハートがはじけて旗が変わる
	inline constexpr float kCheerTime = 2.2f; //プレイヤーがわーいわーい
	inline constexpr float kShockTime = 1.8f; //ボスがほっぺに手を当てて真っ青になる
	inline constexpr float kFallTime = 0.9f; //棒みたいに後ろへ倒れる
	inline constexpr float kRestTime = 0.9f; //倒れたまま見せてから終わる

	//カメラ
	inline constexpr float kFovY = 1.0f; //縦の画角のラジアン
	inline constexpr float kShotSpeed = 6.0f; //目当てへ寄っていく速さ
	inline constexpr float kZoomStartDistance = 12.0f; //寄り始めるときのボスの正面からの距離
	inline constexpr float kBossShotDistance = 8.0f; //ボスの正面からの距離
	inline constexpr float kBossShotHeight = 2.2f; //ボスを映すカメラの高さ
	inline constexpr float kBossShotTarget = 3.2f; //見る、ボスの足元からの高さ
	inline constexpr float kBossHeadHeight = 5.2f; //ボスの頭の、足元からの高さ
	inline constexpr float kFlagShotDistance = 5.0f; //旗から顔の面の正面へ下がる距離
	inline constexpr float kFlagShotLow = 0.3f; //旗を少し下から見上げる傾きで、横に1進むと下がる長さ
	inline constexpr float kFlagShotPush = 1.2f; //旗の場面でゆっくり寄る距離
	inline constexpr float kPlayerShotDistance = 5.5f; //プレイヤーの正面からの距離
	inline constexpr float kCameraWallInset = 0.6f; //柵を透かさずにボスとプレイヤーを映すために、カメラを床のふちからこれだけ内側までに寄せる長さで、旗の場面は寄せない
	inline constexpr float kPlayerShotHeight = 1.8f; //プレイヤーを映すカメラの高さ
	inline constexpr float kPlayerShotTarget = 1.8f; //見る、プレイヤーの足元からの高さ
	inline constexpr float kShockShotDistance = 4.6f; //ガーンの顔のアップのボスの正面からの距離
	inline constexpr float kShockShotPush = 0.8f; //ガーンの間にじわっと寄る距離
	inline constexpr float kFallShotDistance = 11.0f; //倒れるのを映すボスの正面からの距離
	inline constexpr float kFallShotSide = 4.0f; //倒れるのを映すときに横へずらす距離
	inline constexpr float kFallShotHeight = 3.5f; //倒れるのを映すカメラの高さ

	//よろよろと痙攣
	inline constexpr float kTiredBreathTime = 0.8f; //ぜぇぜぇの1回の息の秒数
	inline constexpr float kTiredInhaleRate = 0.35f; //1回の息のうち、速く吸う割合
	inline constexpr float kTiredLean = 42.0f; //前かがみで上半身を前へ倒す度。足は曲がらないので体は下げない
	inline constexpr float kTiredBreathLean = 7.0f; //吸ったときに上半身が起きる度
	inline constexpr float kTiredBreathNod = 10.0f; //吸ったときに頭が上がる度
	inline constexpr float kTiredBreathArm = 5.0f; //吸ったときに肩が上がって腕が前へ出る度
	inline constexpr float kTiredSway = 3.0f; //ふらふら左右に揺れる度
	inline constexpr float kSteamHeadOffset = 1.5f; //湯気を出す所の、頭の付け根からの高さ

	//見上げる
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
	inline constexpr float kFallLength = 6.5f; //倒れた体の足元から頭までの長さで、柵までこれだけ空いている向きへ倒れる
	inline constexpr float kFallPlayerGap = 2.0f; //倒れた体の線からプレイヤーまで空ける長さ
	inline constexpr float kFallLift = 1.0f; //倒れきったときに持ち上げる高さで、体の厚みの半分。背中が床にうまらない
	inline constexpr int32_t kFallDirections = 16; //倒れる向きを選ぶときに調べる向きの数

	//シェーダー
	inline constexpr const char* kBossShader = "BossDefeat"; //やられたボスのパーツのシェーダー
	inline constexpr const char* kScreenShader = "DefeatScreen"; //画面のピンクのふんわりと白い光のポストエフェクト

	//ぜぇぜぇの湯気と、倒れたときの土ぼこりと、キラキラ
	inline constexpr const char* kSteamName = "BossDefeatSteam"; //頭から出るうすい湯気のパーティクルの名前
	inline constexpr const char* kSmokeName = "BossDefeatSmoke"; //倒れたときの土ぼこりのパーティクルの名前
	inline constexpr const char* kSparkleName = "BossDefeatSparkle"; //旗とわーいのキラキラのパーティクルの名前
	inline constexpr uint32_t kSteamCount = 3; //1回吐くたびに出る湯気の数
	inline constexpr uint32_t kSmokeCount = 8; //倒れたときに出る土ぼこりの数
	inline constexpr uint32_t kSparkleCount = 24; //1回のキラキラの数
	inline constexpr RyoEngine::Vector4 kSteamColorA = { 1.0f, 1.0f, 1.0f, 0.35f }; //湯気のうすい白
	inline constexpr RyoEngine::Vector4 kSteamColorB = { 0.95f, 0.92f, 1.0f, 0.2f }; //湯気のもっとうすい白
	inline constexpr RyoEngine::Vector4 kSmokeColorA = { 0.85f, 0.8f, 0.78f, 0.7f }; //土ぼこりの明るい色
	inline constexpr RyoEngine::Vector4 kSmokeColorB = { 0.95f, 0.9f, 0.92f, 0.5f }; //土ぼこりのうすい色
	inline constexpr RyoEngine::Vector4 kSparkleColorA = { 1.0f, 0.85f, 0.95f, 1.0f }; //キラキラのピンク
	inline constexpr RyoEngine::Vector4 kSparkleColorB = { 1.0f, 0.95f, 0.6f, 1.0f }; //キラキラの黄色
}
