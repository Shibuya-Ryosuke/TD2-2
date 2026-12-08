#pragma once
#include <RyoEngine.h>
#include <array>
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
	inline constexpr float kDigitGap = 16.0f; //となりの数字の、色がついた所どうしのすきまのピクセルで、大きさの倍率をかける前
	//0から9の絵で色がついている所の左はしと右はしで、絵ごとに字の太さも置き場所もちがうので、これで字そのものの幅と真ん中を合わせて並べる
	inline constexpr std::array<float, 10> kDigitInkLeft = { 47.0f, 58.0f, 66.0f, 63.0f, 44.0f, 44.0f, 41.0f, 44.0f, 44.0f, 41.0f };
	inline constexpr std::array<float, 10> kDigitInkRight = { 155.0f, 124.0f, 161.0f, 158.0f, 156.0f, 145.0f, 152.0f, 158.0f, 152.0f, 152.0f };
	inline constexpr float kDigitImageWidth = 200.0f; //数字の絵の横のピクセル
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

	//ドスンのあと、頭の上に「100×1.35+30」と式を1つずつポンと並べる
	//×1.35の上には右下の防御低下ゲージから飛んできた盾、+30の上には上のタイマーから飛んできた時計を浮かべる
	//並びきったら式をまん中へ吸いこみ、合計を大きな所から上から叩きつけて、着いた瞬間に時間を一瞬止めてドン！と揺らす。合計が出たあと少しまでカメラはボスに寄ったまま
	inline constexpr const char* kKakeTexture = "Resources/ApplicationResources/UI/InGame/kake.png"; //×の絵
	inline constexpr const char* kPlusTexture = "Resources/ApplicationResources/UI/InGame/plus.png"; //+の絵
	inline constexpr const char* kDotTexture = "Resources/ApplicationResources/UI/Loading/loading_dot.png"; //小数の点の丸い絵
	inline constexpr const char* kClockTexture = "Resources/ApplicationResources/UI/InGame/timerbase.png"; //時計の絵
	inline constexpr const char* kShieldTexture = "Resources/ApplicationResources/UI/InGame/shield.png"; //式に浮かべる盾の絵で、ゲージの半透明の盾より濃くて何の倍率かわかりやすい
	inline constexpr int32_t kFormulaMaxDigits = 4; //式のそれぞれの数字の桁の数
	inline constexpr float kFormulaLift = 40.0f; //式を出す、ボスの頭の上の点からさらに上へのピクセル
	inline constexpr float kTermScale = 0.6f; //式の数字と記号の絵の大きさの倍率
	inline constexpr float kGlyphGap = 26.0f; //式の数字と記号の、色がついた所どうしのすきまのピクセルで、絵の大きさの倍率をかける前
	inline constexpr float kDotGap = 10.0f; //小数の点とその両どなりの数字のすきまのピクセルで、絵の大きさの倍率をかける前
	inline constexpr float kKakeInkLeft = 33.0f; //×の絵で色がついている所の左はし
	inline constexpr float kKakeInkRight = 172.0f; //×の絵で色がついている所の右はし
	inline constexpr float kPlusInkLeft = 16.0f; //+の絵で色がついている所の左はし
	inline constexpr float kPlusInkRight = 181.0f; //+の絵で色がついている所の右はし
	inline constexpr float kSignImageWidth = 200.0f; //×と+の絵の横のピクセル
	inline constexpr float kDotInkLeft = 13.0f; //点の絵で色がついている所の左はし
	inline constexpr float kDotInkRight = 35.0f; //点の絵で色がついている所の右はし
	inline constexpr float kDotImageWidth = 52.0f; //点の絵の横のピクセル
	inline constexpr RyoEngine::Vector4 kDotTint = { 1.0f, 255.0f / 153.0f, 255.0f / 208.0f, 1.0f }; //点の絵のピンクを打ち消して白にする色で、式の色にかける
	inline constexpr float kDotRate = 1.5f; //小数の点の絵の大きさで、式の大きさに対する倍率
	inline constexpr float kDotDrop = 55.0f; //小数の点を数字のまん中から下げる長さで、式の大きさをかける前のピクセル
	inline constexpr float kKakeRate = 0.72f; //×の絵の大きさの倍率で、見た目の幅を数字にそろえる
	inline constexpr float kPlusRate = 0.6f; //+の絵の大きさの倍率で、見た目の幅を数字にそろえる
	inline constexpr float kGlyphHeight = 160.0f; //数字と記号の見た目の高さで、絵の大きさの倍率をかける前のピクセル
	inline constexpr float kIconLift = 110.0f; //盾と時計を浮かべる、式の上へのピクセル
	inline constexpr float kShieldScale = 0.66f; //着いた盾の大きさの倍率
	inline constexpr float kClockScale = 0.58f; //着いた時計の大きさの倍率
	inline constexpr float kShieldHeight = 170.0f; //盾の絵の高さ
	inline constexpr float kClockHeight = 191.0f; //時計の絵の高さ
	inline constexpr float kSafeTop = 250.0f; //式と合計のいちばん上をこれより下にして、上のHPゲージやタイマーにかぶらないようにする画面の高さ
	inline constexpr float kTermStep = 0.4f; //式のかたまりを1つずつ出す間の秒数
	inline constexpr float kTermPopScale = 1.6f; //式のかたまりがポンと出たときの大きさ
	inline constexpr float kIconLaunchDelay = 0.1f; //かたまりが出てから、ゲージやタイマーから盾や時計が飛び出すまでの秒数
	inline constexpr float kIconFlyTime = 0.3f; //盾や時計がかたまりの上まで飛ぶ秒数
	inline constexpr float kIconSpawnRate = 0.85f; //飛び出す盾や時計の、もとの絵に対する大きさで、一回り小さい
	inline constexpr float kIconLaunchPop = 0.3f; //飛び出した瞬間にぷくっとふくらむ量
	inline constexpr float kIconLaunchPopTime = 0.12f; //ぷくっとふくらんで戻る秒数
	inline constexpr float kIconArc = 160.0f; //飛ぶ道を横へふくらませるピクセル
	inline constexpr float kIconSpinTurns = 1.0f; //飛ぶ間に回る回数
	inline constexpr float kGaugeFlashTime = 0.35f; //盾が飛び出したときに、右下の防御低下ゲージがピカッと光って戻る秒数
	inline constexpr float kGaugeFlashBrightness = 1.8f; //防御低下ゲージがいちばん光ったときの明るさ
	inline constexpr float kIconLandScale = 1.4f; //着いたときに盾や時計とかたまりがもう一度ふくらむ大きさ
	inline constexpr float kMergeHold = 0.3f; //式が並びきってから、まん中へ吸いこみ始めるまでの秒数
	inline constexpr float kMergeTime = 0.18f; //式がまん中へ吸いこまれる秒数
	inline constexpr float kMergeShrink = 0.7f; //吸いこまれながら小さくなる割合
	inline constexpr float kTotalScale = 1.56f; //合計の数字の大きさで、ふつうのダメージの数字に対する倍率
	inline constexpr float kTotalSlamScale = 3.5f; //合計が出た瞬間の大きさで、ここから上から叩きつけるように縮む
	inline constexpr float kTotalSlamTime = 0.12f; //合計が叩きつけられて着くまでの秒数
	inline constexpr float kTotalSlamAlpha = 0.4f; //合計が出た瞬間の濃さで、着くまでに濃くなる
	inline constexpr float kTotalLandSquash = 1.25f; //着いたあとにぼよんとはねる大きさ
	inline constexpr float kTotalHitStop = 0.08f; //合計が着いた瞬間に時間を止める秒数
	inline constexpr float kTotalShake = 0.6f; //合計が着いたときの画面の揺れ
	inline constexpr float kCameraAfterTotal = 0.8f; //合計が出てからカメラが引き始めるまでの秒数
	inline constexpr RyoEngine::Vector4 kRateColor = { 1.0f, 1.0f, 1.0f, 1.0f }; //×と倍率の数字の色で、白
	inline constexpr RyoEngine::Vector4 kRateShadowColor = { 0.85f, 0.15f, 0.3f, 1.0f }; //×と倍率の数字の影の色で、赤むらさき
	inline constexpr RyoEngine::Vector4 kBonusColor = { 1.0f, 1.0f, 1.0f, 1.0f }; //+とボーナスの数字の色で、白
	inline constexpr RyoEngine::Vector4 kBonusShadowColor = { 0.95f, 0.35f, 0.6f, 1.0f }; //+とボーナスの数字の影の色で、ピンク
	inline constexpr RyoEngine::Vector2 kTermShadowOffset = { 4.0f, 4.0f }; //式の影をずらすピクセル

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
