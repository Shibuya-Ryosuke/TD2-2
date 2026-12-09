#include "Spike.h"
#include "../../../Config/PlayerConfig.h"
#include "../../../Config/SoundConfig.h"
#include "../../../../Engine/Audio/Audio.h"
#include <algorithm>
#include <cmath>
#include <cstddef>

using namespace RyoEngine;

namespace App {
	//決まった列に突起を置いて、予告から始める
	void Spike::Start(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning) {
		(void)target; // 配置はプレイヤーの位置に関係なく決まる
		const Cell bossCell = floor.GetCellAt(bossPos);
		if (tuning.spikeFillTwoSections && GetSection(floor, bossCell) < 0) {
			return;
		}
		StartTowers(floor, tuning, false, bossCell);
	}

	void Spike::StartPerimeter(const Floor& floor, const BossTuning& tuning) {
		StartTowers(floor, tuning, true, {});
	}

	int32_t Spike::GetSection(const Floor& floor, const Cell& cell) {
		const int32_t middleX = floor.GetWidth() / 2;
		const int32_t middleZ = floor.GetDepth() / 2;
		if (!floor.Contains(cell) || floor.IsPerimeter(cell) || cell.x == middleX || cell.z == middleZ) {
			return -1;
		}
		return (cell.x > middleX ? 1 : 0) + (cell.z > middleZ ? 2 : 0);
	}

	void Spike::StartTowers(const Floor& floor, const BossTuning& tuning, bool isPerimeter, const Cell& bossCell) {
		isPerimeter_ = isPerimeter;
		tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
		warning_ = isPerimeter_ ? 0.0f : std::max(0.0f, tuning.spikeWarning);
		riseDuration_ = std::max(0.01f, tuning.spikeRiseDuration);
		holdDuration_ = std::max(0.0f, tuning.spikeHoldDuration);
		sinkDuration_ = std::max(0.05f, tuning.spikeSinkDuration);
		height_ = tuning.spikeHeight;
		width_ = std::min(tileSize_.x, tileSize_.y) * tuning.spikeWidth;
		elapsed_ = 0.0f;
		blockingCells_.clear();
		BuildTowers(floor, tuning, bossCell);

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
		return UpdateForPlayer(floor, target, tuning, deltaTime, true);
	}

	int32_t Spike::UpdateForPlayer(const Floor& floor, const Vector3& target, const BossTuning& tuning, float deltaTime, bool canDamagePlayer) {
		int32_t damage = 0;

		switch (phase_) {
		case AttackPhase::Attack: {
			elapsed_ += deltaTime;
			RemoveBrokenTowers(floor);

			// 突起ごとに出ている割合と予告を決める
			bool hasStartedRising = false;
			for (Tower& tower : towers_) {
				const float previousRise = tower.rise;
				tower.rise = CalculateRise(tower.delay);
				tower.isWarningVisible = CalculateWarningVisible(tower.delay);
				hasStartedRising |= previousRise <= 0.0f && tower.rise > 0.0f;
			}
			// 同時にせり上がる突起はまとめて1回鳴らす
			if (hasStartedRising && (isPerimeter_ || elapsed_ < sinkStart_)) {
				Audio::PlaySE(SoundConfig::kBossSpikeRise, SoundConfig::kSeVolume);
			}

			// 一度ダメージを与えた突起は、再び触れたときに壊す。触れ続けた場合は無敵が切れたときに壊す
			const size_t brokenCount = std::erase_if(towers_, [&](const Tower& tower) {
				return tower.hasDamagedPlayer && (!tower.wasTouchingPlayer || canDamagePlayer) && IsTouching(tower, target);
			});
			if (brokenCount > 0) {
				Audio::PlaySE(SoundConfig::kTileBreak, SoundConfig::kSeVolume);
			}

			// 残った突起を壁にして、無敵中でなければ当たった突起1本のダメージを返す
			blockingCells_.clear();
			for (Tower& tower : towers_) {
				if (isPerimeter_ || tower.rise > 0.0f) {
					blockingCells_.push_back(tower.cell);
				}
				tower.wasTouchingPlayer = IsTouching(tower, target);
				if (tower.wasTouchingPlayer && canDamagePlayer && damage == 0 && tuning.damage > 0) {
					damage = tuning.damage;
					tower.hasDamagedPlayer = true;
				}
			}

			// 全部沈んだら硬直へ
			if (!isPerimeter_ && elapsed_ >= endTime_) {
				towers_.clear();
				blockingCells_.clear();
				phase_ = AttackPhase::Recovery;
			}
			break;
		}

		case AttackPhase::Recovery:
			TimeDecrease(recoveryTime_, AttackPhase::None);
			break;

		default:
			break;
		}
		return damage;
	}

