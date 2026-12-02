#pragma once
#include <RyoEngine.h>

//ポーズの文字の横のプレイヤーのアイコンを、顔と左右のツインテールに分けて動かす値
namespace App::PauseIconConfig
{
	inline constexpr const char* kFolder = "Resources/ApplicationResources/UI/Pause/"; //画像の場所
	inline constexpr const char* kTitleTexture = "pose.png"; //アイコンのない「ポーズ」の文字
	inline constexpr RyoEngine::Vector2 kTitleCenter = { 899.0f, 186.5f }; //文字の画像の真ん中の画面の位置で、前の画像と同じ所

	inline constexpr const char* kFaceTexture = "playericon_face.png"; //顔
	inline constexpr const char* kLeftTwinTexture = "playericon_Ltwin.png"; //左のツインテール
	inline constexpr const char* kRightTwinTexture = "playericon_Rtwin.png"; //右のツインテール

	//3枚を重ねた絵の中で、それぞれの画像の左上と、回す軸の位置のピクセル
	inline constexpr RyoEngine::Vector2 kFaceCorner = { 33.0f, 0.0f }; //顔の画像の左上
	inline constexpr RyoEngine::Vector2 kFacePivot = { 41.0f, 70.0f }; //顔の画像の中で、首をかしげる軸のあご
	inline constexpr RyoEngine::Vector2 kLeftTwinCorner = { 2.0f, 11.0f }; //左のツインテールの画像の左上
	inline constexpr RyoEngine::Vector2 kLeftTwinPivot = { 45.0f, 15.0f }; //左のツインテールの画像の中で、頭についている所
	inline constexpr RyoEngine::Vector2 kRightTwinCorner = { 87.0f, 6.0f }; //右のツインテールの画像の左上
	inline constexpr RyoEngine::Vector2 kRightTwinPivot = { 18.0f, 18.0f }; //右のツインテールの画像の中で、頭についている所
	inline constexpr RyoEngine::Vector2 kIconCenter = { 80.0f, 65.0f }; //重ねた絵の真ん中
	inline constexpr RyoEngine::Vector2 kBodyPivot = { 80.0f, 98.0f }; //重ねた絵の中で、跳ねてつぶれるときの足もとの軸

	//前の画像に描いてあったアイコンと同じ置き方
	inline constexpr RyoEngine::Vector2 kScreenCenter = { 1195.0f, 234.0f }; //重ねた絵の真ん中の画面の位置
	inline constexpr float kScale = 1.12f; //画像に掛ける大きさ
	inline constexpr float kTilt = 12.0f; //右回りに傾ける度

	//ふだんのゆらゆら
	inline constexpr float kSwayAngle = 10.0f; //ツインテールが揺れる度
	inline constexpr float kSwaySpeed = 0.9f; //ツインテールが1秒に揺れる回数
	inline constexpr float kSwayLag = 0.6f; //右のツインテールを遅らせるラジアン
	inline constexpr float kHeadAngle = 3.0f; //首をかしげる度
	inline constexpr float kHeadSpeed = 0.45f; //首が1秒にかしげる回数

	//ときどきぴょこっと跳ねる
	inline constexpr float kHopInterval = 3.0f; //跳ねる間の秒数
	inline constexpr float kHopTime = 0.5f; //1回跳ねる秒数
	inline constexpr float kHopHeight = 14.0f; //跳ねる高さのピクセル
	inline constexpr float kHopSquash = 0.16f; //着地でつぶれる割合
	inline constexpr float kHopSquashFade = 14.0f; //つぶれが戻る速さ
	inline constexpr float kHopTwinAir = 10.0f; //跳んでいる間にツインテールが下へ垂れる度
	inline constexpr float kHopTwinKick = 25.0f; //着地でツインテールが遅れてはねる度
	inline constexpr float kHopTwinFade = 6.0f; //ツインテールのはねが収まる速さ
	inline constexpr float kHopTwinWave = 20.0f; //ツインテールのはねがゆれ返す速さ
}
