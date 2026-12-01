#pragma once
#include <RyoEngine.h>
#include <vector>
#include "AttackBase.h"
#include "LockOnSpears.h"
#include "../../../Stage/Grid/Cell.h"

namespace App {
	//盤面の中央へ跳んで、着地したらプレイヤーの周りから槍を撃つ
	//槍を撃っている間はボスの上下左右のマスを光らせて、そこを崩せば落とせると知らせる
	class CenterJump : public AttackBase {
	public:
		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override; //当たったらダメージ
		//跳ぶのと槍をやめて、光らせるのも消す
		void Cancel() override;

		//プレイヤーが槍を跳ね返せるか。Updateの前に渡す
		void SetGuard(const LockOnSpears::Guard& guard) { guard_ = guard; }

		//跳んでいる途中のボスの位置
		const RyoEngine::Vector3& GetPosition() const { return position_; }
		//中央へ跳んでいる途中か
		bool IsAirborne() const { return phase_ == AttackPhase::Attack && step_ == Step::Jump; }
		//着地して槍を撃っている間か。アトイチマスで使う
		bool IsShootingSpears() const { return phase_ == AttackPhase::Attack && step_ == Step::Spears; }
		//このフレームで着地したか。穴なら落ちる、切り離しの判定に使う
		bool IsLandedThisTick() const { return isLandedThisTick_; }
		//このフレームで跳ね返した槍がボスに当たったダメージ
		int32_t GetReflectedDamageThisTick() const { return spears_.GetReflectedDamageThisTick(); }

		//見た目に使う
		const LockOnSpears& GetSpears() const { return spears_; }
		//光らせるマスの真ん中の位置
		const std::vector<RyoEngine::Vector3>& GetHintCenters() const { return hintCenters_; }
		//1マスの大きさ
		const RyoEngine::Vector2& GetTileSize() const { return tileSize_; }

	private:
		//攻撃の中の段階
		enum class Step {
			Jump,   //中央へ跳ぶ
			Spears, //槍を撃つ
		};

		//中央にいちばん近い、time秒後に着地できるマスを探す
		//切り離されるマスを避ける設定なら、まず避けて探し、見つからなければ避けずに探す
		bool FindLanding(const Floor& floor, float time, Cell& landing) const;
		//中央にいちばん近い、time秒後に着地できるマスを探す。skipIsolatedなら切り離されるマスは外す
		bool FindNearestToCenter(const Floor& floor, float time, bool skipIsolated, Cell& landing) const;
		//そのマスに着地したら、その瞬間に切り離されるか
		bool IsIsolatedLanding(const Floor& floor, const Cell& cell) const;
		//跳ぶのを進める。着地したら槍を始める
		void UpdateJump(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime);
		//槍を始める
		void StartSpears(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning);
		//ボスの上下左右の、崩れていないマスを光らせる
		void UpdateHints(const Floor& floor);

	private:
		Step step_ = Step::Jump;            // 攻撃の中の段階
		RyoEngine::Vector3 position_{};     // 今の位置
		Cell landing_{};                    // 着地するマス
		RyoEngine::Vector3 segmentOrigin_{};// 着地先を決め直したときの位置
		float segmentStart_ = 0.0f;         // 着地先を決め直した時刻
		float elapsed_ = 0.0f;              // 跳び始めてからの秒数
		float jumpDuration_ = 1.0f;         // 跳ぶ秒数。Startで今の形態の値を写す
		float jumpHeight_ = 1.0f;           // 跳ぶ高さ。Startで今の形態の値を写す
		bool avoidIsolated_ = true;         // 切り離されるマスを避けるか。Startで今の形態の値を写す
		bool isLandedThisTick_ = false;     // このフレームで着地したか

		LockOnSpears spears_;               // 槍
		LockOnSpears::Guard guard_{};       // プレイヤーが跳ね返せるか

		std::vector<RyoEngine::Vector3> hintCenters_; // 光らせるマスの真ん中の位置
		RyoEngine::Vector2 tileSize_{};               // 1マスの大きさ
	};
}
