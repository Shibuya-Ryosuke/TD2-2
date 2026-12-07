#include "BossAttackSelector.h"
#include "BossPhaseTable.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App {
	//考える間隔の時間を進める
	void BossAttackSelector::Update(float deltaTime) {
		if (thinkTimer_ > 0.0f) {
			thinkTimer_ -= deltaTime;
		}
	}

	//考える間隔が終わって、技を選んでよいか
	bool BossAttackSelector::CanThink() const {
		return thinkTimer_ <= 0.0f;
	}

	//考える間隔を最初に戻す
	void BossAttackSelector::Reset() {
		thinkTimer_ = 0.0f;
		cooldowns_.fill(0.0f);
	}

	//単発技ごとの、次に選べるようになるまでの時間を進める
	void BossAttackSelector::TickCooldowns(float deltaTime) {
		for (float& cooldown : cooldowns_) {
			cooldown = std::max(0.0f, cooldown - deltaTime);
		}
	}

	//単発技を選んだあと、次に選べるようになるまでの秒数
	float BossAttackSelector::GetCooldown(BossAttackType attack, const BossTuning& tuning) const {
		if (attack == BossAttackType::SpearVolley) {
			return tuning.volleyCooldown;
		}
		if (attack == BossAttackType::Spike) {
			return tuning.spikeCooldown;
		}
		return 0.0f;
	}

	//使える技の中から選ばれやすさで1つ選ぶ
	bool BossAttackSelector::Choose(const BossPhaseData& phase, const Vector3& bossPos, const Vector3& playerPos,
		const BossTuning& tuning, float tileSize, BossMoveEntry& result) {
		// ボスとプレイヤーの横の距離
		const float dx = playerPos.x - bossPos.x;
		const float dz = playerPos.z - bossPos.z;
		const float distance = std::sqrt(dx * dx + dz * dz);
		// 何マス離れているか
		const float distanceInTiles = distance / std::max(0.01f, tileSize);

		// 1. 今出せる技だけ集めて、選ばれやすさを足していく
		std::vector<BossMoveEntry> candidates;
		float totalWeight = 0.0f;
		for (const BossMoveEntry& move : phase.moves) {
			if (!IsUsable(move, distanceInTiles, tuning)) {
				continue;
			}
			candidates.push_back(move);
			totalWeight += move.weight;
		}

		// 出せる技がなければ選べない
		if (candidates.empty()) {
			return false;
		}

		// 2. 0から合計までの数を1つ引いて、その数が入る技を選ぶ
		// 例: 突進2、ミサイル1なら、0〜2が突進、2〜3がミサイル
		std::uniform_real_distribution<float> range(0.0f, totalWeight);
		float pick = range(random_);
		result = candidates.back(); // 誤差で最後まで行ったときは最後の技にする
		for (const BossMoveEntry& move : candidates) {
			if (pick < move.weight) {
				result = move;
				break;
			}
			pick -= move.weight;
		}

		// 3. 単発技なら、決まった時間その技を選べないようにする
		if (!result.isCombo) {
			cooldowns_[static_cast<size_t>(result.attack)] = GetCooldown(result.attack, tuning);
		}

		// 4. 次に考えるまで待つ
		thinkTimer_ = phase.thinkInterval;
		return true;
	}

	//今その技を出せるか
	bool BossAttackSelector::IsUsable(const BossMoveEntry& move, float distanceInTiles, const BossTuning& tuning) const {
		// 選ばれやすさが0以下なら選ばない
		if (move.weight <= 0.0f) {
			return false;
		}

		// 単発技で、次に選べるようになるまでの時間が残っていたら選ばない
		if (!move.isCombo && cooldowns_[static_cast<size_t>(move.attack)] > 0.0f) {
			return false;
		}

		// 組み合わせ技は、表にあって段が1つ以上あれば出せる
		if (move.isCombo) {
			const BossCombo* combo = BossPhaseTable::FindCombo(move.comboName);
			return combo != nullptr && !combo->steps.empty();
		}

		// 地面パンチはプレイヤーが近くに来たときだけ
		if (move.attack == BossAttackType::GroundPunch) {
			return distanceInTiles <= tuning.groundPunchUseRange;
		}

		// ほかの技は遠くからでも出せる
		return true;
	}
}
