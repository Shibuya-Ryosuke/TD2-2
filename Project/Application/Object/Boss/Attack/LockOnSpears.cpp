#include "LockOnSpears.h"
#include "../../../Config/BossConfig.h"
#include "../../../Config/PlayerConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

using namespace RyoEngine;

namespace App {
	//槍をプレイヤーの周りに並べて始める
	void LockOnSpears::Start(const Vector3& player, float tileSize, const Settings& settings) {
		Cancel();
		settings_ = settings;
		isActive_ = true;
		clock_ = 0.0f;
		fired_ = 0;
		shotCount_ = 0;
		count_ = std::max(1, settings_.count);
		nextShot_ = std::max(0.1f, settings_.interval);
		tileSize_ = tileSize;

		// 全部の槍を作って、並び順を決める
		for (int32_t i = 0; i < count_; ++i) {
			Spear spear{};
			spear.index = i;
			spears_.push_back(spear);
		}
		UpdateFollowers(player);
	}

	//槍を回して撃って進める
	int32_t LockOnSpears::Update(const Vector3& player, const Vector3& bossPos, const Guard& guard, int32_t damage, float deltaTime) {
		reflectedDamageThisTick_ = 0;
		if (!isActive_) {
			return 0;
		}
		clock_ += deltaTime;
		UpdateFollowers(player);

		// 1. 撃った槍を進める。消す槍があるので後ろから見る
		const float speed = std::max(0.1f, settings_.speed);
		int32_t playerHits = 0;
		for (int32_t i = static_cast<int32_t>(spears_.size()) - 1; i >= 0; --i) {
			Spear& spear = spears_[static_cast<size_t>(i)];
			if (!spear.isFired) {
				continue;
			}
			const Vector3 start = spear.position;
			const Vector3 end = start + spear.direction * (speed * deltaTime);

			// まだ跳ね返されていない槍は、プレイヤーの正面で受けたら向きを反対にする
			Vector3 point{};
			if (!spear.isReflected && TryReflect(start, end, spear.direction, player, guard, point)) {
				spear.isReflected = true;
				spear.direction = spear.direction * -1.0f;
				spear.position = point;
				// 撃った位置まで戻れるだけの時間にする
				spear.lifetime = Length(point - spear.origin) / speed + 0.5f;
				continue;
			}

			spear.position = end;
			spear.lifetime -= deltaTime;

			// 跳ね返した槍はボスに、そうでない槍はプレイヤーに当たる
			bool isHit = false;
			if (spear.isReflected && HitsBoss(start, end, spear.direction, bossPos)) {
				reflectedDamageThisTick_ += settings_.reflectDamage;
				isHit = true;
			}
			if (!spear.isReflected) {
				const Vector3 extend = spear.direction * hitExtend_;
				if (HitsPlayer(start - extend, end + extend, player)) {
					++playerHits;
					isHit = true;
				}
			}

			// 当たったか時間切れなら消す
			if (isHit || spear.lifetime <= 0.0f) {
				spears_.erase(spears_.begin() + i);
			}
		}

		// 2. 時間が来たら次の槍を撃つ
		if (fired_ < count_ && clock_ >= nextShot_) {
			FireNext(player);
			nextShot_ = clock_ + std::max(0.1f, settings_.interval);
		}

		// 3. 全部撃って全部消えたら終わり
		if (fired_ >= count_ && spears_.empty()) {
			isActive_ = false;
		}

		if (playerHits > 0) {
			return damage;
		}
		return 0;
	}

	//槍を全部消してやめる
	void LockOnSpears::Cancel() {
		spears_.clear();
		isActive_ = false;
		reflectedDamageThisTick_ = 0;
	}

