#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include "BossAttackParams.h"

namespace App {
	//ボスの単発技の種類。コードで決まり、エディタでは選ぶだけ
	enum class BossAttackType : int32_t {
		Rush,        //突進
		GroundPunch, //地面パンチ
		Stamp,       //スタンプ
		Missile,     //ミサイル
		CenterJump,  //中央へ跳んで槍
		Spike,       //突起
		SpearVolley, //一斉射撃

		Count,
	};

	//攻撃の種類の数
	inline constexpr int32_t kBossAttackTypeCount = static_cast<int32_t>(BossAttackType::Count);

	//エディタに出す攻撃の名前
	inline constexpr const char* kBossAttackNames[kBossAttackTypeCount] = { "突進", "地面パンチ", "スタンプ", "ミサイル", "中央へ跳んで槍", "突起", "一斉射撃" };
	//JSONに書く攻撃の名前
	inline constexpr const char* kBossAttackIds[kBossAttackTypeCount] = { "Rush", "GroundPunch", "Stamp", "Missile", "CenterJump", "Spike", "SpearVolley" };

	//攻撃していない間のボスの動き方
	enum class BossMoveStyle : int32_t {
		Chase,        //プレイヤーを追いかける
		CircleIsland, //自分のいる島の外周を回る
		KeepDistance, //プレイヤーと決めた距離を保つ
		RunAway,      //プレイヤーから逃げる

		Count,
	};

	//動き方の種類の数
	inline constexpr int32_t kBossMoveStyleCount = static_cast<int32_t>(BossMoveStyle::Count);
	//エディタに出す動き方の名前
	inline constexpr const char* kBossMoveStyleNames[kBossMoveStyleCount] = { "追いかける", "島の外周を回る", "距離を保つ", "逃げる" };
	//JSONに書く動き方の名前
	inline constexpr const char* kBossMoveStyleIds[kBossMoveStyleCount] = { "Chase", "CircleIsland", "KeepDistance", "RunAway" };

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

	//アトイチマスを出すかどうか。状況ごとに決める
	struct AtoIchiMasuSettings {
		bool isEnabled = true;       //アトイチマスを出すか
		bool onGapJump = false;      //1マス飛び越えのジャンプの着地地点
		bool onRushWindup = false;   //突進の予備動作で止まっている間の、あと1マスで切り離せるマス
		bool onSpike = false;        //突起を出して止まっている間の、あと1マスで切り離せるマス
		bool onStampLock = false;    //スタンプの直前予告の間の着地地点
		bool onSpears = false;       //槍を撃っている間の、あと1マスで切り離せるマス
	};

	//怒りの段階1つ。その層でハンマーで壊したマスの数で段階が上がる
	struct BossAngerStep {
		int32_t minBroken = 0;          //その層で壊したマスがこの数からこの段階
		float damageRate = 1.0f;        //落としたときの落下ダメージにかける倍率
		float moveSpeedRate = 1.0f;     //移動の速さにかける倍率
		float announcementRate = 1.0f;  //攻撃の予告の秒数にかける倍率。小さいほど短い
		float finalWarningRate = 1.0f;  //直前の予告の秒数にかける倍率。小さいほど短い
		float attackSpeedRate = 1.0f;   //攻撃の速さの倍率。大きいほど速い
	};

	//怒りの段階の数
	inline constexpr int32_t kBossAngerStepCount = 5;

	//全部の形態で共通の値
	struct BossCommonSettings {
		int32_t damage = 1;      //攻撃が当たったときに減るハート
		float hitHeight = 2.0f;  //攻撃が上下にどこまで届くか

		//怒りの段階。最初の壊した数と落下ダメージ倍率は前のAngerConfigの値
		std::array<BossAngerStep, kBossAngerStepCount> angerSteps = { {
			{ 0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
			{ 5, 1.5f, 1.0f, 1.0f, 1.0f, 1.0f },
			{ 10, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f },
			{ 15, 3.0f, 1.0f, 1.0f, 1.0f, 1.0f },
			{ 20, 4.0f, 1.0f, 1.0f, 1.0f, 1.0f } } };
	};

	//形態1つ分の設定
	struct BossPhaseData {
		std::string name = "形態";
		int32_t maxHp = 1000; //この形態のHP。尽きたら次の形態へ
		bool isSeated = false; //中央で尻もちをついたまま、ハンマーで攻撃される形態
		int32_t hammerDamage = 100; //ハンマーが当たったときに減るHP

		//移動・判断
		float moveSpeed = 1.5f; //移動の速さ。床の大きさの倍率をかける前の値
		bool canJump = true; //1マス飛び越える
		float approachRange = 2.0f; //プレイヤーにどこまで近づいたら止まるか。床の大きさの倍率をかける前の値
		float jumpHeight = 1.25f; //跳ぶ高さ。床の大きさの倍率をかける前の値
		float gapJumpDuration = 0.0f; //1マス飛び越えの秒数。0なら移動の速さで決まる
		float evacuateJumpDuration = 0.7f; //崩れる床から逃げるときに跳ぶ秒数
		float landingSafetyMargin = 0.0f; //着地してから崩れるまでに欲しい余裕の秒数
		bool evacuateSmallIsland = false; //今いる島が小さいと大きい島へ先回りして移る
		float thinkInterval = 0.0f; //考える間隔の秒数
		float randomness = 0.0f; //迷い。大きいほど点数の低い行動も選ぶ

		//動き方
		BossMoveStyle moveStyle = BossMoveStyle::Chase; //攻撃していない間の動き方
		float keepDistance = 4.0f; //距離を保つときの、プレイヤーからのマスの数
		bool rushFallsIntoHole = false; //突進で穴があっても止まらずに落ちる。ステージの外の手前では止まる
		bool canEvadeCollapse = true; //足元が崩れるときに逃げる。オフなら崩されたらそのまま落ちる
		bool avoidCollapsingCells = true; //崩れる予定のマスに跳ばない。オフなら崩れる予定でも跳んでいく

		//選ばれる技
		std::vector<BossMoveEntry> moves;
		bool hasPerimeterSpikes = false; //形態の間、外周に突起を出す

		//アトイチマスを出す状況
		AtoIchiMasuSettings atoIchiMasu;

		//この形態の攻撃の変数
		BossAttackParams attacks;
	};
}
