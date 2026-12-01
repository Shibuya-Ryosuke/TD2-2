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
		holdDuration_ = std::max(0.0f, tuning.spikeHoldDuration);
		sinkDuration_ = std::max(0.05f, tuning.spikeSinkDuration);
		height_ = tuning.spikeHeight;
		width_ = std::min(tileSize_.x, tileSize_.y) * tuning.spikeWidth;
		elapsed_ = 0.0f;
		blockingCells_.clear();
		BuildTowers(floor, tuning);

		// 全部の突起がせり上がり終わってから、出続ける秒数を数え始める
		float maxDelay = 0.0f;
		for (const Tower& tower : towers_) {
			maxDelay = std::max(maxDelay, tower.delay);
		}
		sinkStart_ = warning_ + maxDelay + riseDuration_ + holdDuration_;
		endTime_ = sinkStart_ + sinkDuration_;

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

			// 突起ごとに出ている割合と予告を決めて、少しでも出ていたら壁にする
			blockingCells_.clear();
			for (Tower& tower : towers_) {
				tower.rise = CalculateRise(tower.delay);
				tower.isWarningVisible = CalculateWarningVisible(tower.delay);
				if (tower.rise > 0.0f) {
					blockingCells_.push_back(tower.cell);
				}
			}

			// 出ている突起に重なっていたら当たり。無敵の間はPlayerHealthが受け流す
			if (IsTouching(floor, target)) {
				damage = tuning.damage;
			}

			// 全部沈んだら硬直へ
			if (elapsed_ >= endTime_) {
				towers_.clear();
				blockingCells_.clear();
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

	//決まった列の、崩れていないマスに突起を置く
	void Spike::BuildTowers(const Floor& floor, const BossTuning& tuning) {
		towers_.clear();
		const int32_t spacing = std::max(1, tuning.spikeSpacing);
		const int32_t offset = std::max(0, tuning.spikeOffset);

		// 先に出る向きの列
		AddLines(floor, tuning.spikeIsAlongZ, offset, spacing, 0.0f);
		// 格子なら、反対向きの列を遅らせて出す
		if (tuning.spikeIsCross) {
			AddLines(floor, !tuning.spikeIsAlongZ, offset, spacing, std::max(0.0f, tuning.spikeCrossDelay));
		}
	}

	//1つの向きの列に突起を置く
	void Spike::AddLines(const Floor& floor, bool isAlongZ, int32_t offset, int32_t spacing, float delay) {
		// isAlongZならxを決めてzの方向に、そうでなければzを決めてxの方向に並べる
		const int32_t lineCount = isAlongZ ? floor.GetWidth() : floor.GetDepth();
		const int32_t lineLength = isAlongZ ? floor.GetDepth() : floor.GetWidth();
		for (int32_t line = offset; line < lineCount; line += spacing) {
			for (int32_t i = 0; i < lineLength; ++i) {
				Cell cell = { line, i };
				if (!isAlongZ) {
					cell = { i, line };
				}
				// 崩れているマスと、縦と横が重なってもう突起があるマスには置かない
				if (!floor.IsSolid(cell) || floor.IsIsolated(cell) || HasTower(cell)) {
					continue;
				}
				Tower tower{};
				tower.cell = cell;
				tower.center = floor.GetCellCenter(cell);
				tower.delay = delay;
				towers_.push_back(tower);
			}
		}
	}

	//そのマスにもう突起があるか
	bool Spike::HasTower(const Cell& cell) const {
		for (const Tower& tower : towers_) {
			if (tower.cell == cell) {
				return true;
			}
		}
		return false;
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

	//今の時刻で、delay秒遅れて出る突起が出ている割合
	float Spike::CalculateRise(float delay) const {
		// 沈み始めたら、全部の突起がいっしょになめらかに沈む
		if (elapsed_ >= sinkStart_) {
			const float s = std::clamp((elapsed_ - sinkStart_) / sinkDuration_, 0.0f, 1.0f);
			return 1.0f - s * s * (3.0f - 2.0f * s);
		}
		const float t = elapsed_ - (warning_ + delay);
		// 予告中と、遅れて出る突起の待ち時間は出ていない
		if (t < 0.0f) {
			return 0.0f;
		}
		// せり上がる。最初が速くて最後にゆっくり止まる
		if (t < riseDuration_) {
			const float x = t / riseDuration_;
			return 1.0f - (1.0f - x) * (1.0f - x) * (1.0f - x);
		}
		// 出たまま
		return 1.0f;
	}

	//delay秒遅れて出る突起の予告の板を出すか
	bool Spike::CalculateWarningVisible(float delay) const {
		const float spawnTime = warning_ + delay;
		if (elapsed_ >= spawnTime) {
			return false;
		}
		// 出る直前だけ点滅させる
		if (spawnTime - elapsed_ > blinkTime_) {
			return true;
		}
		return std::fmod(elapsed_ * blinkSpeed_, 1.0f) < 0.5f;
	}

	//プレイヤーが出ている突起に重なっているか
	bool Spike::IsTouching(const Floor& floor, const Vector3& target) const {
		const float radius = PlayerConfig::kPlayerContactRadius;
		const float bottom = floor.GetHeight();
		const float half = width_ * touchRate_;
		for (const Tower& tower : towers_) {
			if (tower.rise <= 0.0f) {
				continue;
			}
			// 上下で重なっていなければ当たらない
			const float top = bottom + height_ * tower.rise;
			if (target.y > top || target.y + PlayerConfig::kPlayerContactHeight < bottom) {
				continue;
			}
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
	}
}
