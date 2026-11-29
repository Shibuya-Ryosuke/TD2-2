#include "Spike.h"
#include "../../../Config/PlayerConfig.h"
#include <algorithm>
#include <cmath>
#include <cstddef>

using namespace RyoEngine;

namespace App {
	//決まった列に突起を置いて、予告から始める
	void Spike::Start(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning) {
		(void)bossPos; // ボスはその場から動かない
		(void)target;  // 列はプレイヤーの位置に関係なく決まっている

		tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
		warning_ = std::max(0.0f, tuning.spikeWarning);
		riseDuration_ = std::max(0.01f, tuning.spikeRiseDuration);
		lifetime_ = std::max(0.05f, tuning.spikeLifetime);
		sinkDuration_ = std::max(0.05f, tuning.spikeSinkDuration);
		height_ = tuning.spikeHeight;
		width_ = std::min(tileSize_.x, tileSize_.y) * tuning.spikeWidth;
		elapsed_ = 0.0f;
		rise_ = 0.0f;
		blockingCells_.clear();
		BuildTowers(floor, tuning);

		// 予告から沈むまでを攻撃の中で進める。コンボの途中なら硬直は1フレームで終わらせる
		recoveryTime_ = skipRecovery_ ? 0.0f : tuning.spikeRecovery;
		skipRecovery_ = false;
		phase_ = AttackPhase::Attack;
	}

	int32_t Spike::Update(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		(void)bossPos;
		int32_t damage = 0;

		switch (phase_) {
		case AttackPhase::Attack:
			elapsed_ += deltaTime;
			RemoveBrokenTowers(floor);
			rise_ = CalculateRise();

			// 少しでも出ていたら壁にする
			blockingCells_.clear();
			if (rise_ > 0.0f) {
				for (const Tower& tower : towers_) {
					blockingCells_.push_back(tower.cell);
				}
			}

			// 出ている突起に重なっていたら当たり。無敵の間はPlayerHealthが受け流す
			if (rise_ > 0.0f && IsTouching(floor, target)) {
				damage = tuning.damage;
			}

			// 全部沈んだら硬直へ
			if (elapsed_ >= warning_ + lifetime_ + sinkDuration_) {
				towers_.clear();
				blockingCells_.clear();
				rise_ = 0.0f;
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

	//予告の板を出すか
	bool Spike::IsWarningVisible() const {
		if (phase_ != AttackPhase::Attack || elapsed_ >= warning_) {
			return false;
		}
		// 出る直前だけ点滅させる
		if (warning_ - elapsed_ > blinkTime_) {
			return true;
		}
		return std::fmod(elapsed_ * blinkSpeed_, 1.0f) < 0.5f;
	}

	//決まった列の、崩れていないマスに突起を置く
	void Spike::BuildTowers(const Floor& floor, const BossTuning& tuning) {
		towers_.clear();
		const int32_t spacing = std::max(1, tuning.spikeSpacing);
		const int32_t offset = std::max(0, tuning.spikeOffset);

		// isAlongZならxを決めてzの方向に、そうでなければzを決めてxの方向に並べる
		const int32_t lineCount = tuning.spikeIsAlongZ ? floor.GetWidth() : floor.GetDepth();
		const int32_t lineLength = tuning.spikeIsAlongZ ? floor.GetDepth() : floor.GetWidth();
		for (int32_t line = offset; line < lineCount; line += spacing) {
			for (int32_t i = 0; i < lineLength; ++i) {
				Cell cell = { line, i };
				if (!tuning.spikeIsAlongZ) {
					cell = { i, line };
				}
				if (!floor.IsSolid(cell) || floor.IsIsolated(cell)) {
					continue;
				}
				towers_.push_back({ cell, floor.GetCellCenter(cell) });
			}
		}
	}

	//崩れたマスと切り離されたマスの突起を消す
	void Spike::RemoveBrokenTowers(const Floor& floor) {
		for (size_t i = towers_.size(); i > 0; --i) {
			const Cell& cell = towers_[i - 1].cell;
			if (!floor.IsSolid(cell) || floor.IsIsolated(cell)) {
				towers_.erase(towers_.begin() + static_cast<std::ptrdiff_t>(i - 1));
			}
		}
	}

	//今の時刻で突起が出ている割合
	float Spike::CalculateRise() const {
		const float t = elapsed_ - warning_;
		// 予告中は出ていない
		if (t < 0.0f) {
			return 0.0f;
		}
		// せり上がる。最初が速くて最後にゆっくり止まる
		if (t < riseDuration_) {
			const float x = t / riseDuration_;
			return 1.0f - (1.0f - x) * (1.0f - x) * (1.0f - x);
		}
		// 出たまま
		if (t < lifetime_) {
			return 1.0f;
		}
		// なめらかに沈む
		const float s = std::clamp((t - lifetime_) / sinkDuration_, 0.0f, 1.0f);
		return 1.0f - s * s * (3.0f - 2.0f * s);
	}

	//プレイヤーが突起に重なっているか
	bool Spike::IsTouching(const Floor& floor, const Vector3& target) const {
		const float radius = PlayerConfig::kPlayerContactRadius;
		const float bottom = floor.GetHeight();
		const float top = bottom + height_ * rise_;
		// 上下で重なっていなければ当たらない
		if (target.y > top || target.y + PlayerConfig::kPlayerContactHeight < bottom) {
			return false;
		}
		const float half = width_ * touchRate_;
		for (const Tower& tower : towers_) {
			// 突起の四角とプレイヤーの円が重なっているか
			const float gapX = std::max(0.0f, std::abs(target.x - tower.center.x) - half);
			const float gapZ = std::max(0.0f, std::abs(target.z - tower.center.z) - half);
			if (gapX * gapX + gapZ * gapZ <= radius * radius) {
				return true;
			}
		}
		return false;
	}

	//突起を全部消してやめる
	void Spike::Cancel() {
		AttackBase::Cancel();
		towers_.clear();
		blockingCells_.clear();
		rise_ = 0.0f;
	}
}
