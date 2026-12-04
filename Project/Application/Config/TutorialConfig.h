#pragma once
#include <RyoEngine.h>
#include <cstdint>

//ゲームの最初のチュートリアルの数値で、空から降ってきて足場を壊し、壊した足場がぽっと戻るまで
namespace App::TutorialConfig
{
	inline constexpr int32_t kStartX = 2; //プレイヤーが降ってくるマスで、ボスが降りてくるマスから少し離す
	inline constexpr int32_t kStartZ = 2;

	//タイトルから来たプレイヤーをじたばた空から落として尻もち、通常のカメラに戻す
	inline constexpr float kIntroHeight = 10.4f;
	inline constexpr float kIntroFallTime = 1.25f;
	inline constexpr float kIntroPullBackTime = 1.10f;
	inline constexpr float kIntroSitTime = 0.45f;
	inline constexpr float kIntroOrthoSize = 3.8f;
	inline constexpr float kIntroPitch = -0.23f;
	inline constexpr float kIntroCameraLead = 5.2f;
	inline constexpr float kIntroFocusHeight = 0.9f;
	inline constexpr float kIntroLandJiggle = 1.6f; //尻もちで足場が揺れる強さ
	inline constexpr float kIntroLandShake = 0.3f; //尻もちで画面が揺れる強さ

	//足場を壊す。壊すたびに床がだんだん強く揺れる
	inline constexpr int32_t kBreakCount = 5; //壊した足場が戻ってボスが来るまでに壊す数
	inline constexpr float kBreakJiggle = 0.5f; //1つ目を壊したときに床が揺れる強さで、壊した数だけ掛ける
	inline constexpr float kBreakShake = 0.06f; //1つ目を壊したときに画面が揺れる強さで、壊した数だけ掛ける

	//決まった数を壊したら、着地して足場がボヨンとなって降ってきた所へ飛ばし、壊した足場が落ちきるのを待って、壊した順にぽっと戻す
	inline constexpr float kSpringDelay = 0.25f; //着地してハンマーをしまってからボヨンとなるまでの秒数
	inline constexpr float kTrappedDelay = 0.6f; //決まった数を壊す前に動けなくなってから、ボヨンと飛ばすまでの秒数
	inline constexpr float kRegrowDelay = 0.35f; //落ちきってから戻し始めるまでの秒数
	inline constexpr float kRegrowInterval = 0.14f; //1つ戻してから次を戻し始めるまでの秒数
	inline constexpr float kRegrowPopTime = 0.35f; //小さい所から元の大きさになるまでの秒数
	inline constexpr float kRegrowOvershoot = 2.2f; //元の大きさより大きくなって戻る強さ
	inline constexpr float kRegrowJiggle = 0.8f; //戻ったときにまわりがぷるんとなる強さ
	inline constexpr float kRegrowAfterTime = 0.4f; //全部戻ってからボスが来るまでの秒数

	//穴に落ちたら下でボヨンとはね返して、決まった所へ尻もちで戻す
	inline constexpr float kLaunchWindupTime = 0.3f; //足場がぐっと沈んでためる秒数
	inline constexpr float kLaunchWindupSink = 0.5f; //ためるときに沈む深さ
	inline constexpr float kLaunchTime = 1.1f; //吹っ飛んでいる秒数
	inline constexpr float kLaunchHeight = 8.0f; //吹っ飛ぶ高さ
	inline constexpr int32_t kLaunchSpinTurns = 2; //吹っ飛びながら回る回数で、ちょうど回りきって向いていた方を向いて着く
	inline constexpr float kLaunchJiggle = 3.0f; //ボヨン！で足場がはねる強さ
	inline constexpr float kLaunchLandJiggle = 1.6f; //尻もちで足場が揺れる強さ
	inline constexpr float kLaunchShake = 0.3f; //ボヨン！と尻もちで画面が揺れる強さ
	inline constexpr float kLaunchSitTime = 0.45f; //戻ってから尻もちをついている秒数
	inline constexpr float kRescueDropTime = 0.7f; //穴に落ちてから下ではね返されるまでの秒数
	inline constexpr float kRescueDropDepth = 9.0f; //穴に落ちて下ではね返されるまでに落ちる深さ
}
