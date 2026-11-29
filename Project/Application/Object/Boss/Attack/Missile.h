#pragma once
#include <RyoEngine.h>
#include <vector>
#include "AttackBase.h"
#include "../../../Stage/Grid/Cell.h"

namespace App {
	//発射までプレイヤーの行を追いかけ、盤面の奥左の端から横一直線にミサイルを飛ばす
	//ミサイルはプレイヤーの行を真ん中に、間隔をあけて奇数本並べる。穴の上もそのまま飛ぶ
	class Missile : public AttackBase {
	public:
		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override; //当たったらダメージ
		//ミサイルをやめて警告を消す
		void Cancel() override;

		//警告を出すマスの真ん中の位置。狙っている行の全部のマス
		const std::vector<RyoEngine::Vector3>& GetWarningCenters() const { return warningCenters_; }
		//1マスの大きさ
		const RyoEngine::Vector2& GetTileSize() const { return tileSize_; }
		//飛んでいるミサイルの位置
		const std::vector<RyoEngine::Vector3>& GetMissilePositions() const { return missilePositions_; }

	private:
		//プレイヤーの行を真ん中に、ミサイルの行を決めて警告を出す
		void AimRows(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning);
		//ミサイルを進めて、プレイヤーを通り過ぎたら当たり
		int32_t UpdateFlight(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime);

	private:
		std::vector<int32_t> rows_;     // ミサイルが飛ぶ行のz
		float startX_ = 0.0f;           // ミサイルが出る位置のx。盤面の外
		float endX_ = 0.0f;             // ミサイルが消える位置のx。盤面の外
		float missileX_ = 0.0f;         // 今のミサイルのx
		bool hasHit_ = false;           // もう当たったか
		float flyHeight_ = 0.5f;        // 床からミサイルの飛ぶ高さ

		std::vector<RyoEngine::Vector3> missilePositions_; // 飛んでいるミサイルの位置
		std::vector<RyoEngine::Vector3> warningCenters_;   // 警告のマスの真ん中の位置
		RyoEngine::Vector2 tileSize_{};                    // 1マスの大きさ
	};
}
