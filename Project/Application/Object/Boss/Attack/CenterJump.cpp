#include "CenterJump.h"
#include "../BossPlanner.h"
#include "../../../Stage/Grid/FloorPathFinder.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

using namespace RyoEngine;

namespace App {
	//中央へ跳び始める。着地できるマスがなければその場で槍を始める
	void CenterJump::Start(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning) {
		position_ = bossPos;
		segmentOrigin_ = bossPos;
		segmentStart_ = 0.0f;
		elapsed_ = 0.0f;
		isLandedThisTick_ = false;
		jumpDuration_ = std::max(0.1f, tuning.centerJumpDuration);
		jumpHeight_ = tuning.centerJumpHeight;
		avoidIsolated_ = tuning.centerJumpAvoidIsolated;
		tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
		hintCenters_.clear();
		spears_.Cancel();

		// コンボの途中なら硬直は1フレームで終わらせる
		recoveryTime_ = skipRecovery_ ? 0.0f : tuning.centerJumpRecovery;
		skipRecovery_ = false;
		phase_ = AttackPhase::Attack;

		if (FindLanding(floor, jumpDuration_ + tuning.landingSafetyMargin, landing_)) {
			step_ = Step::Jump;
		} else {
			StartSpears(floor, target, tuning);
		}
	}

	int32_t CenterJump::Update(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		(void)bossPos; // 跳んでいる途中の位置はこのクラスが持つ

		// このフレームの結果を消す
		isLandedThisTick_ = false;
		int32_t damage = 0;

		switch (phase_) {
		case AttackPhase::Attack:
			if (step_ == Step::Jump) {
				UpdateJump(floor, target, tuning, deltaTime);
				break;
			}
			// 槍を進めて、ボスの上下左右を光らせる
			damage = spears_.Update(target, position_, guard_, tuning.damage, deltaTime);
			UpdateHints(floor);
			// 槍が全部終わったら硬直へ
			if (!spears_.IsActive()) {
				hintCenters_.clear();
				phase_ = AttackPhase::Recovery;
			}
			break;

		case AttackPhase::Recovery:
			TimeDecrease(recoveryTime_, AttackPhase::None);
			break;

		default:
			break;
		}
		return damage;
	}

	//跳ぶのを進める。着地したら槍を始める
	void CenterJump::UpdateJump(const Floor& floor, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		elapsed_ += deltaTime;
		const float t = std::clamp(elapsed_ / jumpDuration_, 0.0f, 1.0f);

		// 跳んでいる間に着地先が崩れそうになったら、今の位置から近くのマスへ向け直す
		const float remaining = jumpDuration_ - elapsed_;
		if (t < 1.0f && !BossPlanner::CanLand(floor, landing_, remaining + tuning.landingSafetyMargin)) {
			Cell newLanding{};
			if (FindLanding(floor, remaining + tuning.landingSafetyMargin, newLanding) && !(newLanding == landing_)) {
				landing_ = newLanding;
				segmentOrigin_ = position_;
				segmentStart_ = elapsed_;
			}
		}

		// 横は決め直したところから着地先までまっすぐ、縦は山なり
		const Vector3 landingCenter = floor.GetCellCenter(landing_);
		const float segmentLength = std::max(0.0001f, jumpDuration_ - segmentStart_);
		const float segmentT = std::clamp((elapsed_ - segmentStart_) / segmentLength, 0.0f, 1.0f);
		Vector3 groundPos = Lerp(segmentOrigin_, landingCenter, segmentT);
		groundPos.y = floor.GetHeight() + (landingCenter.y - floor.GetHeight()) * segmentT;
		position_ = groundPos;
		position_.y += 4.0f * jumpHeight_ * t * (1.0f - t);
		if (t < 1.0f) {
			return;
		}

		// 着地した。穴なら落ちるのはBossBattleが見る
		position_ = landingCenter;
		isLandedThisTick_ = true;
		if (floor.IsSolid(landing_)) {
			StartSpears(floor, target, tuning);
		} else {
			phase_ = AttackPhase::None;
		}
	}

