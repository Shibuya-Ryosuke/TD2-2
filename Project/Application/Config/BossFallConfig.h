#pragma once
#include <RyoEngine.h>
#include <cstdint>

//ボスが落ちて叩きつけられ、残った足場がためてプレイヤーを落とし、ハンマーの合図で足場がボスへ降って起き上がるまでの数値
namespace App::BossFallConfig
{
	//流れの秒数で、ボスが落ちてから起き上がるまで、一瞬止めるのも入れて全部で約5.5秒
	inline constexpr float kZoomInTime = 0.35f; //カメラがボスへ寄って、今の層のタイルが透けきるまでの秒数
	inline constexpr float kDropTime = 0.65f; //ボスがじたばたしながら下の層まで落ちる秒数
	inline constexpr float kSlamHoldTime = 0.35f; //ドスンのあと、寄ったまま座りこむのを見せる秒数
	inline constexpr float kWideReturnTime = 0.4f; //カメラが両方の層を映す所まで引いて、タイルが元に戻る秒数
	inline constexpr float kSettleTime = 0.2f; //跳んでいる途中だったプレイヤーが近くの足場へ着地しなおす秒数
	inline constexpr float kSettleHop = 0.3f; //着地しなおすときの山の高さ
	inline constexpr float kSpringWindupTime = 0.25f; //チュートリアルのばねと同じく、足場ごとぐっと沈んでためる秒数
	inline constexpr float kSpringWindupSink = 0.5f; //ためるときに沈む深さ
	inline constexpr float kSpringTime = 0.85f; //ボヨン！と飛んで下の層の着地点に着くまでの秒数
	inline constexpr float kSpringHeight = 8.0f; //飛ぶ山の高さ
	inline constexpr int32_t kSpringSpinTurns = 2; //飛びながら回る回数で、ちょうど回りきって飛ぶ前と同じ向きで着く
	inline constexpr float kSpringSitTime = 0.35f; //下の層に着いてから尻もちをついている秒数
	inline constexpr float kSpringFocusTime = 0.5f; //ため始めてからカメラがプレイヤーへ寄りきるまでの秒数
	inline constexpr float kSpringJiggle = 3.0f; //ボヨン！で上の層の足場がはねる強さ
	inline constexpr float kSpringShake = 0.3f; //ボヨン！で画面が揺れる強さ
	inline constexpr float kTopCollapseStep = 0.035f; //飛び立ったとき、飛び立った足場から1マス離れるごとに上の層の床が遅れて崩れる秒数
	inline constexpr float kTopCollapseMax = 0.35f; //上の層の床がいちばん遅れて崩れる秒数
	inline constexpr float kLandPause = 0.35f; //尻もちで着いたのを見せてからボスが起き上がり始めるまでの秒数
	inline constexpr float kLiftTime = 0.5f; //ドンのあとカメラが引いて、上の足場がふわっと浮く秒数
	inline constexpr float kBarrageWindow = 0.15f; //穴のとなりの足場とふつうの足場が、それぞれ全部飛び立ち終わるまでの秒数
	inline constexpr float kBarrageFlight = 0.45f; //足場が1枚ボスまで飛ぶ秒数
	inline constexpr float kBarrageGroupPause = 0.0f; //穴のとなりの足場が飛び立ち終わってからふつうの足場が飛び立つまでの秒数
	inline constexpr float kGetUpTime = 0.6f; //ボスが座りこみから立ち上がる秒数
	//コーティングが剥がれたあと、落ちた所から床のまん中へぜぇぜぇとぼとぼ歩いて座りこむ
	inline constexpr float kTrudgeRiseTime = 0.7f; //座りこみからやっとのことで立つ秒数
	inline constexpr float kTrudgeSecondsPerTile = 1.0f; //1マス歩くのにかかる秒数
	inline constexpr float kTrudgeMinWalkTime = 1.2f; //近くても歩くのにかける秒数
	inline constexpr float kTrudgeMaxWalkTime = 4.0f; //遠くても歩くのにかける秒数
	inline constexpr float kTrudgeTurnRate = 0.3f; //歩く秒数の終わりのこの割合で、座る向きへ回る
	inline constexpr float kTrudgeMinDistance = 0.1f; //まん中からこれより近ければ歩かない
	inline constexpr float kTrudgeStepSpeed = 6.0f; //すり足をふる速さで、1秒に進むラジアン
	inline constexpr float kTrudgeStepDip = 0.1f; //右足を引きずるたびに体ががくっと沈む量
	inline constexpr float kTrudgeBreathSpeed = 5.0f; //ぜぇぜぇの速さで、1秒に進むラジアン
	inline constexpr float kTrudgeWeave = 0.35f; //左右にふらつく幅
	inline constexpr float kTrudgeWeaveSpeed = 2.6f; //左右にふらつく速さで、1秒に進むラジアン
	inline constexpr float kTrudgeWeaveYawDeg = 14.0f; //ふらつく向きへ体が向く度
	inline constexpr float kTrudgeDragSurge = 0.6f; //左足でぐっと踏み出す間は速く、右足を引きずる間はおそく進む強さで、0で同じ速さ、1より小さくする
	//へとへとで頭から飛ぶ汗のしずく
	inline constexpr const char* kSweatShader = "SweatDrop"; //板に汗のしずくを描くシェーダー
	inline constexpr int32_t kSweatCount = 24; //同時に出せる汗のしずくの数
	inline constexpr int32_t kSweatPerBreath = 2; //ぜぇぜぇ吐くたびに飛ぶしずくの数
	inline constexpr int32_t kSweatPerDrag = 1; //右足を引きずり始めるたびに飛ぶしずくの数
	inline constexpr RyoEngine::Vector3 kSweatHead = { 0.0f, 0.9f, 0.1f }; //首の関節から見た、しずくが飛び出す頭の所で、倍率をかける前の長さ
	inline constexpr float kSweatSpread = 0.35f; //しずくが飛び出す所の横のばらつき
	inline constexpr float kSweatSideSpeedMin = 1.2f; //しずくが横へ飛ぶいちばんおそい速さ
	inline constexpr float kSweatSideSpeedMax = 2.4f; //しずくが横へ飛ぶいちばん速い速さ
	inline constexpr float kSweatUpSpeedMin = 2.2f; //しずくが上へ飛ぶいちばんおそい速さ
	inline constexpr float kSweatUpSpeedMax = 3.4f; //しずくが上へ飛ぶいちばん速い速さ
	inline constexpr float kSweatGravity = 9.0f; //しずくを下へ引く強さ
	inline constexpr float kSweatLife = 0.75f; //しずくが消えるまでの秒数
	inline constexpr float kSweatFadeRate = 0.35f; //消えるまでの終わりのこの割合でうすれる
	inline constexpr float kSweatSize = 0.42f; //しずくの板の大きさ
	inline constexpr float kSweatSizeRandom = 0.1f; //しずくの大きさのばらつき
	//吐くたびに口から出る白いもくもく
	inline constexpr const char* kBreathPuffName = "BossBreathPuff"; //息のもくもくのパーティクルの名前
	inline constexpr uint32_t kBreathPuffCount = 3; //1回吐くと出るもくもくの数
	inline constexpr RyoEngine::Vector3 kBreathMouth = { 0.0f, 0.45f, 0.75f }; //首の関節から見た口の所で、倍率をかける前の長さ
	inline constexpr RyoEngine::Vector4 kBreathPuffColorA = { 1.0f, 1.0f, 1.0f, 0.6f }; //もくもくの白
	inline constexpr RyoEngine::Vector4 kBreathPuffColorB = { 0.96f, 0.94f, 1.0f, 0.45f }; //もくもくのうすい白
	inline constexpr float kReturnTime = 0.6f; //カメラが下の層のいつもの映し方へ戻る秒数で、起き上がりと同時に始める

