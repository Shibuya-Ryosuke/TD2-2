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
}
