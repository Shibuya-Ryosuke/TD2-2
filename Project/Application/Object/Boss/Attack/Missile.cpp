#include "Missile.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App {
	//行を決めて警告を出し、発射まで待つ
	void Missile::Start(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning) {
		(void)bossPos; // ボスはその場から動かない

		tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
		// x最小の端の1マス外から、x最大の端の1マス外まで飛ぶ
		startX_ = floor.GetCellCenter(Cell{ 0, 0 }).x - tileSize_.x;
		endX_ = floor.GetCellCenter(Cell{ floor.GetWidth() - 1, 0 }).x + tileSize_.x;
		missileX_ = startX_;
		hasHit_ = false;
		missilePositions_.clear();
		AimRows(floor, target, tuning);

		// 予告から始める。コンボの途中なら硬直は1フレームで終わらせる
		announcementTime_ = tuning.missileTrackDuration;
		recoveryTime_ = skipRecovery_ ? 0.0f : tuning.missileRecovery;
		skipRecovery_ = false;
		phase_ = AttackPhase::Announcement;
	}

	int32_t Missile::Update(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		(void)bossPos;
		int32_t damage = 0;

		switch (phase_) {
		case AttackPhase::Announcement:
			// 発射までプレイヤーの行を追いかける
			AimRows(floor, target, tuning);
			TimeDecrease(announcementTime_, AttackPhase::Attack);
			break;

		case AttackPhase::Attack:
			damage = UpdateFlight(floor, target, tuning, deltaTime);
			break;

		case AttackPhase::Recovery:
			// 硬直が終わったら警告も消す
			TimeDecrease(recoveryTime_, AttackPhase::None);
			if (phase_ == AttackPhase::None) {
				warningCenters_.clear();
			}
			break;

		default:
			break;
		}
		return damage;
	}

	//プレイヤーの行を真ん中に、間隔をあけて奇数本の行を決める。盤面の外の行は使わない
	void Missile::AimRows(const Floor& floor, const Vector3& target, const BossTuning& tuning) {
		const int32_t centerZ = floor.GetCellAt(target).z;
		//本数は奇数にそろえる
		int32_t count = std::max(1, tuning.missileCount);
		if (count % 2 == 0) {
			++count;
		}
		const int32_t spacing = std::max(1, tuning.missileSpacing);
		const int32_t half = count / 2;

		rows_.clear();
		warningCenters_.clear();
		for (int32_t i = -half; i <= half; ++i) {
			const int32_t z = centerZ + i * spacing;
			if (z < 0 || z >= floor.GetDepth()) {
				continue;
			}
			rows_.push_back(z);
			// その行の全部のマスを警告にする
			for (int32_t x = 0; x < floor.GetWidth(); ++x) {
				warningCenters_.push_back(floor.GetCellCenter(Cell{ x, z }));
			}
		}
	}

	//ミサイルを進めて、前のフレームから今のフレームの間にプレイヤーを通り過ぎたら当たり
	int32_t Missile::UpdateFlight(const Floor& floor, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		const float previousX = missileX_;
		missileX_ += tuning.missileSpeed * deltaTime;

		// ミサイルの位置。床より少し上を飛ぶ
		missilePositions_.clear();
		for (const int32_t z : rows_) {
			Vector3 position = floor.GetCellCenter(Cell{ 0, z });
			position.x = missileX_;
			position.y += flyHeight_;
			missilePositions_.push_back(position);
		}

		int32_t damage = 0;
		const Cell playerCell = floor.GetCellAt(target);
		const bool isOnRow = std::find(rows_.begin(), rows_.end(), playerCell.z) != rows_.end();
		const bool isOnFloor = std::abs(target.y - floor.GetHeight()) <= tuning.meleeHeight;
		if (!hasHit_ && isOnRow && isOnFloor) {
			// ミサイルの通った範囲にプレイヤーの体が入っていたら当たり
			const float halfWidth = tileSize_.x * 0.5f;
			if (target.x + halfWidth >= previousX && target.x - halfWidth <= missileX_) {
				hasHit_ = true;
				damage = tuning.damage;
			}
		}

		// 反対の端まで飛んだら硬直へ
		if (missileX_ >= endX_) {
			missilePositions_.clear();
			phase_ = AttackPhase::Recovery;
		}
		return damage;
	}

	//ミサイルをやめて警告を消す
	void Missile::Cancel() {
		AttackBase::Cancel();
		warningCenters_.clear();
		missilePositions_.clear();
		rows_.clear();
	}
}
