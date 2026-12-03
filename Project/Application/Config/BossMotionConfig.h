#pragma once
#include <RyoEngine.h>

//パーツに分けたボスを、ボスの動きに合わせてSRTで動かす値で、角度は度
namespace App::BossMotionConfig
{
	inline constexpr float kBlendSpeed = 16.0f; //姿勢が目当ての姿勢へ寄っていく速さ

	//待機は息をする
	inline constexpr float kBreathSpeed = 2.2f; //息の速さ
	inline constexpr float kBreathStretch = 0.015f; //息で体が縦にのびる量

	//歩きは足を交互に出して、手を勢いよく振る
	inline constexpr float kWalkSteps = 2.0f; //1マス進む間の歩数
	inline constexpr float kWalkLeg = 32.0f; //足を前後へ振る角度
	inline constexpr float kWalkArm = 60.0f; //腕を前後へ振る角度
	inline constexpr float kWalkTwist = 10.0f; //上半身をひねる角度
	inline constexpr float kWalkBob = 0.14f; //1歩ごとに体が上下する高さ

	//ジャンプはかがんでから立ち幅跳びのように跳んで、空中は万歳
	inline constexpr float kLeapCrouchRate = 0.14f; //跳びの進み具合のうち、かがむまでの割合
	inline constexpr float kLeapLaunchRate = 0.28f; //跳びの進み具合のうち、万歳になりきるまでの割合
	inline constexpr float kLeapLandRate = 0.82f; //跳びの進み具合のうち、着地の構えを始める割合
	inline constexpr float kLeapCrouchSquash = 0.18f; //かがんだときに縦につぶれる量
	inline constexpr float kLandSquash = 0.22f; //着地で縦につぶれる量
	inline constexpr float kLandTime = 0.3f; //着地のつぶれと構えが戻るまでの秒数

	//突進は前かがみで足をダダダとならして、突っ走る
	inline constexpr float kRushStompSpeed = 14.0f; //ためるときに足をならす速さ
	inline constexpr float kRushRunSpeed = 16.0f; //走るときに足を回す速さ
	inline constexpr float kRushRecoverTime = 0.4f; //止まってから起き上がるまでの秒数
	inline constexpr float kRushMoveEpsilon = 0.001f; //突進中のボスがこれより動いたら走っていることにする

	//地面パンチは振りかぶって、予告が終わる瞬間に片手で地面を思いきり叩く
	inline constexpr float kPunchSnapRate = 0.85f; //予告のうち、叩きに入る割合
	inline constexpr float kPunchHoldTime = 0.45f; //叩いた構えのまま止まる秒数
	inline constexpr float kPunchRecoverTime = 0.45f; //立ち姿に戻る秒数
	inline constexpr float kPunchSquash = 0.2f; //叩いた瞬間に縦につぶれる量

	//スタンプは跳び上がって座禅で浮き、落ちるときは片手パンチの構え
	inline constexpr float kStampRiseTime = 0.35f; //かがんで跳び上がるまでの秒数
	inline constexpr float kFloatBobSpeed = 2.0f; //浮いている間に上下する速さ
	inline constexpr float kFloatBob = 0.18f; //浮いている間に上下する高さ
	inline constexpr float kFloatFlapSpeed = 16.0f; //浮いている間に腕をぱたぱたさせる速さ
	inline constexpr float kFloatArmOut = 60.0f; //ぱたぱたのまん中の、腕を横へ開く度
	inline constexpr float kFloatFlap = 45.0f; //腕を上下にぱたぱたさせる度
	inline constexpr float kFloatArmForward = 20.0f; //ぱたぱたのまん中の、腕を前へ出す度
	inline constexpr float kFloatRow = 25.0f; //空をこぐように腕を前後へ回す度
	inline constexpr float kFloatKickSpeed = 11.0f; //足を交互にばたつかせる速さ
	inline constexpr float kFloatLegForward = 20.0f; //ばたつかせるまん中の、足を前へ出す度
	inline constexpr float kFloatKick = 25.0f; //足をばたつかせる度
	inline constexpr float kStampFallSpeed = 3.0f; //これより速く落ちていたら、落ちる構えにする

	//突起とミサイルと槍は、ゆらゆら揺れながら両手を上げて魔法を唱える
	inline constexpr float kCastSwaySpeed = 2.2f; //体を左右へ揺らす速さ
	inline constexpr float kCastSway = 9.0f; //体を左右へ揺らす角度
	inline constexpr float kCastArmWave = 10.0f; //上げた手をゆらす角度
}
