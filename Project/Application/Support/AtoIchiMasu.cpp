#include "AtoIchiMasu.h"
#include "../Stage/Floor/Floor.h"
#include <array>

namespace App {
	//今のボスの状況と形態の設定から、光らせるマスを決め直す
	void AtoIchiMasu::Update(const Floor& floor, const Boss& boss) {
		// 前のフレームの結果は使わず、毎回はじめから決める
		cells_.clear();

		// 今の形態でアトイチマスを出さないなら何もしない
		const AtoIchiMasuSettings& settings = boss.GetPhaseController().GetPhase().atoIchiMasu;
		if (!settings.isEnabled) {
			return;
		}

		// 今の状況で出す設定になっていなければ何もしない
		const BossHintSituation situation = boss.GetHintSituation();
		if (!IsSituationOn(settings, situation)) {
			return;
		}

		// 着地の状況なら着地地点、止まっている状況なら切り離しのマス
		if (situation == BossHintSituation::GapJump || situation == BossHintSituation::StampLock) {
			FindLandingCell(floor, boss);
		} else {
			FindIsolateCell(floor, boss);
		}
	}

	//その状況でアトイチマスを出す設定になっているか
	bool AtoIchiMasu::IsSituationOn(const AtoIchiMasuSettings& settings, BossHintSituation situation) const {
		switch (situation) {
		case BossHintSituation::GapJump:
			return settings.onGapJump;
		case BossHintSituation::StampLock:
			return settings.onStampLock;
		case BossHintSituation::RushWindup:
			return settings.onRushWindup;
		case BossHintSituation::Spike:
			return settings.onSpike;
		case BossHintSituation::CenterSpears:
			return settings.onCenterSpears;
		default:
			return false;
		}
	}

	//着地する予定のマスを光らせる。もう崩れているなら光らせなくていい
	void AtoIchiMasu::FindLandingCell(const Floor& floor, const Boss& boss) {
		const Cell landing = boss.GetHintLandingCell();
		if (IsRemaining(floor, landing)) {
			cells_.push_back(landing);
		}
	}

	//ボスの上下左右で1マスだけ残っていたら、そのマスを光らせる
	void AtoIchiMasu::FindIsolateCell(const Floor& floor, const Boss& boss) {
		const Cell bossCell = floor.GetCellAt(boss.GetPosition());
		const std::array<Cell, 4> directions = { { { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 } } };

		// 上下左右で残っているマスを数える。盤面の外は残っていないものとする
		int32_t remainingCount = 0;
		Cell lastCell{};
		for (const Cell& direction : directions) {
			const Cell cell = bossCell + direction;
			if (IsRemaining(floor, cell)) {
				++remainingCount;
				lastCell = cell;
			}
		}

		// 残りが1マスだけなら、そこを落とせば切り離せる
		if (remainingCount == 1) {
			cells_.push_back(lastCell);
		}
	}

	//まだ残っている床か。崩れ始めたマスと切り離されたマスはもうないものとして数える
	bool AtoIchiMasu::IsRemaining(const Floor& floor, const Cell& cell) const {
		if (!floor.Contains(cell) || !floor.IsSolid(cell)) {
			return false;
		}
		if (floor.IsCollapseScheduled(cell) || floor.IsIsolated(cell)) {
			return false;
		}
		return true;
	}
}
