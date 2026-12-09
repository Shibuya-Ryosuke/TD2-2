#pragma once
#include <RyoEngine.h>
#include <cstdint>

//座りこんだボスをハンマーでタコ殴りにするときの、むにゅっとピカッと星とハートとキラキラの粒と、最後の1発のフィニッシュの値
namespace App::BossBeatConfig
{
	//「ぼこぼこたーいむ！」の前後にプレイヤーの正面へ回り込むカメラ
	inline constexpr float kPlayerShotFacingYaw = 180.0f; //手前の柵（-Z）を向く度数
	inline constexpr float kPlayerShotTurnTime = 0.2f; //先にプレイヤーが向きを変える秒数
	inline constexpr float kPlayerShotMoveTime = 0.55f;
	inline constexpr float kPlayerShotCloseUpStart = kPlayerShotTurnTime + kPlayerShotMoveTime;
	inline constexpr float kPlayerShotPitch = 0.34f; //正面の少し上から見下ろす角度（ラジアン）
	inline constexpr float kPlayerShotZoom = 0.29f; //吹き出しと全身が収まる広さ
	inline constexpr float kPlayerShotFocusLift = 0.62f; //画面の上に吹き出しの余白を取る
	inline constexpr float kPlayerShotDistance = 1.5f; //正面では柵より内側にカメラを寄せる

	//「ぼこぼこたーいむ！」のセリフが出たら、顔へグッと寄って両目をキランと光らせる
	inline constexpr const char* kGlintShader = "WinkGlint"; //板に光の十字のキランを描くシェーダー
	inline constexpr float kGlintDelay = 0.1f; //セリフが出てからキランと光るまでの秒数で、顔へ寄りきるころ
	inline constexpr float kGlintTime = 0.45f; //キランが出て消えるまでの秒数
	inline constexpr float kGlintSecondDelay = 0.06f; //右目のキランを左目より遅らせる秒数で、キラキランと続けて光る
	inline constexpr float kGlintSize = 0.9f; //キランの板の大きさ
	inline constexpr float kGlintCenterSide = 0.0f; //足元から見た両目のまん中の、画面の右への長さ
	inline constexpr float kGlintEyeGap = 0.7f; //左目と右目のキランの間の長さ
	inline constexpr float kGlintHeight = 2.05f; //足元から見たキランの高さで、目のあたり
	inline constexpr float kGlintForward = 0.6f; //キランを顔からカメラの方へ出す長さ
	inline constexpr float kFaceZoomRate = 0.55f; //顔へ寄ったときの映す広さで、いつものアップに対する倍率
	inline constexpr float kFaceZoomInTime = 0.12f; //セリフが出てから顔へ寄りきるまでの秒数
	inline constexpr float kFaceZoomOutTime = 0.25f; //セリフがはじけてから顔のアップをやめるまでの秒数
	inline constexpr float kFaceFocusHeight = 1.7f; //顔へ寄ったときに画面のまん中にする、足元からの高さ

	//1発ごと
	inline constexpr float kHitSquash = 0.38f; //叩かれてむにゅっとつぶれる量
	inline constexpr float kHitShake = 0.22f; //1発目に画面が揺れる強さ
	inline constexpr float kHitShakeGrow = 0.06f; //1発ごとに揺れが強くなる量
	inline constexpr int32_t kHitStars = 7; //1発目に出る星の数
	inline constexpr int32_t kHitHearts = 5; //1発目に出るハートの数
	inline constexpr int32_t kHitSparkles = 10; //1発目に出るキラキラの数
	inline constexpr int32_t kHitChips = 12; //1発目に出る光る小さな粒の数
	inline constexpr float kHitEscalate = 0.4f; //1発ごとに粒の数が1発目の何倍ずつ増えるか

	//パステルの虹色
	inline constexpr float kHueStep = 0.17f; //1発ごとに色相が進む量
	inline constexpr float kHueSpread = 0.08f; //1発の中で粒の色相がばらつく幅
	inline constexpr float kPastelSaturation = 0.45f; //パステルの鮮やかさ
	inline constexpr float kPastelValue = 1.0f; //パステルの明るさ

	//画面のふちのキラキラ
	inline constexpr const char* kEdgeShader = "EdgeSparkle"; //画面のふちを光らせてキラキラを出すポストエフェクト
	inline constexpr float kEdgeTime = 0.6f; //1発でふちが光ってから消えるまでの秒数
	inline constexpr float kEdgeFinishTime = 1.6f; //最後の1発でふちが光ってから消えるまでの秒数
	inline constexpr float kEdgeBase = 0.55f; //1発目のふちの光の強さ
	inline constexpr float kEdgeGrow = 0.09f; //1発ごとにふちの光が強くなる量

	//頭をポカッ
	inline constexpr float kBowTime = 0.35f; //コーティングが剥がれたあと、前へうなだれきるまでの秒数
	inline constexpr float kUnbowTime = 0.2f; //最後の1発で頭が起き上がるまでの秒数で、スローの間に進む
	inline constexpr float kBonkNod = 14.0f; //叩かれた頭がさらに前へかくんと下がる度
	inline constexpr float kBonkLean = 3.0f; //叩かれた上半身がさらに前へかくんと倒れる度
	inline constexpr float kHeadCenter = 0.77f; //首から頭のまん中までの長さで、倍率をかける前の長さ

	//最後の1発のフィニッシュ
	inline constexpr int32_t kFinishBurstRate = 4; //1発目の何倍の粒を出すか
	inline constexpr float kFinishTime = 1.2f; //スローで見せてからやられ演出へ移るまでの秒数
	inline constexpr float kFinishSlow = 0.25f; //スローの間の時の速さ
	inline constexpr float kFinishZoom = 0.5f; //いつもの広さに対して寄ったときの広さ
	inline constexpr float kFinishZoomTime = 0.35f; //カメラが寄りきる秒数
	inline constexpr float kFinishShake = 0.8f; //最後の1発で画面が揺れる強さ

	//星とハートとキラキラの粒
	inline constexpr const char* kPopShader = "PopShape"; //板に星とハートとキラキラを描くシェーダー
	inline constexpr float kPopSpeed = 5.5f; //粒が飛ぶ速さ
	inline constexpr float kPopUpRate = 0.9f; //飛ぶ向きを上へ寄せる割合
	inline constexpr float kPopGravity = 9.0f; //粒が落ちる重さ
	inline constexpr float kPopDrag = 1.6f; //粒が空気でゆっくりになる強さ
	inline constexpr float kPopLife = 0.9f; //粒が消えるまでの秒数
	inline constexpr float kStarSize = 0.75f; //星の大きさ
	inline constexpr float kHeartSize = 0.7f; //ハートの大きさ
	inline constexpr float kSparkleSize = 0.5f; //キラキラの大きさ
	inline constexpr float kPopGrowTime = 0.08f; //出てからぽんと大きくなるまでの秒数
	inline constexpr int32_t kMaxPops = 220; //一度に出しておける粒の数
}