	//カメラ
	inline constexpr float kBossZoomOrthoSize = 6.5f; //ボスへ寄ったときに画面の縦の半分に映す長さ
	inline constexpr float kBossFocusHeight = 3.0f; //ボスへ寄るときに画面のまん中に来る足元からの高さ
	inline constexpr float kWideHeight = 0.5f; //上の層と下の層の両方を映すときに、上の層から下の層までのどこを映すかで0.5はまん中
	inline constexpr float kWideZoom = 1.15f; //両方の層を映すときにいつもより引く倍率
	inline constexpr float kDiveZoomOrthoSize = 4.5f; //飛んでいくプレイヤーについていくときに画面の縦の半分に映す長さ
	inline constexpr float kDiveFocusHeight = 1.2f; //プレイヤーへ寄るときに画面のまん中に来る足元からの高さ
	inline constexpr float kTileFadeAlpha = 0.0f; //落ちるのを見せる間の今の層のタイルの濃さで、0で消える
	inline constexpr float kBarrageZoomOrthoSize = 8.0f; //足場が当たるのを見せるときにボスへ寄る映す広さ
	inline constexpr float kBarrageZoomTime = 0.3f; //足場が飛び始めてからボスへ寄りきるまでの秒数

	//大事な瞬間に一瞬止める
	inline constexpr float kHitStopTime = 0.1f; //ドスンとハンマーのドンで止める秒数
	inline constexpr float kLastHitStopTime = 0.15f; //最後の1枚が当たったときに止める秒数

