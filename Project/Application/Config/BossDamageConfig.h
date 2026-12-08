#pragma once
#include <RyoEngine.h>
#include <cstdint>

//ボスが下の層へ落ちてドスンとダメージを受けた瞬間の、赤白の点滅とダメージの数字と星と積み木のかけら
namespace App::BossDamageConfig
{
	//ボスが赤と白に交互にチカチカ光る
	inline constexpr float kBlinkTime = 0.8f; //チカチカしている秒数
	inline constexpr float kBlinkInterval = 0.07f; //赤と白を入れかえる秒数
	inline constexpr float kBlinkPower = 1.4f; //光る強さで、だんだん弱まる
	inline constexpr RyoEngine::Vector3 kBlinkRed = { 1.0f, 0.12f, 0.1f }; //赤く光る色
	inline constexpr RyoEngine::Vector3 kBlinkWhite = { 1.0f, 1.0f, 1.0f }; //白く光る色

	//ダメージの数字が頭の上にポンと飛び出す
	inline constexpr const char* kDigitFolder = "Resources/ApplicationResources/UI/Number/"; //0.pngから9.pngがあるフォルダ
	inline constexpr int32_t kMaxDigits = 5; //出せる桁の数
	inline constexpr float kHeadHeight = 6.5f; //数字を出す、ボスの足元からの高さ
	inline constexpr float kDigitScale = 0.65f; //数字の絵の大きさの倍率
	inline constexpr float kDigitSpacing = 120.0f; //数字と数字の間のピクセルで、となりの数字と重ならないくらい
	inline constexpr RyoEngine::Vector4 kDigitColor = { 1.0f, 0.82f, 0.2f, 1.0f }; //数字の色で、こい黄色
	inline constexpr RyoEngine::Vector4 kShadowColor = { 0.75f, 0.1f, 0.15f, 1.0f }; //数字のうしろに重ねる影の色で、こい赤
	inline constexpr RyoEngine::Vector2 kShadowOffset = { 6.0f, 6.0f }; //影をずらすピクセル
	inline constexpr float kPopTime = 0.12f; //大きく飛び出すまでの秒数
	inline constexpr float kPopScale = 1.6f; //飛び出したときの大きさ
	inline constexpr float kSpringSpeed = 20.0f; //飛び出したあとにぷるんと揺れる速さ
	inline constexpr float kSpringDamping = 6.0f; //ぷるんが収まる速さ
	inline constexpr float kRise = 70.0f; //見せている間に上へ上がるピクセル
	inline constexpr float kShowTime = 1.2f; //消え始めるまでの秒数
	inline constexpr float kFadeTime = 0.35f; //消えるまでの秒数

	//残り時間のボーナスの+の数字がポンと出て、上のタイマーから小さい時計が飛んできて横に着く
	//しっかり見せてからダメージの数字へ吸いこまれ、数字が増える。増えきるまでカメラはボスに寄ったまま
	inline constexpr const char* kClockTexture = "Resources/ApplicationResources/UI/InGame/timerbase.png"; //時計の絵
	inline constexpr const char* kPlusTexture = "Resources/ApplicationResources/UI/InGame/plus.png"; //+の絵
	inline constexpr int32_t kMaxBonusDigits = 4; //ボーナスの数字の桁の数
	inline constexpr float kBonusDelay = 0.15f; //ダメージの数字が出てから+の数字が出るまでの秒数
	inline constexpr float kBonusPopScale = 1.5f; //+の数字が飛び出したときの大きさ
	inline constexpr float kClockLaunchDelay = 0.1f; //+の数字が出てから、タイマーから時計が飛び出すまでの秒数
	inline constexpr float kClockFlyTime = 0.3f; //時計がタイマーから+の横まで飛ぶ秒数
	inline constexpr float kClockSpawnRate = 0.85f; //飛び出す時計の、タイマーに対する大きさで、一回り小さい
	inline constexpr float kClockLaunchPop = 0.3f; //飛び出した瞬間にぷくっとふくらむ量
	inline constexpr float kClockLaunchPopTime = 0.12f; //ぷくっとふくらんで戻る秒数
	inline constexpr float kClockArc = 160.0f; //飛ぶ道を横へふくらませるピクセル
	inline constexpr float kClockSpinTurns = 1.0f; //飛ぶ間に回る回数
	inline constexpr float kClockLandScale = 1.4f; //着いたときに時計と+の数字がもう一度ふくらむ大きさ
	inline constexpr float kBonusHoldTime = 0.25f; //時計が着いてから、ダメージの数字へ飛ばすまでの秒数
	inline constexpr float kBonusFlyTime = 0.15f; //時計と+の数字がダメージの数字へ飛ぶ秒数
	inline constexpr float kBonusFlyShrink = 0.6f; //飛びながら小さくなる割合
	inline constexpr float kCountTime = 0.25f; //吸いこまれてから数字が増えきるまでの秒数
	inline constexpr float kRepopScale = 1.35f; //吸いこんだときにダメージの数字がもう一度ふくらむ大きさ
	inline constexpr float kAfterCountTime = 0.4f; //増えきってから消え始めるまでの秒数
	inline constexpr float kCameraAfterCount = 0.08f; //増えきってからカメラが引き始めるまでの秒数
	inline constexpr RyoEngine::Vector2 kBonusOffset = { -130.0f, -120.0f }; //ボーナスの+の、ダメージの数字のまん中からのずれ
	inline constexpr RyoEngine::Vector2 kClockOffset = { -100.0f, 0.0f }; //時計の、+からのずれで、ボーナスの大きさといっしょに縮む
	inline constexpr float kClockScale = 0.5f; //着いた時計の絵の大きさの倍率
	inline constexpr float kBonusDigitScale = 0.4f; //+とボーナスの数字の絵の大きさの倍率
	inline constexpr float kBonusDigitSpacing = 110.0f; //+と数字、数字と数字の間で、絵の大きさの倍率をかける前のピクセル
	inline constexpr RyoEngine::Vector4 kBonusColor = { 1.0f, 1.0f, 1.0f, 1.0f }; //+とボーナスの数字の色で、白
	inline constexpr RyoEngine::Vector4 kBonusShadowColor = { 0.95f, 0.35f, 0.6f, 1.0f }; //+とボーナスの数字のうしろの影の色で、ピンク
	inline constexpr RyoEngine::Vector2 kBonusShadowOffset = { 4.0f, 4.0f }; //ボーナスの影をずらすピクセル

