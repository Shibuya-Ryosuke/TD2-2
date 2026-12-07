#pragma once
#include <cstdint>

namespace App {
	//形態ごとに変える攻撃の変数。ダメージは全部の攻撃で共通なのでここには入れない
	//長さは床の大きさの倍率をかける前の値
	//初期値はUnity版のプロトタイプ(TD2_02_prototype3)の値に合わせている

	//突進
	struct RushParams {
		float windup = 2.0f;         //ためて警告を出す秒数
		float speed = 12.0f;         //突進の速さ
		float recovery = 0.8f;       //止まってからの硬直の秒数
		float maxDistance = 100.0f;  //どこまで突っ込むか。プレイヤーの位置より先へは行かない
		float bodyRadius = 0.5f;     //ルートを調べる体の半径
		float hitRadius = 1.0f;      //プレイヤーに当たる距離
		bool isTracking = true;      //ためている間プレイヤーを追いかけて向きを変えるか
	};

	//地面パンチ
	struct GroundPunchParams {
		float announcement = 1.0f;   //予備動作の秒数
		float recovery = 1.0f;       //硬直の秒数
		int32_t waveMaxSteps = 5;    //中心から何マス先まで揺らすか
		float waveStepDelay = 0.12f; //1マス伝わる秒数
		float bounceHeight = 0.35f;  //跳ねる高さ
		float bounceSpeed = 32.0f;   //跳ねる速さ。大きいほど小刻みに跳ねる
		float bounceDamping = 7.0f;  //揺れが収まる速さ。大きいほど早く収まる
		int32_t knockbackCells = 2;  //吹っ飛ばすマスの数
		float useRange = 2.0f;       //プレイヤーが何マス以内に来たら撃つか
		float knockbackDuration = 0.55f; //吹っ飛ばされている秒数
		float knockbackLiftSpeed = 4.0f; //吹っ飛ばされるときに上へ浮く速さ
	};

	//スタンプ
	struct StampParams {
		float announcement = 0.0f;   //予告の秒数
		float riseDuration = 1.0f;   //頭上まで上がる秒数
		float hoverDuration = 3.0f;  //頭上を追いかける秒数
		float lockDuration = 2.0f;   //落ちる場所を決めてから落ちるまでの直前予告の秒数
		float fallDuration = 0.4f;   //落ちてくる秒数
		float hoverHeight = 7.0f;    //床からの滞空の高さ
		float recovery = 0.8f;       //硬直の秒数
	};

	//ミサイル
	struct MissileParams {
		float trackDuration = 1.5f;  //発射までプレイヤーの行を追いかける秒数
		float speed = 15.0f;         //飛ぶ速さ
		int32_t spacing = 3;         //何マスおきに並べるか
		int32_t count = 3;           //本数。奇数だけ
		float recovery = 0.5f;       //飛び終わってからの硬直の秒数
	};

	//中央へ跳んで槍を飛ばす
	struct CenterJumpParams {
		float jumpDuration = 1.6f;      //中央へ跳ぶ秒数
		float jumpHeight = 6.0f;        //跳ぶ高さ
		int32_t spearCount = 5;         //槍の本数
		float spearDistance = 7.0f;     //プレイヤーから何マス離れて槍が回るか
		float spearOrbitSpeed = 45.0f;  //槍が回る速さ。1秒に何度
		float spearInterval = 1.0f;     //槍を1本ずつ撃つ間隔の秒数
		float spearSpeed = 14.0f;       //槍の飛ぶ速さ
		float spearBlinkTime = 0.65f;   //撃つ前に槍が点滅する秒数
		float reflectWindow = 0.8f;     //床を崩してから槍を跳ね返せる秒数
		int32_t reflectDamage = 20;     //跳ね返した槍がボスに当たったときのダメージ
		float recovery = 0.0f;          //槍が全部終わってからの硬直の秒数
		bool avoidIsolatedLanding = true; //着地した瞬間に切り離されるマスには跳ばない
	};

	//地面から突起が列で出る
	struct SpikeParams {
		float warning = 2.0f;       //予告の秒数
		float riseDuration = 0.25f; //せり上がる秒数
		float holdDuration = 2.75f; //全部出きってから沈み始めるまでの秒数
		float sinkDuration = 0.5f;  //沈む秒数
		int32_t spacing = 3;        //何マスおきの列に出すか
		int32_t offset = 0;         //最初の列の番号
		bool isAlongZ = true;       //trueならxを決めてzの方向に伸びる列、falseならzを決めてxの方向に伸びる列
		bool isCross = false;       //trueなら反対向きの列にも出して格子にする
		bool fillTwoSections = false; //田の形に並べ、空いた4区画のうち2つを埋める
		float crossDelay = 0.3f;    //格子のとき、反対向きの列が遅れてせり上がる秒数
		float height = 3.8f;        //突起の高さ
		float width = 0.6f;         //1マスに対する突起の太さ
		float recovery = 0.0f;      //全部沈んでからの硬直の秒数
		float cooldown = 0.0f;      //選ばれてから次に選べるようになるまでの秒数
	};

	//一斉射撃。その場から槍を何本かずつまとめて撃つ
	struct SpearVolleyParams {
		int32_t spearCount = 6;       //槍の本数。1回目に奇数番号、2回目に偶数番号を撃つ
		float spearDistance = 7.0f;   //プレイヤーから何マス離れて回るか
		float orbitSpeed = 45.0f;     //回る速さ。1秒に何度
		float interval = 1.8f;        //射撃の間隔の秒数
		float speed = 14.0f;          //槍の速さ
		float blinkTime = 0.65f;      //撃つ前に点滅する秒数
		float reflectWindow = 0.8f;   //床を崩してから跳ね返せる秒数
		int32_t reflectDamage = 20;   //跳ね返した槍がボスに当たったときのダメージ
		float cooldown = 8.0f;        //撃ち始めてから、次に一斉射撃を選べるようになるまでの秒数
		float recovery = 0.0f;        //槍が全部終わってからの硬直の秒数
	};

	//形態1つ分の全部の攻撃の変数
	struct BossAttackParams {
		RushParams rush;
		GroundPunchParams groundPunch;
		StampParams stamp;
		MissileParams missile;
		CenterJumpParams centerJump;
		SpikeParams spike;
		SpearVolleyParams volley;
	};
}
