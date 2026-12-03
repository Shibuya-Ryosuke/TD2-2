#pragma once
#include <RyoEngine.h>
#include "AttackBase.h"
#include "../BossTuning.h"
#include "../../../Stage/Floor/Floor.h"
#include "../../../Stage/Grid/Cell.h"

#include <vector>

namespace App {
	class Rush : public AttackBase {
	public:

		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override;

		// ターゲットまで一直線の道を作成
		// canFallがtrueなら穴では止まらず、ステージの外の手前でだけ止まる。穴のマスはrouteに入れない
		static float BuildRoute(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& targetPos,
			float maxDistance, float bodyRadius, std::vector<Cell>& route, bool canFall = false);

		//突進中のボスの位置
		const RyoEngine::Vector3& GetPosition() const { return position_; }
		//進む向き
		const RyoEngine::Vector3& GetForward() const { return forward_; }
		//警告を出すマス
		const std::vector<Cell>& GetRoute() const { return route_; }
		//警告を出すマスの真ん中の位置
		const std::vector<RyoEngine::Vector3>& GetRouteCenters() const { return routeCenters_; }
		//1マスの大きさ
		const RyoEngine::Vector2& GetTileSize() const { return tileSize_; }
		//このフレームで穴に落ちたか
		bool IsFellThisTick() const { return isFellThisTick_; }

		void Cancel() override;
	private:
		//route_のマスの位置と大きさを覚える
		void StoreRouteCenters(const Floor& floor);
		//プレイヤーの方を向いて、進む距離をプレイヤーの位置までにする
		void Aim(const RyoEngine::Vector3& target, const BossTuning& tuning);

	private:
		RyoEngine::Vector3 origin_{};   //突進を始めた位置
		RyoEngine::Vector3 forward_{};  //進む向き
		RyoEngine::Vector3 position_{}; //今の位置
		float reach_ = 0.0f;            //進める距離
		float limit_ = 0.0f;            //進む距離の上限。プレイヤーの位置まで
		float traveled_ = 0.0f;         //進んだ距離
		bool hasHit_ = false;           //この突進でもう当たったか
		bool isFellThisTick_ = false;   //このフレームで穴に落ちたか

		std::vector<Cell> route_{}; // 通るルートの保持

		std::vector<RyoEngine::Vector3> routeCenters_; //通るマスの真ん中の位置
		RyoEngine::Vector2 tileSize_{};                //1マスの大きさ
	};
}

