#pragma once
#include <RyoEngine.h>
#include <random>
#include <vector>
#include "AttackBase.h"
#include "../../../Stage/Grid/Cell.h"

namespace App {
	//決まった列のマスから突起をせり上げる
	//予告 → せり上がる → 出たまま → 沈む。ダメージを与えた突起は、再び触れられると壊れる
	//格子にするときは、縦の列と横の列の両方に出して、あとの方の列を少し遅らせる
	class Spike : public AttackBase {
	public:
		//1本の突起
		struct Tower {
			Cell cell{};                  // 出るマス
			RyoEngine::Vector3 center{};  // マスの真ん中の位置
			uint32_t colorRoll = 0;      // 体の色を決める値。突起が消えるまで固定
			float delay = 0.0f;           // 予告が終わってから何秒遅れてせり上がるか
			float rise = 0.0f;            // 出ている割合。0で出ていない、1で出きっている
			bool isWarningVisible = false; // 予告の板を出すか。出る直前は点滅する
			bool hasDamagedPlayer = false; // この突起でプレイヤーにダメージを与えたか
			bool wasTouchingPlayer = false; // 前のフレームでプレイヤーに触れていたか
		};

		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		//外周に突起をせり上げ、形態が終わるまで残す
		void StartPerimeter(const Floor& floor, const BossTuning& tuning);
		//田の内側の区画を0～3で返す。外周と中央の列は-1
		static int32_t GetSection(const Floor& floor, const Cell& cell);
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override; //当たったらダメージ
		int32_t UpdateForPlayer(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime, bool canDamagePlayer);
		//突起を全部消してやめる
		void Cancel() override;

		//今ある突起
		const std::vector<Tower>& GetTowers() const { return towers_; }
		bool IsPerimeter() const { return isPerimeter_; } // 第3形態の外周に残る突起か
		//出る直前で予告を点滅させているか。警告のビックリマークで使う
		bool IsFinalWarning() const { return IsActive() && elapsed_ >= warning_ - blinkTime_; }
		//全部沈み終わるまでの残り秒数。アトイチマスで使う
		float GetRemainingTime() const { return endTime_ - elapsed_; }
		//プレイヤーが入れないマス
		const std::vector<Cell>& GetBlockingCells() const { return blockingCells_; }
		//見た目に使う大きさ
		const RyoEngine::Vector2& GetTileSize() const { return tileSize_; }
		float GetHeight() const { return height_; }
		float GetWidth() const { return width_; }

	private:
		void StartTowers(const Floor& floor, const BossTuning& tuning, bool isPerimeter, const Cell& bossCell);
		//決まった列の、崩れていないマスに突起を置く。格子なら反対向きの列も遅らせて置く
		void BuildTowers(const Floor& floor, const BossTuning& tuning, const Cell& bossCell);
		//田の形に並べて、ボスの区画ともう1区画を空ける
		void BuildSectionTowers(const Floor& floor, const BossTuning& tuning, int32_t bossSection);
		void AddTower(const Floor& floor, const Cell& cell, float delay);
		//1つの向きの列に突起を置く。isAlongZならxを決めてzの方向に伸びる列
		void AddLines(const Floor& floor, bool isAlongZ, int32_t offset, int32_t spacing, float delay);
		//そのマスにもう突起があるか
		bool HasTower(const Cell& cell) const;
		//崩れたマスや崩れる予定のマスの突起を消す
		void RemoveBrokenTowers(const Floor& floor);
		//今の時刻で、delay秒遅れて出る突起が出ている割合
		float CalculateRise(float delay) const;
		//delay秒遅れて出る突起の予告の板を出すか
		bool CalculateWarningVisible(float delay) const;
		//プレイヤーが出ている突起に重なっているか
		bool IsTouching(const Tower& tower, const RyoEngine::Vector3& target) const;

	private:
		std::vector<Tower> towers_;       // 今ある突起
		std::vector<Cell> blockingCells_; // プレイヤーが入れないマス
		std::mt19937 random_{ std::random_device{}() }; // 空ける区画と突起の色の抽選
		bool isPerimeter_ = false;       // 外周の突起は沈まない
		float elapsed_ = 0.0f;            // 始めてからの秒数
		float sinkStart_ = 0.0f;          // 全部の突起が沈み始める時刻
		float endTime_ = 0.0f;            // 全部沈み終わる時刻

		// Startで今の形態の値を写す
		float warning_ = 0.0f;            // 予告の秒数
		float riseDuration_ = 0.0f;       // せり上がる秒数
		float holdDuration_ = 0.0f;       // 全部出きってから沈み始めるまでの秒数
		float sinkDuration_ = 0.0f;       // 沈む秒数
		float height_ = 0.0f;             // 突起の高さ
		float width_ = 0.0f;              // 突起の太さ

		RyoEngine::Vector2 tileSize_{};   // 1マスの大きさ
		float blinkTime_ = 0.75f;         // 出る何秒前から予告を点滅させるか
		float blinkSpeed_ = 5.0f;         // 予告の点滅の速さ。1秒に何回
		float touchRate_ = 0.625f;        // 突起の太さに対する当たりの半分の大きさ
	};
}
