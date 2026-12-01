#include "Stamp.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App {
	//その場で止まって、プレイヤーのマスの周り9マスに警告を出す
	void Stamp::Start(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning) {
		startPos_ = bossPos;
		position_ = bossPos;
		hoverHeight_ = tuning.stampHoverHeight;
		tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
		SetTargetCell(floor, floor.GetCellAt(target));

		// 前のスタンプの結果を消す
		step_ = Step::Rise;
		stepTimer_ = 0.0f;
		isLandedThisTick_ = false;

		// 予告から始める。コンボの途中なら硬直は1フレームで終わらせる
		announcementTime_ = tuning.stampAnnouncement;
		recoveryTime_ = skipRecovery_ ? 0.0f : tuning.stampRecovery;
		skipRecovery_ = false;
		phase_ = AttackPhase::Announcement;
	}

	int32_t Stamp::Update(const Floor& floor, const Vector3& bossPos, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		(void)bossPos; // 跳んでいる途中の位置はこのクラスが持つ

		// このフレームの結果を消す
		isLandedThisTick_ = false;
		int32_t damage = 0;

		switch (phase_) {
		case AttackPhase::Announcement:
			// その場で止まったまま、警告はプレイヤーについていく
			SetTargetCell(floor, floor.GetCellAt(target));
			TimeDecrease(announcementTime_, AttackPhase::Attack);
			break;

		case AttackPhase::Attack:
			damage = UpdateAir(floor, target, tuning, deltaTime);
			break;

		case AttackPhase::Recovery:
			// 硬直が終わったら警告も消す
			TimeDecrease(recoveryTime_, AttackPhase::None);
			if (phase_ == AttackPhase::None) {
				warningCells_.clear();
				warningCenters_.clear();
			}
			break;

		default:
			break;
		}
		return damage;
	}

	//上昇・滞空・直前予告・落下を進める
	int32_t Stamp::UpdateAir(const Floor& floor, const Vector3& target, const BossTuning& tuning, float deltaTime) {
		stepTimer_ += deltaTime;

		// 段階ごとの進み具合。秒数が0ならすぐ終わる
		auto progress = [&](float duration) {
			if (duration <= 0.0f) {
				return 1.0f;
			}
			return std::clamp(stepTimer_ / duration, 0.0f, 1.0f);
		};

		switch (step_) {
		case Step::Rise: {
			// プレイヤーの頭上へ上がる。行き先はプレイヤーについていく
			SetTargetCell(floor, floor.GetCellAt(target));
			const float t = progress(tuning.stampRiseDuration);
			//上がり始めは速く、頭上で止まるように減速する
			const float ease = 1.0f - (1.0f - t) * (1.0f - t);
			position_ = Lerp(startPos_, AbovePlayer(floor, target), ease);
			if (t >= 1.0f) {
				step_ = Step::Hover;
				stepTimer_ = 0.0f;
			}
			return 0;
		}

		case Step::Hover:
			// 頭上を追いかける。警告もついていく
			SetTargetCell(floor, floor.GetCellAt(target));
			position_ = AbovePlayer(floor, target);
			if (progress(tuning.stampHoverDuration) >= 1.0f) {
				// 落ちる場所を決めて、そのマスの真上に止まる
				lockPos_ = floor.GetCellCenter(targetCell_);
				lockPos_.y += hoverHeight_;
				position_ = lockPos_;
				step_ = Step::Lock;
				stepTimer_ = 0.0f;
			}
			return 0;

		case Step::Lock:
			// 決めた場所の真上で止まって知らせる
			position_ = lockPos_;
			if (progress(tuning.stampLockDuration) >= 1.0f) {
				step_ = Step::Fall;
				stepTimer_ = 0.0f;
			}
			return 0;

		case Step::Fall: {
			// だんだん速く落ちる
			const float t = progress(tuning.stampFallDuration);
			position_ = Lerp(lockPos_, floor.GetCellCenter(targetCell_), t * t);
			if (t < 1.0f) {
				return 0;
			}
			break;
		}
		}

		// 着地した。穴なら落ちる・切り離しの判定はBossBattleが見る
		position_ = floor.GetCellCenter(targetCell_);
		isLandedThisTick_ = true;
		phase_ = AttackPhase::Recovery;

		// プレイヤーが9マスの中にいて、床の高さにいたら当たり
		const Cell playerCell = floor.GetCellAt(target);
		const bool isInside = std::find(warningCells_.begin(), warningCells_.end(), playerCell) != warningCells_.end();
		const bool isOnFloor = std::abs(target.y - floor.GetHeight()) <= tuning.hitHeight;
		if (isInside && isOnFloor) {
			return tuning.damage;
		}
		return 0;
	}

	//着地するマスを決めて、周りの9マスを警告にする。盤面の外は入れない
	void Stamp::SetTargetCell(const Floor& floor, const Cell& cell) {
		targetCell_ = cell;
		warningCells_.clear();
		warningCenters_.clear();
		//真ん中からrange_マス先までを警告にする。0ならプレイヤーのいる1マスだけ
		for (int32_t dz = -range_; dz <= range_; ++dz) {
			for (int32_t dx = -range_; dx <= range_; ++dx) {
				const Cell around = targetCell_ + Cell{ dx, dz };
				if (!floor.Contains(around)) {
					continue;
				}
				warningCells_.push_back(around);
				warningCenters_.push_back(floor.GetCellCenter(around));
			}
		}
	}

	//プレイヤーの頭上の位置。高さは床から滞空の高さぶん上
	Vector3 Stamp::AbovePlayer(const Floor& floor, const Vector3& target) const {
		return Vector3{ target.x, floor.GetHeight() + hoverHeight_, target.z };
	}

	//着地するまでの残り秒数
	float Stamp::GetRemainingLandingTime(const BossTuning& tuning) const {
		if (phase_ != AttackPhase::Attack) {
			return -1.0f;
		}
		// 直前予告の残りと落下の時間
		if (step_ == Step::Lock) {
			return (tuning.stampLockDuration - stepTimer_) + tuning.stampFallDuration;
		}
		// 落下の残り
		if (step_ == Step::Fall) {
			return tuning.stampFallDuration - stepTimer_;
		}
		return -1.0f;
	}

	//スタンプをやめて警告を消す
	void Stamp::Cancel() {
		AttackBase::Cancel();
		warningCells_.clear();
		warningCenters_.clear();
	}
}