	//ボスのパーツ
	inline constexpr float kFaceCameraOffsetDeg = 25.0f; //座りこむときにカメラの方から少しななめを向ける度数
	inline constexpr float kSitSink = 0.85f; //座りこむときに体を下げる高さで、倍率をかける前の長さ
	inline constexpr float kBowLean = 5.0f; //タコ殴りでうなだれるときに上半身を前へ倒す度で、大きいと頭が正面のマスのプレイヤーにかぶる
	inline constexpr float kBowNod = 30.0f; //タコ殴りでうなだれるときに頭を前へ倒す度
	inline constexpr float kHurtSitSink = 0.7f; //頭を押さえて座りこむときに体を下げる高さで、投げ出した足の裏側がちょうど床に着く
	inline constexpr float kFlailSpeed = 20.0f; //落ちながら手足をじたばたさせる速さ
	inline constexpr float kHurtSwaySpeed = 3.0f; //痛そうに頭をゆらす速さ
	inline constexpr float kPoseBlendTime = 0.12f; //じたばたし始めるときと、ドスンで手足が投げ出されるまでの秒数
	inline constexpr float kHurtSettleTime = 0.24f; //手足が投げ出されてから頭を押さえて座りこむまでの秒数

	//ドスン
	inline constexpr float kSlamSquash = 0.35f; //叩きつけられて縦につぶれる量
	inline constexpr float kSlamSpringSpeed = 26.0f; //つぶれたのがぽよんと戻る速さ
	inline constexpr float kSlamSpringDamping = 7.0f; //ぽよんが収まる速さ
	inline constexpr float kSlamShake = 0.8f; //画面が揺れる強さ
	inline constexpr float kSlamJiggle = 2.0f; //下の層の床がぷるるんと揺れる強さ

	//足場が当たるたびのむぎゅ
	inline constexpr float kHitSquash = 0.18f; //足場が当たって縦につぶれる量
	inline constexpr float kLastHitSquash = 0.4f; //最後の1枚が当たったときに大きくむぎゅーっとつぶれる量
	inline constexpr float kHitFlash = 1.2f; //当たった瞬間に白く光る強さ
	inline constexpr float kHitFlashDecay = 10.0f; //白い光が消える速さ
	inline constexpr float kHitShake = 0.12f; //足場が1枚当たるごとに画面が揺れる強さ
	inline constexpr float kBarrageTargetHeight = 2.2f; //足場が飛んでいく先のボスの足元からの高さ

	//ドンのあと上の足場がいつもの見た目のままぽんっと出て、ふわっと浮く
	inline constexpr float kLiftPopTime = 0.15f; //小さい所から大きくなって出るまでの秒数
	inline constexpr float kLiftPopOvershoot = 1.7f; //出るときに少し大きくなりすぎてから戻る強さ
	inline constexpr float kLiftHeight = 0.4f; //浮く高さ
	inline constexpr float kLiftHoverHeight = 0.05f; //浮いている間にふわふわ上下する幅
	inline constexpr float kLiftHoverSpeed = 8.0f; //ふわふわの速さ
	inline constexpr float kLiftHoverPhaseStep = 1.7f; //となりの足場とふわふわをずらすラジアン

