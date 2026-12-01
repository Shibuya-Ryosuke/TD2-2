#pragma once
#include <string>
#include <vector>
#include "BossPhaseData.h"

namespace App {
	class Boss;

	//ボスの形態と組み合わせ技の一覧。JSONに保存して、デバッグ時はImGuiで追加・削除・編集する
	//表はゲーム中ずっと1つだけで、ボスは毎回ここを読む
	class BossPhaseTable {
	public:
		//保存するフォルダを決める
		static void SetFolderPath(const std::string& folderPath);
		//ファイルから読む。読めなければ初期の形態を作ってfalse
		static bool Load();
		//ファイルに書く
		static void Save();

		//形態の一覧。いつも1つ以上ある
		static const std::vector<BossPhaseData>& GetPhases();
		//組み合わせ技の一覧
		static const std::vector<BossCombo>& GetCombos();
		//名前で組み合わせ技を探す。なければnullptr
		static const BossCombo* FindCombo(const std::string& name);
		//全部の形態で共通の値
		static const BossCommonSettings& GetCommon();

		//エディタの画面を出す。bossを渡すとデバッグ用のボタンも出る
		static void DrawEditor(Boss* boss);

	private:
		static BossPhaseTable& GetInstance();

		//ファイルがないときの形態を作る
		void CreateDefault();
		//Unity版のプロトタイプと同じ3つの形態と組み合わせ技を作る
		void CreateUnityPhases();
		//保存するファイルの場所
		std::string GetFullPath() const;
		//ほかの組み合わせ技とかぶらない名前を作る
		std::string MakeUniqueComboName(const std::string& base) const;

		//技一覧のタブ
		void DrawMoveListTab(Boss* boss);
		void DrawSingleAttacks(Boss* boss);
		void DrawComboList();
		void DrawComboDetail(BossCombo& combo, Boss* boss);

		//形態のタブ
		void DrawPhaseTab(Boss* boss);
		void DrawPhaseSelector();
		void DrawPhaseBasic(BossPhaseData& phase);
		void DrawPhaseMoves(BossPhaseData& phase);
		void DrawPhaseAttackParams(BossPhaseData& phase);
		void DrawPhaseAtoIchiMasu(BossPhaseData& phase);
		void DrawPhaseDebug(Boss& boss);

		//全部の形態で共通の値
		void DrawCommon();

		BossCommonSettings common_;
		std::vector<BossPhaseData> phases_;
		std::vector<BossCombo> combos_;
		std::string folderPath_;
		int32_t selected_ = 0; //エディタで選んでいる形態
		int32_t selectedCombo_ = 0; //エディタで選んでいる組み合わせ技
		bool isDirty_ = false; //保存していない変更があるか
		bool isConfirmingUnityReset_ = false; //Unity版で作り直すかの確認を出しているか

		//保存するファイルの名前
		static inline const std::string kFileName = "BossPhases.json";
	};
}
