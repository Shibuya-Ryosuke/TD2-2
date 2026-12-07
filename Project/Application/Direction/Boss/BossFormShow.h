#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "BossFormLook.h"

namespace App
{
	//ボスの形態が変わるときに、ぷるぷる震えて白く光り、ギュッと縮んでボヨン！とふくらむ演出
	//体のふちの光る色は形態ごとに決まっていて、ボヨン！の瞬間に次の形態の色へ変わる
	class BossFormShow
	{
	public:
		void Initialize(int32_t phaseIndex); //ふちの色をphaseIndexの形態にして、演出していない状態にする
		void SetShownPhase(int32_t phaseIndex) { shownPhase_ = phaseIndex; } //エディタで試すときに、ふちの色を変わる前の形態にする
		void Start(int32_t nextPhaseIndex); //nextPhaseIndexの形態へ変わる演出を始める
		//1フレーム進めて、ボヨン！の瞬間のフレームだけtrueを返す
		bool Update(float deltaTime);
		bool IsActive() const { return isActive_; } //演出の途中か
		bool IsBoinged() const { return isBoinged_; } //ボヨン！したか
		BossFormLook GetLook() const; //今ボスの体に足す見た目

	private:
		int32_t shownPhase_ = 0; //ふちの色を見せている形態
		int32_t nextPhase_ = 0; //変わった先の形態
		float timer_ = 0.0f; //始まってからの秒数
		float spring_ = 0.0f; //ボヨン！のあとの縦ののび
		float springSpeed_ = 0.0f; //ボヨン！のあとの縦ののびの速さ
		bool isActive_ = false; //演出の途中か
		bool isBoinged_ = false; //ボヨン！したか
	};
}
