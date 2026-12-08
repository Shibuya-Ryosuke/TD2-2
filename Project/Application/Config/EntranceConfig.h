#pragma once
#include <RyoEngine.h>
#include <cstdint>

//ゲームの始まりのボスの登場で、胴体が落ちてきてぷるぷる、頭と両手と両足が降ってきて1つずつガシャンと合体し、威嚇する
namespace App::EntranceConfig
{
	//胴体が落ちてくる
	inline constexpr float kTorsoHeight = 22.0f; //胴体が落ち始める高さ
	inline constexpr float kTorsoFallTime = 1.0f; //胴体が床に着くまでの秒数
	inline constexpr float kTorsoTumble = 200.0f; //落ちながら回る度
	inline constexpr float kImpactShake = 0.9f; //胴体がドスンと着いたときに画面が揺れる強さ
	inline constexpr float kImpactJiggle = 2.2f; //胴体がドスンと着いたときに足場が揺れる強さ
	inline constexpr float kImpactSquash = 0.35f; //ドスンで胴体が縦につぶれる量
	inline constexpr float kSquashRecover = 6.0f; //つぶれが戻る速さ

	//胴体がぷるぷる震える
	inline constexpr float kTrembleTime = 1.0f; //震えている秒数
	inline constexpr float kTrembleDistance = 0.07f; //震える幅
	inline constexpr float kTrembleSpeed = 38.0f; //震える速さ

	//頭と両手と両足が降ってきてバタンと倒れる
	inline constexpr float kPartHeight = 14.0f; //パーツが落ち始める高さ
	inline constexpr float kPartFallTime = 0.55f; //パーツが床に着くまでの秒数
	inline constexpr float kPartInterval = 0.15f; //次のパーツが落ち始めるまでの秒数
	inline constexpr float kPartShake = 0.22f; //パーツがバタンと着いたときに画面が揺れる強さ
	inline constexpr float kPartJiggle = 0.6f; //パーツがバタンと着いたときに足場が揺れる強さ
	inline constexpr float kRainWait = 0.35f; //全部が着いてから合体し始めるまでの秒数

	//1つずつガシャンと合体する。両足、両腕、頭の順
	inline constexpr float kAttachTime = 0.42f; //1つが飛んでいってつながるまでの秒数
	inline constexpr float kHeadAttachTime = 0.6f; //頭が飛んでいってつながるまでの秒数
	inline constexpr float kAttachGap = 0.08f; //つながってから次が飛び始めるまでの秒数
	inline constexpr float kAttachArc = 1.6f; //飛んでいくときに山なりに上がる高さ
	inline constexpr float kAttachSpin = 360.0f; //飛んでいく間に回る度
	inline constexpr float kAttachShake = 0.25f; //つながったときに画面が揺れる強さ
	inline constexpr float kHeadShake = 0.55f; //頭がつながったときに画面が揺れる強さ
	inline constexpr float kAttachFlash = 0.8f; //つながったときに白く光る強さ
	inline constexpr float kFlashFade = 4.0f; //白い光が消えていく速さ
	inline constexpr float kAttachSquash = 0.12f; //つながったときに体が縦につぶれる量

