#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "BossAttackParams.h"

namespace App {
	//ボスの単発技の種類。コードで決まり、エディタでは選ぶだけ
	enum class BossAttackType : int32_t {
		Rush,        //突進
		GroundPunch, //地面パンチ
		Melee,       //近接攻撃
		Stamp,       //スタンプ
		Missile,     //ミサイル
		CenterJump,  //中央へ跳んで槍
		Spike,       //突起

		Count,
	};

	//攻撃の種類の数
	inline constexpr int32_t kBossAttackTypeCount = static_cast<int32_t>(BossAttackType::Count);

	//エディタに出す攻撃の名前
	inline constexpr const char* kBossAttackNames[kBossAttackTypeCount] = { "突進", "地面パンチ", "近接攻撃", "スタンプ", "ミサイル", "中央へ跳んで槍", "突起" };
	//JSONに書く攻撃の名前
	inline constexpr const char* kBossAttackIds[kBossAttackTypeCount] = { "Rush", "GroundPunch", "Melee", "Stamp", "Missile", "CenterJump", "Spike" };

	//組み合わせ技の1段
	struct BossComboStep {
		BossAttackType attack = BossAttackType::Rush; //出す攻撃
		int32_t repeat = 1; //続けて何回出すか
		float interval = 0.0f; //1回終わってから次を始めるまでの秒数
	};

	//組み合わせ技。上の段から順に出す
	struct BossCombo {
		std::string name = "組み合わせ技";
		std::vector<BossComboStep> steps;
	};

	//形態で選ばれる技。単発技か組み合わせ技のどちらか
	struct BossMoveEntry {
		bool isCombo = false; //trueなら組み合わせ技
		BossAttackType attack = BossAttackType::Rush; //単発技のとき使う
		std::string comboName; //組み合わせ技のとき名前で選ぶ
		float weight = 1.0f; //選ばれやすさ
	};

	//形態1つ分の設定
	struct BossPhaseData {
		std::string name = "形態";
		int32_t maxHp = 1000; //この形態のHP。尽きたら次の形態へ

		//移動・判断
		float moveSpeed = 1.5f; //移動の速さ。床の大きさの倍率をかける前の値
		bool canJump = true; //1マス飛び越える
		bool evacuateSmallIsland = false; //今いる島が小さいと大きい島へ先回りして移る
		float thinkInterval = 0.0f; //考える間隔の秒数
		float randomness = 0.0f; //迷い。大きいほど点数の低い行動も選ぶ

		//選ばれる技
		std::vector<BossMoveEntry> moves;

		//この形態の攻撃の変数
		BossAttackParams attacks;
	};
}