	//まだ撃っていない槍をプレイヤーの周りで回す
	void LockOnSpears::UpdateFollowers(const Vector3& player) {
		const float radius = std::max(0.5f, settings_.distance) * tileSize_;
		const float twoPi = 2.0f * std::numbers::pi_v<float>;
		const float degToRad = std::numbers::pi_v<float> / 180.0f;
		// 次に撃つ槍だけ、撃つ少し前から点滅させる
		const bool isBlinkTime = nextShot_ - clock_ <= settings_.blinkTime;
		const bool isBlinkOn = std::fmod(clock_ * 6.0f, 1.0f) < 0.5f;

		for (Spear& spear : spears_) {
			if (spear.isFired) {
				continue;
			}
			// 並び順で等間隔に並べて、時間で回す
			const float angle = twoPi * static_cast<float>(spear.index) / static_cast<float>(count_) + clock_ * settings_.orbitSpeed * degToRad;
			spear.position = player + Vector3{ std::cos(angle) * radius, orbitHeight_, std::sin(angle) * radius };
			// プレイヤーの方を向く
			const Vector3 toPlayer = player + Vector3{ 0.0f, aimHeight_, 0.0f } - spear.position;
			if (Dot(toPlayer, toPlayer) > 0.0001f) {
				spear.direction = Normalize(toPlayer);
			}
			spear.isBlinking = IsNextShot(spear) && isBlinkTime && isBlinkOn;
		}
	}

	//槍をプレイヤーの体のまん中へ向けて撃つ
	void LockOnSpears::Fire(Spear& spear, const Vector3& player) {
		spear.isFired = true;
		spear.isBlinking = false;
		spear.origin = spear.position;
		const Vector3 aim = player + Vector3{ 0.0f, PlayerConfig::kPlayerContactHeight * 0.5f, 0.0f };
		const Vector3 toAim = aim - spear.position;
		if (Dot(toAim, toAim) > 0.0001f) {
			spear.direction = Normalize(toAim);
		}
		// プレイヤーを通り過ぎても少し飛んでから消える
		const float speed = std::max(0.1f, settings_.speed);
		spear.lifetime = std::max(4.0f, Length(toAim) / speed + 2.0f);
	}

	//次に撃つ槍を撃つ
	void LockOnSpears::FireNext(const Vector3& player) {
		if (settings_.isVolley) {
			// 一斉射撃。番号の奇数か偶数の、まだ撃っていない槍を全部まとめて撃つ
			const int32_t parity = GetVolleyParity();
			for (Spear& spear : spears_) {
				if (!spear.isFired && spear.index % 2 == parity) {
					Fire(spear, player);
					++fired_;
				}
			}
		} else {
			// 1本ずつ。まだ撃っていない最初の槍を撃つ
			for (Spear& spear : spears_) {
				if (!spear.isFired) {
					Fire(spear, player);
					++fired_;
					break;
				}
			}
		}
		++shotCount_;
	}

	//一斉射撃で次に撃つ槍の番号。1回目は奇数、2回目は偶数、と交互にする
	int32_t LockOnSpears::GetVolleyParity() const {
		if (shotCount_ % 2 == 0) {
			return 1;
		}
		return 0;
	}

	//次に撃つ槍か
	bool LockOnSpears::IsNextShot(const Spear& spear) const {
		if (spear.isFired) {
			return false;
		}
		if (settings_.isVolley) {
			return spear.index % 2 == GetVolleyParity();
		}
		// 1本ずつのときは、撃った本数と同じ番号の槍が次
		return spear.index == fired_;
	}