	//プレイヤーが着地する
	inline constexpr float kLandJiggle = 1.6f; //尻もちで下の層の床が揺れる強さ
	inline constexpr float kLandShake = 0.3f; //尻もちで画面が揺れる強さ

	//ハンマーで地面をドン
	inline constexpr float kHammerJiggle = 2.4f; //ドンで床がぷるるんとなる強さ
	inline constexpr float kHammerShake = 0.55f; //ドンで画面が揺れる強さ
	inline constexpr float kHammerHearts = 1.6f; //ドンで出るハートの強さ
	inline constexpr float kHammerHeartSize = 1.4f; //ドンで出るハートの大きさの倍率

	//エンジンのパーティクルで、エディターに保存した値があるとそちらが優先
	inline constexpr const char* kSlamPuffName = "BossSlamPuff"; //ボスが叩きつけられたときに足元に広がるピンクの煙
	inline constexpr const char* kHammerRingName = "HammerSlamRing"; //ハンマーのドンで地面に広がる光の輪
	inline constexpr uint32_t kSlamPuffMaxParticles = 128; //煙の最大の数
	inline constexpr uint32_t kSlamPuffCount = 28; //1回に出す煙の数
	inline constexpr float kSlamPuffRadius = 1.6f; //煙が出る輪の半径
	inline constexpr float kSlamPuffInnerRatio = 0.6f; //輪の内側の空ける割合
	inline constexpr float kSlamPuffStartScale = 0.6f; //出たときの大きさの割合
	inline constexpr float kSlamPuffEndScale = 1.4f; //消えるときの大きさの割合で、ふわっと広がる
	inline constexpr float kSlamPuffSpeedMin = 2.0f; //外へ広がる速さの最小
	inline constexpr float kSlamPuffSpeedMax = 4.5f; //外へ広がる速さの最大
	inline constexpr float kSlamPuffDrag = 3.0f; //煙が遅くなる強さ
	inline constexpr float kSlamPuffLifeMin = 0.35f; //煙が消えるまでの秒数の最小
	inline constexpr float kSlamPuffLifeMax = 0.6f; //煙が消えるまでの秒数の最大
	inline constexpr float kSlamPuffScaleMin = 0.35f; //煙の大きさの最小
	inline constexpr float kSlamPuffScaleMax = 0.7f; //煙の大きさの最大
	inline constexpr RyoEngine::Vector4 kSlamPuffColorA = { 1.0f, 0.78f, 0.88f, 0.55f }; //淡いピンクの煙
	inline constexpr RyoEngine::Vector4 kSlamPuffColorB = { 1.0f, 0.95f, 0.98f, 0.45f }; //白っぽい煙
	inline constexpr float kSlamPuffIntensity = 1.0f; //煙の明るさで、まぶしくしない
	inline constexpr uint32_t kHammerRingMaxParticles = 128; //光の輪の最大の数
	inline constexpr uint32_t kHammerRingCount = 36; //1回に出す光の数
	inline constexpr float kHammerRingRadius = 0.4f; //光が出る輪の半径
	inline constexpr float kHammerRingSpeedMin = 5.0f; //外へ広がる速さの最小
	inline constexpr float kHammerRingSpeedMax = 6.0f; //外へ広がる速さの最大
	inline constexpr float kHammerRingDrag = 4.0f; //光が遅くなる強さ
	inline constexpr float kHammerRingLifeMin = 0.3f; //光が消えるまでの秒数の最小
	inline constexpr float kHammerRingLifeMax = 0.4f; //光が消えるまでの秒数の最大
	inline constexpr float kHammerRingScaleMin = 0.18f; //光の大きさの最小
	inline constexpr float kHammerRingScaleMax = 0.28f; //光の大きさの最大
	inline constexpr float kHammerRingEndScale = 0.4f; //消えるときの大きさの割合
	inline constexpr RyoEngine::Vector4 kHammerRingColorA = { 1.0f, 0.35f, 0.68f, 0.8f }; //濃いピンク
	inline constexpr RyoEngine::Vector4 kHammerRingColorB = { 1.0f, 0.8f, 0.92f, 0.9f }; //淡いピンク
	inline constexpr float kHammerRingIntensity = 1.6f; //光の明るさ
	inline constexpr float kParticleLift = 0.15f; //床に埋まらないように上げる高さ
}