	//決まった列の、崩れていないマスに突起を置く
	void Spike::BuildTowers(const Floor& floor, const BossTuning& tuning, const Cell& bossCell) {
		towers_.clear();
		if (isPerimeter_) {
			// 盤面のいちばん外側にある、崩れる予定のない床に置く
			for (int32_t z = 0; z < floor.GetDepth(); ++z) {
				for (int32_t x = 0; x < floor.GetWidth(); ++x) {
					const Cell cell = { x, z };
					if (floor.IsPerimeter(cell) && floor.IsSolid(cell) && !floor.IsIsolated(cell) && !floor.IsCollapseScheduled(cell)) {
						AddTower(floor, cell, 0.0f);
						blockingCells_.push_back(cell);
					}
				}
			}
			return;
		}

		if (tuning.spikeFillTwoSections) {
			BuildSectionTowers(floor, tuning, GetSection(floor, bossCell));
			return;
		}

		const int32_t spacing = std::max(1, tuning.spikeSpacing);
		const int32_t offset = std::max(0, tuning.spikeOffset);

		// 先に出る向きの列
		AddLines(floor, tuning.spikeIsAlongZ, offset, spacing, 0.0f);
		// 格子なら、反対向きの列を遅らせて出す
		if (tuning.spikeIsCross) {
			AddLines(floor, !tuning.spikeIsAlongZ, offset, spacing, std::max(0.0f, tuning.spikeCrossDelay));
		}
	}

	//先に出る列は今までどおりで、反対向きの列と埋める区画を遅らせる
	void Spike::BuildSectionTowers(const Floor& floor, const BossTuning& tuning, int32_t bossSection) {
		std::uniform_int_distribution<int32_t> pick(1, 3);
		const int32_t otherOpenSection = (bossSection + pick(random_)) % 4;
		const int32_t lineCount = tuning.spikeIsAlongZ ? floor.GetWidth() : floor.GetDepth();
		const float delay = std::max(0.0f, tuning.spikeCrossDelay);
		for (int32_t z = 0; z < floor.GetDepth(); ++z) {
			for (int32_t x = 0; x < floor.GetWidth(); ++x) {
				const Cell cell = { x, z };
				const int32_t section = GetSection(floor, cell);
				if (section == bossSection || section == otherOpenSection ||
					!floor.IsSolid(cell) || floor.IsIsolated(cell) || floor.IsCollapseScheduled(cell)) {
					continue;
				}
				const int32_t line = tuning.spikeIsAlongZ ? x : z;
				const bool isFirstLine = line == 0 || line == lineCount / 2 || line == lineCount - 1;
				AddTower(floor, cell, isFirstLine ? 0.0f : delay);
			}
		}
	}

	void Spike::AddTower(const Floor& floor, const Cell& cell, float delay) {
		Tower tower{};
		tower.cell = cell;
		tower.center = floor.GetCellCenter(cell);
		tower.colorRoll = static_cast<uint32_t>(random_());
		tower.delay = delay;
		towers_.push_back(tower);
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
				AddTower(floor, cell, delay);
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

	//崩れたマスや崩れる予定のマスには突起を出さない
	void Spike::RemoveBrokenTowers(const Floor& floor) {
		for (size_t i = towers_.size(); i > 0; --i) {
			const Cell& cell = towers_[i - 1].cell;
			if (!floor.IsSolid(cell) || floor.IsIsolated(cell) || floor.IsCollapseScheduled(cell)) {
				towers_.erase(towers_.begin() + static_cast<std::ptrdiff_t>(i - 1));
			}
		}
	}

	//今の時刻で、delay秒遅れて出る突起が出ている割合
	float Spike::CalculateRise(float delay) const {
		// 沈み始めたら、全部の突起がいっしょになめらかに沈む
		if (!isPerimeter_ && elapsed_ >= sinkStart_) {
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
	bool Spike::IsTouching(const Tower& tower, const Vector3& target) const {
		if (tower.rise <= 0.0f) {
			return false;
		}

		const float radius = PlayerConfig::kPlayerContactRadius;
		const float bottom = tower.center.y;
		const float top = bottom + height_ * tower.rise;
		// 上下で重なっていなければ当たらない
		if (target.y > top || target.y + PlayerConfig::kPlayerContactHeight < bottom) {
			return false;
		}

		// 突起の四角とプレイヤーの円が重なっているか
		const float half = width_ * touchRate_;
		const float gapX = std::max(0.0f, std::abs(target.x - tower.center.x) - half);
		const float gapZ = std::max(0.0f, std::abs(target.z - tower.center.z) - half);
		return gapX * gapX + gapZ * gapZ <= radius * radius;
	}

	//突起を全部消してやめる
	void Spike::Cancel() {
		AttackBase::Cancel();
		towers_.clear();
		blockingCells_.clear();
	}
}