	//プレイヤーの正面の箱に当たったら跳ね返す
	bool LockOnSpears::TryReflect(const Vector3& start, const Vector3& end, const Vector3& direction,
		const Vector3& player, const Guard& guard, Vector3& point) const {
		// 床を崩した直後でなければ跳ね返せない
		if (!guard.isActive || Dot(guard.forward, guard.forward) < 0.5f) {
			return false;
		}
		// 正面から来る槍だけ
		if (Dot(direction, guard.forward) > guardFacing_) {
			return false;
		}

		// プレイヤーの正面を前、右を横にした向きで箱を調べる
		const Vector3 forward = guard.forward;
		const Vector3 right = { forward.z, 0.0f, -forward.x };
		const Vector3 center = player + forward * guardReach_ + Vector3{ 0.0f, guardHeight_, 0.0f };
		auto toLocal = [&](const Vector3& v) {
			return Vector3{ Dot(v, right), v.y, Dot(v, forward) };
		};

		// 槍の向きの分だけ箱を大きくして、すり抜けないようにする
		const Vector3 localDirection = toLocal(direction);
		const Vector3 half = {
			guardHalf_.x + std::abs(localDirection.x) * hitExtend_ + hitPadding_,
			guardHalf_.y + std::abs(localDirection.y) * hitExtend_ + hitPadding_,
			guardHalf_.z + std::abs(localDirection.z) * hitExtend_ + hitPadding_,
		};

		float hitRate = 0.0f;
		if (!SegmentHitsBox(toLocal(start - center), toLocal(end - center), half, hitRate)) {
			return false;
		}
		point = Lerp(start, end, hitRate);
		return true;
	}

	//跳ね返した槍がボスの体に当たったか。ボスの向きは見ずに、まっすぐな箱で調べる
	bool LockOnSpears::HitsBoss(const Vector3& start, const Vector3& end, const Vector3& direction, const Vector3& bossPos) const {
		const Vector3 size = { BossConfig::kBossContactSizeX, BossConfig::kBossContactSizeY, BossConfig::kBossContactSizeZ };
		const Vector3 center = bossPos + Vector3{ 0.0f, size.y * 0.5f, 0.0f };
		const Vector3 half = {
			size.x * 0.5f + std::abs(direction.x) * hitExtend_ + hitPadding_,
			size.y * 0.5f + std::abs(direction.y) * hitExtend_ + hitPadding_,
			size.z * 0.5f + std::abs(direction.z) * hitExtend_ + hitPadding_,
		};
		float hitRate = 0.0f;
		return SegmentHitsBox(start - center, end - center, half, hitRate);
	}

	//槍がプレイヤーの体に当たったか
	bool LockOnSpears::HitsPlayer(const Vector3& start, const Vector3& end, const Vector3& player) const {
		const float radius = PlayerConfig::kPlayerContactRadius + hitPadding_;
		const float height = PlayerConfig::kPlayerContactHeight;
		const Vector3 center = player + Vector3{ 0.0f, height * 0.5f, 0.0f };
		const Vector3 half = { radius, height * 0.5f + hitPadding_, radius };
		float hitRate = 0.0f;
		return SegmentHitsBox(start - center, end - center, half, hitRate);
	}

	//startからendへの線が、原点が真ん中の箱に当たるか
	bool LockOnSpears::SegmentHitsBox(const Vector3& start, const Vector3& end, const Vector3& half, float& hitRate) {
		// 線の上の割合で、箱に入ってから出るまでの範囲を軸ごとに狭めていく
		const Vector3 delta = end - start;
		float enter = 0.0f;
		float exit = 1.0f;
		if (!ClipAxis(start.x, delta.x, half.x, enter, exit)) {
			return false;
		}
		if (!ClipAxis(start.y, delta.y, half.y, enter, exit)) {
			return false;
		}
		if (!ClipAxis(start.z, delta.z, half.z, enter, exit)) {
			return false;
		}
		hitRate = enter;
		return true;
	}

	//1つの軸について、線が-halfからhalfの間にいる割合の範囲を狭める
	bool LockOnSpears::ClipAxis(float start, float delta, float half, float& enter, float& exit) {
		// この軸に動いていないなら、はじめから幅に入っているかだけ
		if (std::abs(delta) < 0.00001f) {
			return start >= -half && start <= half;
		}
		float rateA = (-half - start) / delta;
		float rateB = (half - start) / delta;
		if (rateA > rateB) {
			std::swap(rateA, rateB);
		}
		enter = std::max(enter, rateA);
		exit = std::min(exit, rateB);
		return enter <= exit;
	}
}
