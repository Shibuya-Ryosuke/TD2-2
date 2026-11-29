#pragma once
#include <array>
#include <cstdint>
#include "../../Config/GameConfig.h"

namespace App
{
	//層ごとのボスの強さ
	struct BossTuning
	{
		//移動
		float moveSpeed = 1.5f;

		//足元の範囲への近接攻撃
		float meleeRange = 2.0f; //届く距離
		float meleeInterval = 2.0f; //今は使っていない間隔
		float meleeWindup = 0.55f; //予告してから当たるまでの秒数
		float meleeHeight = 2.0f; //上下にどこまで届くか

		int32_t damage = 1; //当たったときに減るハート

		//いつも1マスずつ跳び、canJumpなら穴を1つ飛び越えて崩れる床から逃げる
		bool canJump = true;
		float jumpHeight = 1.25f; //跳ぶ高さで、0にすると上下に動かず歩く
		float jumpDuration = 0.7f; //崩れる床から逃げるときに跳ぶ秒数
		float landingSafetyMargin = 0.0f; //着地してから崩れるまでに欲しい余裕の秒数

		//パンチ
		bool punch = false;
		float punchRange = 4.0f; //前にどこまで届くか
		float punchWidth = 2.5f; //横の幅
		float punchWindup = 0.475f; //予告の秒数
		float punchStrikeDuration = 0.16f; //拳が伸びる秒数
		float punchRecovery = 0.65f; //拳が戻る秒数
		float punchInterval = 5.0f; //今は使っていない間隔
		float punchPushSpeed = 14.0f; //はじかれる速さ
		float punchPushDuration = 0.55f; //はじかれている秒数
		float punchLiftSpeed = 4.0f; //上へ浮く速さ

		//突進
		float rushWindup = 1.0f;        //ためて警告を出す秒数
		float rushSpeed = 12.0f;        //突進の速さ
		float rushRecovery = 0.6f;      //止まってからの硬直の秒数
		float rushMaxDistance = 100.0f; //どこまで突っ込むか
		float rushBodyRadius = 0.5f;    //ルートを調べる体の半径
		float rushHitRadius = 1.0f;     //プレイヤーに当たる距離

		//地面パンチ
		float groundPunchAnnouncement = 1.0f; //予備動作の秒数
		float groundPunchRecovery = 0.6f;     //硬直の秒数
		int32_t groundPunchWaveMaxSteps = 4;    //中心から何マス先まで揺らすか
		float groundPunchWaveStepDelay = 0.05f; //1マス伝わる秒数
		float groundPunchBounceHeight = 0.36f;  //跳ねる高さ
		float groundPunchBounceSpeed = 32.0f;   //跳ねる速さ
		float groundPunchBounceDamping = 7.0f;  //揺れが収まる速さ
		int32_t groundPunchKnockbackCells = 2;  //吹っ飛ばすマスの数

		//スタンプ
		float stampAnnouncement = 1.0f;  //予告の秒数
		float stampRiseDuration = 0.5f;  //頭上まで上がる秒数
		float stampHoverDuration = 1.5f; //頭上を追いかける秒数
		float stampLockDuration = 0.5f;  //直前予告の秒数
		float stampFallDuration = 0.25f; //落ちてくる秒数
		float stampHoverHeight = 8.0f;   //床からの滞空の高さ
		float stampRecovery = 0.6f;      //硬直の秒数

		//ミサイル
		float missileTrackDuration = 1.5f; //発射までプレイヤーの行を追いかける秒数
		float missileSpeed = 15.0f;        //飛ぶ速さ
		int32_t missileSpacing = 3;        //何マスおきに並べるか
		int32_t missileCount = 3;          //本数。奇数だけ
		float missileRecovery = 0.5f;      //飛び終わってからの硬直の秒数
	};

	//何層目のボスの強さを長さの倍率をかける前の数字で作る
	inline BossTuning MakeBossTuning(int32_t layerIndex)
	{
		BossTuning tuning{};
		int32_t index = layerIndex % 5;
		if (index < 0)
		{
			index = 0;
		}

		//1層目は近接攻撃だけ
		if (index == 0)
		{
			tuning.moveSpeed = 1.5f;
			return tuning;
		}
		//2層目は少し速い
		if (index == 1)
		{
			tuning.moveSpeed = 1.625f;
			return tuning;
		}
		//3層目はもう少し速い
		if (index == 2)
		{
			tuning.moveSpeed = 1.75f;
			return tuning;
		}
		//4層目はパンチが出る
		if (index == 3)
		{
			tuning.moveSpeed = 1.875f;
			tuning.meleeInterval = 1.6f;
			tuning.punch = true;
			return tuning;
		}

		//5層目はいちばん速い
		tuning.moveSpeed = 2.0f;
		tuning.meleeInterval = 1.35f;
		tuning.meleeWindup = 0.45f;
		tuning.punch = true;
		return tuning;
	}

	//層ごとの強さの数。6層目からは1層目に戻る
	inline constexpr int32_t kBossTuningLayerCount = 5;

	//ParamEditorで変えられるように、層ごとの強さをしまっておく表
	//最初はMakeBossTuningの値で埋める
	inline std::array<BossTuning, kBossTuningLayerCount>& GetBossTuningTable() {
		static std::array<BossTuning, kBossTuningLayerCount> table = [] {
			std::array<BossTuning, kBossTuningLayerCount> result{};
			for (int32_t i = 0; i < kBossTuningLayerCount; ++i) {
				result[static_cast<size_t>(i)] = MakeBossTuning(i);
			}
			return result;
		}();
		return table;
	}

	//床の大きさに合わせて速さと届く距離を長さの倍率で大きくした何層目のボスの強さ
	inline BossTuning GetBossTuning(int32_t layerIndex)
	{
		//表から読むので、ParamEditorで変えた値がそのまま使われる
		int32_t index = layerIndex % kBossTuningLayerCount;
		if (index < 0)
		{
			index = 0;
		}
		BossTuning tuning = GetBossTuningTable()[static_cast<size_t>(index)];
		const float scale = GameConfig::kWorldScale;
		tuning.moveSpeed *= scale;
		tuning.meleeRange *= scale;
		tuning.jumpHeight *= scale;
		tuning.punchRange *= scale;
		tuning.punchWidth *= scale;
		tuning.punchPushSpeed *= scale;
		return tuning;
	}
}
