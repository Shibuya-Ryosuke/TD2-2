#pragma once
#include <vector>
#include "../Object/Boss/Boss.h"
#include "../Stage/Grid/Cell.h"

namespace App {
	class Floor;

	//お助け機能アトイチマス。ここを落とせば決まる、というマスを光らせる
	//光らせる状況は形態ごとにBossPhaseTableのエディタで決める
	//・着地地点：ボスが着地する予定のマス。落とせば着地に失敗して落ちる
	//・切り離し：ボスの上下左右で1マスだけ残っているマス。落とせばボスの島が切り離される
	class AtoIchiMasu {
	public:
		//今のボスの状況と形態の設定から、光らせるマスを決め直す。毎フレーム呼ぶ
		void Update(const Floor& floor, const Boss& boss);
		//光らせるマスを消す
		void Clear() { cells_.clear(); }
		//光らせるマス
		const std::vector<Cell>& GetCells() const { return cells_; }

	private:
		//その状況でアトイチマスを出す設定になっているか
		bool IsSituationOn(const AtoIchiMasuSettings& settings, BossHintSituation situation) const;
		//着地する予定のマスを光らせる
		void FindLandingCell(const Floor& floor, const Boss& boss);
		//ボスの上下左右で1マスだけ残っていたら、そのマスを光らせる
		void FindIsolateCell(const Floor& floor, const Boss& boss);
		//まだ残っている床か。崩れ始めたマスはもうないものとして数える
		bool IsRemaining(const Floor& floor, const Cell& cell) const;

	private:
		std::vector<Cell> cells_; // 光らせるマス
	};
}