	//槍を始める
	void CenterJump::StartSpears(const Floor& floor, const Vector3& target, const BossTuning& tuning) {
		step_ = Step::Spears;
		// 今の形態の中央へ跳んで槍の値で、1本ずつ撃つ
		LockOnSpears::Settings settings{};
		settings.count = tuning.spearCount;
		settings.distance = tuning.spearDistance;
		settings.orbitSpeed = tuning.spearOrbitSpeed;
		settings.interval = tuning.spearInterval;
		settings.speed = tuning.spearSpeed;
		settings.blinkTime = tuning.spearBlinkTime;
		settings.reflectDamage = tuning.spearReflectDamage;
		settings.isVolley = false;
		spears_.Start(target, std::min(tileSize_.x, tileSize_.y), settings);
		UpdateHints(floor);
	}

	//中央にいちばん近い、time秒後に着地できるマスを探す
	bool CenterJump::FindLanding(const Floor& floor, float time, Cell& landing) const {
		// 切り離されるマスを避ける設定なら、まず避けて探す
		if (avoidIsolated_ && FindNearestToCenter(floor, time, true, landing)) {
			return true;
		}
		// 避けると跳べるマスがなければ、今まで通り避けずに探す
		return FindNearestToCenter(floor, time, false, landing);
	}

	//中央にいちばん近い、time秒後に着地できるマスを探す。skipIsolatedなら切り離されるマスは外す
	bool CenterJump::FindNearestToCenter(const Floor& floor, float time, bool skipIsolated, Cell& landing) const {
		const Cell center = { floor.GetWidth() / 2, floor.GetDepth() / 2 };
		const Vector3 centerPos = floor.GetCellCenter(center);
		float bestDistance = std::numeric_limits<float>::max();
		bool isFound = false;

		// 全部のマスを見て、着地できるものの中で中央にいちばん近いマス
		for (int32_t z = 0; z < floor.GetDepth(); ++z) {
			for (int32_t x = 0; x < floor.GetWidth(); ++x) {
				const Cell cell = { x, z };
				if (!BossPlanner::CanLand(floor, cell, time)) {
					continue;
				}
				if (skipIsolated && IsIsolatedLanding(floor, cell)) {
					continue;
				}
				const Vector3 toCenter = floor.GetCellCenter(cell) - centerPos;
				const float distance = toCenter.x * toCenter.x + toCenter.z * toCenter.z;
				if (distance < bestDistance) {
					bestDistance = distance;
					landing = cell;
					isFound = true;
				}
			}
		}
		return isFound;
	}

	//そのマスに着地したら、その瞬間に切り離されるか
	//ゲーム本体の切り離しと同じ判定を使う。上下左右に床がないマスや、小さい島の上は切り離される
	bool CenterJump::IsIsolatedLanding(const Floor& floor, const Cell& cell) const {
		std::vector<Cell> region;
		return FloorPathFinder::FindIsolatedRegion(floor, cell, region);
	}

	//ボスの上下左右の、崩れていないマスを光らせる
	void CenterJump::UpdateHints(const Floor& floor) {
		hintCenters_.clear();
		const Cell bossCell = floor.GetCellAt(position_);
		const std::array<Cell, 4> directions = { { { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 } } };
		for (const Cell& direction : directions) {
			const Cell cell = bossCell + direction;
			if (!floor.Contains(cell) || !floor.IsSolid(cell) || floor.IsIsolated(cell)) {
				continue;
			}
			hintCenters_.push_back(floor.GetCellCenter(cell));
		}
	}

	//跳ぶのと槍をやめて、光らせるのも消す
	void CenterJump::Cancel() {
		AttackBase::Cancel();
		spears_.Cancel();
		hintCenters_.clear();
		isLandedThisTick_ = false;
	}
}
