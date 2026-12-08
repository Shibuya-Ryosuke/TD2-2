#pragma once

//戦闘中のボスを、アニメーションつきのglbのボスで動かすときの値
//秒はアニメーションの中の秒で、もらったBoss_AllMotions.glbを測った値。スタンプはあとからもらったbossStamp.glbを測った値
namespace App::BossClipConfig
{
	inline constexpr bool kEnabled = true; //戦闘中のボスをglbのボスにするか。falseなら今までの6パーツのボスに戻る
	inline constexpr const char* kModel = "Model/boss/animation/Boss_AllMotions.glb"; //12のアニメーションが入ったボスで、ジャンプとスタンプの体ごとの上下は消してある
	inline constexpr float kScale = 1.5f; //高さ4のボスを、6パーツのボスと同じ高さ6にする倍率
	inline constexpr float kBlendTime = 0.18f; //アニメーションが切りかわるときに混ぜる秒数

	//アニメーションの名前
	inline constexpr const char* kStandClip = "bossLeftHandPunch"; //待機の立ち姿に使う、最初の姿勢
	inline constexpr const char* kWalkClip = "bossWalk"; //その場で歩く
	inline constexpr const char* kJumpClip = "bossJump"; //ジャンプ
	inline constexpr const char* kRushStartClip = "bossTosshinStart"; //突進のため
	inline constexpr const char* kRushRunClip = "bossTosshin"; //突進で走る
	inline constexpr const char* kPunchClip = "bossLeftHandPunch"; //地面パンチ
	inline constexpr const char* kStampClip = "bossStamp"; //スタンプ
	inline constexpr const char* kSpikeClip = "bossDoublePunch"; //突起で、両手で地面を殴る
	inline constexpr const char* kMissileClip = "bossBlockSweep"; //ミサイルで、積み木を払う
	inline constexpr const char* kSpearClip = "bossBlockControl"; //槍の一斉射撃と中央へ跳んだあとの槍で、積み木を操作する

	//待機
	inline constexpr float kBreathSpeed = 2.2f; //息の速さ
	inline constexpr float kBreathStretch = 0.015f; //息で体が縦にのびる量

	//歩き
	inline constexpr float kWalkCyclesPerCell = 1.0f; //1マス進む間に歩きのアニメーションを何回流すか
	inline constexpr float kWalkEnd = 1.3333f; //歩きのアニメーションの長さで、最初と最後の姿勢が同じ

	//ジャンプ
	inline constexpr float kJumpTakeoff = 0.5f; //しゃがみ終えて跳ぶ秒
	inline constexpr float kJumpLanding = 1.5f; //着地する秒
	inline constexpr float kJumpEnd = 2.0f; //着地の構えから戻りきる秒
	inline constexpr float kLandTime = 0.3f; //着地してから立ち姿へ戻るまでの秒数

	//突進
	inline constexpr float kRushStartEnd = 0.8f; //ためのアニメーションの長さ
	inline constexpr float kRushRunEnd = 0.8f; //走りのアニメーションの長さで、最初と最後の姿勢が同じ
	inline constexpr float kRushMoveEpsilon = 0.001f; //突進中のボスがこれより動いたら走っていることにする

	//予告が終わる瞬間に叩く攻撃の、叩く秒と最後の秒
	inline constexpr float kPunchStrike = 1.0f; //左手パンチで地面を叩く秒
	inline constexpr float kPunchEnd = 2.0f; //左手パンチの最後の秒
	inline constexpr float kSpikeStrike = 1.2f; //両手パンチで地面を叩く秒
	inline constexpr float kSpikeEnd = 2.2f; //両手パンチの最後の秒
	inline constexpr float kMissileStrike = 1.75f; //払い終えて腕を前へのばす秒
	inline constexpr float kMissileEnd = 3.2f; //払う動きの最後の秒
	inline constexpr float kSpearStrike = 2.3f; //積み木を押し出す秒
	inline constexpr float kSpearEnd = 3.73f; //積み木を操作する動きの最後の秒

	//攻撃がアニメーションより長く続くときに、最後の秒からなめらかに混ぜて戻り、くり返し始める秒
	inline constexpr float kPunchLoopStart = 0.0f; //左手パンチ
	inline constexpr float kSpikeLoopStart = 0.0f; //両手パンチ
	inline constexpr float kMissileLoopStart = 0.0f; //払う動き
	inline constexpr float kSpearLoopStart = 0.0f; //積み木を操作する動きで、槍の一斉射撃と中央へ跳んで槍

	//スタンプ
	inline constexpr float kStampCrouchEnd = 0.55f; //しゃがみ終える秒で、予告の間にここまで進める
	inline constexpr float kStampAirPose = 1.2f; //空中の構えの秒で、跳び上がりを1回流したらここで止めて待つ
	//空中で待つ間は、空中の構えのまま両肩を回して船をこぐ動きをくり返す。falseにすると構えで止めるだけに戻る
	inline constexpr bool kStampRowEnabled = true;
	inline constexpr const char* kStampRowClip = "bossStampRow"; //空中の構えで船をこぐ動きで、glbに足したもの
	inline constexpr float kStampRowLoop = 0.8f; //船を1回こぐ秒数で、glbに足した動きの長さ
	inline constexpr float kStampFallStart = 1.66f; //落ちる動きの始まりの秒で、落ち始めたらここから流す
	inline constexpr float kStampFallHold = 2.15f; //着地の手前で待つ秒
	inline constexpr float kStampLanding = 2.21f; //着地する秒
	inline constexpr float kStampEnd = 3.1667f; //スタンプの最後の秒
	inline constexpr float kStampFallSpeed = 3.0f; //ボスがこれより速く落ちていたら落ちる動きにする
}
