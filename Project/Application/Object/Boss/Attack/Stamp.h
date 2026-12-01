#pragma once
#include <RyoEngine.h>
#include <vector>
#include "AttackBase.h"
#include "../../../Stage/Grid/Cell.h"

namespace App {
	//プレイヤーの頭上まで跳んで追いかけ、位置を決めたら落ちてきて周りの9マスを攻撃する
	//予告 → 上昇 → 滞空 → 直前予告 → 落下 → 着地で判定 → 硬直
	class Stamp : public AttackBase {
	public:
		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override; //当たったらダメージ
		//スタンプをやめて警告を消す
		void Cancel() override;

		//跳んでいる途中のボスの位置
		const RyoEngine::Vector3& GetPosition() const { return position_; }
		//このフレームで着地したか。穴なら落ちる、切り離しの判定に使う
		bool IsLandedThisTick() const { return isLandedThisTick_; }
		//空中にいるか。上昇から落下まで
		bool IsAirborne() const { return phase_ == AttackPhase::Attack; }
		//空中で落ちる場所を決めたあとか。直前予告と落下の間。アトイチマスで使う
		bool IsLockedInAir() const { return phase_ == AttackPhase::Attack && (step_ == Step::Lock || step_ == Step::Fall); }
		//落ちるマス
		const Cell& GetTargetCell() const { return targetCell_; }
		//着地するまでの残り秒数。直前予告と落下の間だけ分かり、ほかは-1
		float GetRemainingLandingTime(const BossTuning& tuning) const;
		//落ちる場所を決めたか。警告の色を変えるのに使う
		bool IsLocked() const { return step_ == Step::Lock || step_ == Step::Fall || phase_ == AttackPhase::Recovery; }

		//警告を出すマスの真ん中の位置
		const std::vector<RyoEngine::Vector3>& GetWarningCenters() const { return warningCenters_; }
		//1マスの大きさ
		const RyoEngine::Vector2& GetTileSize() const { return tileSize_; }

	private:
		//攻撃の中の段階
		enum class Step {
			Rise,  //頭上まで上がる
			Hover, //頭上を追いかける
			Lock,  //落ちる場所を決めて知らせる
			Fall,  //落ちてくる
		};

		//跳んでから落ちるまでを進める。着地したらプレイヤーとの当たり判定をしてダメージを返す
		int32_t UpdateAir(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime);
		//着地するマスを決めて、周りの9マスを警告にする
		void SetTargetCell(const Floor& floor, const Cell& cell);
		//プレイヤーの頭上の位置
		RyoEngine::Vector3 AbovePlayer(const Floor& floor, const RyoEngine::Vector3& target) const;

	private:
		Step step_ = Step::Rise;        // 攻撃の中の段階
		float stepTimer_ = 0.0f;        // 今の段階に入ってからの時間
		RyoEngine::Vector3 startPos_{}; // 跳ぶ前の位置
		RyoEngine::Vector3 lockPos_{};  // 落ちる前の頭上の位置
		Cell targetCell_{};             // 着地するマス
		RyoEngine::Vector3 position_{}; // 今の位置
		bool isLandedThisTick_ = false; // このフレームで着地したか
		float hoverHeight_ = 3.0f;      // 床からの滞空の高さ。Startで今の形態の値を写す

		std::vector<Cell> warningCells_{};               // 警告と当たり判定の9マス
		std::vector<RyoEngine::Vector3> warningCenters_; // その真ん中の位置
		RyoEngine::Vector2 tileSize_{};                  // 1マスの大きさ
		int32_t range_ = 0;                              // 真ん中から何マス先まで攻撃するか。0なら1マス、1なら9マス
	};
}
