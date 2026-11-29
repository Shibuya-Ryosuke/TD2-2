#pragma once
#include <cstdint>

namespace App {
	//形態ごとに変える攻撃の変数。ダメージは全部の攻撃で共通なのでここには入れない
	//長さは床の大きさの倍率をかける前の値

	//近接攻撃
	struct MeleeParams {
		float windup = 0.55f; //予告してから当たるまでの秒数
		float range = 2.0f;   //届く距離
		float height = 2.0f;  //上下にどこまで届くか
	};

	//突進
	struct RushParams {
		float windup = 1.0f;         //ためて警告を出す秒数
		float speed = 12.0f;         //突進の速さ
		float recovery = 0.6f;       //止まってからの硬直の秒数
		float maxDistance = 100.0f;  //どこまで突っ込むか
		float bodyRadius = 0.5f;     //ルートを調べる体の半径
		float hitRadius = 1.0f;      //プレイヤーに当たる距離
	};

	//地面パンチ
	struct GroundPunchParams {
		float announcement = 1.0f;   //予備動作の秒数
		float recovery = 0.6f;       //硬直の秒数
		int32_t waveMaxSteps = 4;    //中心から何マス先まで揺らすか
		float waveStepDelay = 0.05f; //1マス伝わる秒数
		float bounceHeight = 0.36f;  //跳ねる高さ
		float bounceSpeed = 32.0f;   //跳ねる速さ。大きいほど小刻みに跳ねる
		float bounceDamping = 7.0f;  //揺れが収まる速さ。大きいほど早く収まる
		int32_t knockbackCells = 2;  //吹っ飛ばすマスの数
	};

	//スタンプ
	struct StampParams {
		float announcement = 1.0f;   //予告の秒数
		float riseDuration = 0.5f;   //頭上まで上がる秒数
		float hoverDuration = 1.5f;  //頭上を追いかける秒数
		float lockDuration = 0.5f;   //落ちる場所を決めてから落ちるまでの直前予告の秒数
		float fallDuration = 0.25f;  //落ちてくる秒数
		float hoverHeight = 3.0f;    //床からの滞空の高さ
		float recovery = 0.6f;       //硬直の秒数
	};

	//ミサイル
	struct MissileParams {
		float trackDuration = 1.5f;  //発射までプレイヤーの行を追いかける秒数
		float speed = 15.0f;         //飛ぶ速さ
		int32_t spacing = 3;         //何マスおきに並べるか
		int32_t count = 3;           //本数。奇数だけ
		float recovery = 0.5f;       //飛び終わってからの硬直の秒数
	};

	//形態1つ分の全部の攻撃の変数
	struct BossAttackParams {
		MeleeParams melee;
		RushParams rush;
		GroundPunchParams groundPunch;
		StampParams stamp;
		MissileParams missile;
	};
}
