#pragma once
#include <cstdint>
#include "../../Config/GameConfig.h"
#include "Phase/BossPhaseData.h"

namespace App
{
	//今の形態のボスの強さ。Boss::ApplyPhaseTuningで形態の値を入れて使う
	struct BossTuning
	{
		//移動
		float moveSpeed = 1.5f;
		float approachRange = 2.0f; //プレイヤーにどこまで近づいたら止まるか

		int32_t damage = 1; //当たったときに減るハート
		float hitHeight = 2.0f; //攻撃が上下にどこまで届くか

		//いつも1マスずつ跳び、canJumpなら穴を1つ飛び越えて崩れる床から逃げる
		bool canJump = true;
		float jumpHeight = 1.25f; //跳ぶ高さで、0にすると上下に動かず歩く
		float jumpDuration = 0.7f; //崩れる床から逃げるときに跳ぶ秒数
		float gapJumpDuration = 0.0f; //1マス飛び越えの秒数。0なら移動の速さで決まる
		float landingSafetyMargin = 0.0f; //着地してから崩れるまでに欲しい余裕の秒数
		bool canEvadeCollapse = true; //足元が崩れるときに逃げる
		bool avoidCollapsingCells = true; //崩れる予定のマスに跳ばない

		//動き方
		BossMoveStyle moveStyle = BossMoveStyle::Chase; //攻撃していない間の動き方
		float keepDistance = 4.0f; //距離を保つときの、プレイヤーからのマスの数
		bool rushFallsIntoHole = false; //突進で穴があっても止まらずに落ちる

		//突進
		float rushWindup = 2.0f;        //ためて警告を出す秒数
		float rushSpeed = 12.0f;        //突進の速さ
		float rushRecovery = 0.8f;      //止まってからの硬直の秒数
		float rushMaxDistance = 100.0f; //どこまで突っ込むか
		float rushBodyRadius = 0.5f;    //ルートを調べる体の半径
		float rushHitRadius = 1.0f;     //プレイヤーに当たる距離
		bool rushIsTracking = true;     //ためている間プレイヤーを追いかけるか

		//地面パンチ
		float groundPunchAnnouncement = 1.0f; //予備動作の秒数
		float groundPunchRecovery = 1.0f;     //硬直の秒数
		int32_t groundPunchWaveMaxSteps = 5;    //中心から何マス先まで揺らすか
		float groundPunchWaveStepDelay = 0.12f; //1マス伝わる秒数
		float groundPunchBounceHeight = 0.35f;  //跳ねる高さ
		float groundPunchBounceSpeed = 32.0f;   //跳ねる速さ
		float groundPunchBounceDamping = 7.0f;  //揺れが収まる速さ
		int32_t groundPunchKnockbackCells = 2;  //吹っ飛ばすマスの数
		float groundPunchUseRange = 2.0f;       //プレイヤーが何マス以内に来たら撃つか
		float groundPunchKnockbackDuration = 0.55f; //吹っ飛ばされている秒数
		float groundPunchKnockbackLiftSpeed = 4.0f; //吹っ飛ばされるときに上へ浮く速さ

		//スタンプ
		float stampAnnouncement = 0.0f;  //予告の秒数
		float stampRiseDuration = 1.0f;  //頭上まで上がる秒数
		float stampHoverDuration = 3.0f; //頭上を追いかける秒数
		float stampLockDuration = 2.0f;  //直前予告の秒数
		float stampFallDuration = 0.4f;  //落ちてくる秒数
		float stampHoverHeight = 7.0f;   //床からの滞空の高さ
		float stampRecovery = 0.8f;      //硬直の秒数

		//ミサイル
		float missileTrackDuration = 1.5f; //発射までプレイヤーの行を追いかける秒数
		float missileSpeed = 15.0f;        //飛ぶ速さ
		int32_t missileSpacing = 3;        //何マスおきに並べるか
		int32_t missileCount = 3;          //本数。奇数だけ
		float missileRecovery = 0.5f;      //飛び終わってからの硬直の秒数

		//中央へ跳んで槍
		float centerJumpDuration = 1.6f;      //中央へ跳ぶ秒数
		float centerJumpHeight = 6.0f;        //跳ぶ高さ
		int32_t spearCount = 5;               //槍の本数
		float spearDistance = 7.0f;           //プレイヤーから何マス離れて回るか
		float spearOrbitSpeed = 45.0f;        //回る速さ。1秒に何度
		float spearInterval = 1.0f;           //1本ずつ撃つ間隔の秒数
		float spearSpeed = 14.0f;             //飛ぶ速さ
		float spearBlinkTime = 0.65f;         //撃つ前に点滅する秒数
		float spearReflectWindow = 0.8f;      //床を崩してから跳ね返せる秒数
		int32_t spearReflectDamage = 20;      //跳ね返した槍のボスへのダメージ
		float centerJumpRecovery = 0.0f;      //槍が全部終わってからの硬直の秒数
		bool centerJumpAvoidIsolated = true;  //着地した瞬間に切り離されるマスには跳ばない

		//突起
		float spikeWarning = 2.0f;       //予告の秒数
		float spikeRiseDuration = 0.25f; //せり上がる秒数
		float spikeHoldDuration = 2.75f; //全部出きってから沈み始めるまでの秒数
		float spikeSinkDuration = 0.5f;  //沈む秒数
		int32_t spikeSpacing = 3;        //何マスおきの列に出すか
		int32_t spikeOffset = 0;         //最初の列の番号
		bool spikeIsAlongZ = true;       //trueならzの方向に伸びる列
		bool spikeIsCross = false;       //trueなら反対向きの列にも出して格子にする
		bool spikeFillTwoSections = false; //田の形に並べ、空いた4区画のうち2つを埋める
		float spikeCrossDelay = 0.3f;    //格子のとき、反対向きの列が遅れる秒数
		float spikeHeight = 3.8f;        //突起の高さ
		float spikeWidth = 0.6f;         //1マスに対する太さ
		float spikeRecovery = 0.0f;      //全部沈んでからの硬直の秒数
		float spikeCooldown = 0.0f;      //選ばれてから次に選べるようになるまでの秒数

		//一斉射撃
		int32_t volleySpearCount = 6;   //槍の本数
		float volleySpearDistance = 7.0f; //プレイヤーから何マス離れて回るか
		float volleyOrbitSpeed = 45.0f;  //回る速さ。1秒に何度
		float volleyInterval = 1.8f;     //射撃の間隔の秒数
		float volleySpeed = 14.0f;       //槍の速さ
		float volleyBlinkTime = 0.65f;   //撃つ前に点滅する秒数
		float volleyReflectWindow = 0.8f; //床を崩してから跳ね返せる秒数
		int32_t volleyReflectDamage = 20; //跳ね返した槍のボスへのダメージ
		float volleyCooldown = 8.0f;     //次に一斉射撃を選べるようになるまでの秒数
		float volleyRecovery = 0.0f;     //槍が全部終わってからの硬直の秒数
	};
}