	//ぶつかった所から積み木のかけらがはじけ飛ぶ
	inline constexpr int32_t kChipCount = 12; //かけらの数
	inline constexpr float kChipMinSize = 0.25f; //かけらのいちばん小さい大きさ
	inline constexpr float kChipMaxSize = 0.45f; //かけらのいちばん大きい大きさ
	inline constexpr float kChipLift = 1.0f; //かけらが出る、足元からの高さ
	inline constexpr float kChipMinSpeed = 4.0f; //外へ飛ぶいちばん遅い速さ
	inline constexpr float kChipMaxSpeed = 7.5f; //外へ飛ぶいちばん速い速さ
	inline constexpr float kChipMinUp = 5.0f; //上へ飛ぶいちばん遅い速さ
	inline constexpr float kChipMaxUp = 9.0f; //上へ飛ぶいちばん速い速さ
	inline constexpr float kChipGravity = 22.0f; //かけらにかかる重力
	inline constexpr float kChipSpin = 540.0f; //かけらが回るいちばん速い1秒の度
	inline constexpr float kChipLife = 1.3f; //かけらが消えるまでの秒数
	inline constexpr float kChipShrinkTime = 0.3f; //最後に小さくなって消える秒数

	//ぶつかった所から星がはじける
	inline constexpr const char* kStarName = "BossDamageStars"; //星のパーティクルの名前
	inline constexpr float kStarHeight = 2.5f; //星が出る、足元からの高さ
	inline constexpr uint32_t kStarCount = 16; //星の数
	inline constexpr float kStarRadius = 0.8f; //星が出る球の大きさ
	inline constexpr float kStarSpeedMin = 4.0f; //星が飛ぶいちばん遅い速さ
	inline constexpr float kStarSpeedMax = 8.0f; //星が飛ぶいちばん速い速さ
	inline constexpr float kStarDrag = 2.5f; //星が止まっていく強さ
	inline constexpr float kStarLifeMin = 0.6f; //星が消えるいちばん早い秒数
	inline constexpr float kStarLifeMax = 0.9f; //星が消えるいちばん遅い秒数
	inline constexpr float kStarScaleMin = 0.35f; //星のいちばん小さい大きさ
	inline constexpr float kStarScaleMax = 0.6f; //星のいちばん大きい大きさ
	inline constexpr float kStarSpin = 360.0f; //星が回る1秒の度
	inline constexpr RyoEngine::Vector4 kStarColorA = { 1.0f, 0.88f, 0.3f, 1.0f }; //黄色い星
	inline constexpr RyoEngine::Vector4 kStarColorB = { 1.0f, 1.0f, 1.0f, 1.0f }; //白い星
	inline constexpr float kStarIntensity = 1.2f; //星の明るさで、少しだけ光る
}
