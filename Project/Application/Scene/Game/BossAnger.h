#pragma once
#include <cstdint>
#include "../../Object/Boss/BossTuning.h"

namespace App
{
	//その層でハンマーで壊したマスの数でボスの怒りの段階を決めて、落下ダメージの倍率にする
	//段階ごとの値はボス調整の全形態共通にある
	class BossAnger
	{
	public:
		//層が変わったら0からためる
		void Reset();
		//ハンマーで壊したマスを数えて、段階が上がったら覚えておく
		void AddBroken(int32_t count);

		int32_t GetStage() const { return stage_; } //0から数えた今の段階
		float GetLevel() const; //いちばん下の段階で0、いちばん上で1の怒りの強さ
		float GetDamageRate() const; //落としたときの落下ダメージにかける倍率
		//前に呼んでから段階が上がっていたらtrueを返して忘れる
		bool ConsumeRise();
		//今の段階の移動速度、攻撃予告、直前攻撃予告、攻撃速度の倍率をtuningにかける
		void ApplyRates(BossTuning& tuning) const;

	private:
		int32_t broken_ = 0; //その層でハンマーで壊したマスの数
		int32_t stage_ = 0; //今の段階
		bool isRisen_ = false; //段階が上がったのをまだ見た目に渡していない
	};
}