	//ほえて、足踏みして、プレイヤーを指さして威嚇する。全部で4秒
	inline constexpr float kRoarTime = 2.0f; //両腕を広げて胸をそらしてほえる秒数
	inline constexpr float kRoarBlendTime = 0.3f; //ほえる姿勢になるまでの秒数
	inline constexpr float kRoarShake = 0.45f; //ほえ始めたときに画面が揺れる強さ
	inline constexpr float kRoarRumble = 0.15f; //ほえている間に揺らし直す強さ
	inline constexpr float kRoarRumbleInterval = 0.4f; //ほえている間に揺らし直す間の秒数
	inline constexpr float kStompTime = 1.2f; //足踏みの秒数
	inline constexpr int32_t kStompCount = 2; //足踏みでドスンと下ろす回数で、左から交互
	inline constexpr float kStompBlendTime = 0.25f; //ほえる姿勢から足踏みの構えになるまでの秒数
	inline constexpr float kStompLandRate = 0.7f; //1歩の中で足を下ろしきる所の割合
	inline constexpr float kStompDropRate = 0.12f; //1歩の中で足を一気に下ろす長さの割合
	inline constexpr float kStompLegLift = 60.0f; //足を上げる度
	inline constexpr float kStompRoll = 10.0f; //上げた足と反対へ体を傾ける度
	inline constexpr float kStompShake = 0.4f; //ドスンで画面が揺れる強さ
	inline constexpr float kStompJiggle = 1.4f; //ドスンで足場がぷるんとなる強さ
	inline constexpr float kPointTime = 0.8f; //指さす秒数
	inline constexpr float kPointBlendTime = 0.15f; //腕を突き出しきるまでの秒数
	inline constexpr float kPointOvershoot = 14.0f; //突き出した勢いで行きすぎる度
	inline constexpr float kPointShake = 0.2f; //指さしたときに画面が揺れる強さ

	//登場のあとにしゃべるときの動き
	inline constexpr float kTalkBlendTime = 0.2f; //セリフが変わったときに次の動きの姿勢になるまでの秒数
	inline constexpr float kTalkLineShake = 0.15f; //セリフが変わったときに画面が揺れる強さ
	inline constexpr float kShockHopTime = 0.45f; //「あーーっ！？」でびっくりして跳ねている秒数
	inline constexpr float kShockHopHeight = 0.9f; //びっくりして跳ねる高さ
	inline constexpr float kShockLandShake = 0.3f; //跳ねて着いたときに画面が揺れる強さ
	inline constexpr float kShockLandJiggle = 1.0f; //跳ねて着いたときに足場がぷるんとなる強さ
	inline constexpr float kPointJabSpeed = 8.0f; //「そこのピンクボール！」で指をぐいぐい突き出す速さ
	inline constexpr float kPointJab = 15.0f; //指を突き出す度
	inline constexpr float kRageArmSpeed = 12.0f; //「ゆるさないぞ！！」で両腕を交互に振り上げる速さ
	inline constexpr float kRageArmSwing = 25.0f; //両腕を振り上げる度
	inline constexpr float kRageStompTime = 0.35f; //地団駄で1歩踏むのにかける秒数
	inline constexpr float kRageLegLift = 40.0f; //地団駄で足を上げる度
	inline constexpr float kRageStompShake = 0.2f; //地団駄で画面が揺れる強さ
	inline constexpr float kRageStompJiggle = 0.8f; //地団駄で足場がぷるんとなる強さ

	//しゃべり終えてプレイヤーがしゃべっている間も、赤いまま湯気を吹き、こぶしをふるわせてぷんぷんし、ときどき足をドンと踏む
	inline constexpr float kFumeTremble = 38.0f; //体とこぶしが小刻みにふるえる速さ
	inline constexpr float kFumeTrembleAngle = 3.0f; //ふるえる度
	inline constexpr float kFumeArmForward = 20.0f; //下げた両腕を前へ出す度
	inline constexpr float kFumeArmOut = 25.0f; //下げた両腕を外へ開く度
	inline constexpr float kFumeLean = 8.0f; //上半身を前へ倒す度
	inline constexpr float kFumeHeadNod = 10.0f; //頭を下げてプレイヤーをにらむ度
	inline constexpr float kFumeStompInterval = 1.4f; //足を踏む間の秒数
	inline constexpr float kFumeStompTime = 0.35f; //足を上げて踏むまでの秒数
	inline constexpr float kFumeLegLift = 35.0f; //踏む足を上げる度
	inline constexpr float kFumeStompShake = 0.08f; //踏んだときに画面が揺れる強さ
	inline constexpr float kFumeStompJiggle = 0.4f; //踏んだときに足場がぷるんとなる強さ
}
