#pragma once
#include <RyoEngine.h>
#include <vector>
#include "AttackBase.h"
#include "../../../Stage/Grid/Cell.h"

namespace App {
	//決まった列のマスから突起をせり上げる
	//予告 → せり上がる → 出たまま → 沈む。出ている間は壁になり、重なったプレイヤーにダメージ
	class Spike : public AttackBase {
	public:
		//1本の突起
		struct Tower {
			Cell cell{};                  // 出るマス
			RyoEngine::Vector3 center{};  // マスの真ん中の位置
		};

		void Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) override;
		int32_t Update(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) override; //当たったらダメージ
		//突起を全部消してやめる
		void Cancel() override;

		//今ある突起
		const std::vector<Tower>& GetTowers() const { return towers_; }
		//突起が出ている割合。0で出ていない、1で出きっている
		float GetRise() const { return rise_; }
		//予告の板を出すか。出る直前は点滅する
		bool IsWarningVisible() const;
		//全部沈み終わるまでの残り秒数。アトイチマスで使う
		float GetRemainingTime() const { return warning_ + lifetime_ + sinkDuration_ - elapsed_; }
		//プレイヤーが入れないマス
		const std::vector<Cell>& GetBlockingCells() const { return blockingCells_; }
		//見た目に使う大きさ
		const RyoEngine::Vector2& GetTileSize() const { return tileSize_; }
		float GetHeight() const { return height_; }
		float GetWidth() const { return width_; }

	private:
		//決まった列の、崩れていないマスに突起を置く
		void BuildTowers(const Floor& floor, const BossTuning& tuning);
		//崩れたマスと切り離されたマスの突起を消す
		void RemoveBrokenTowers(const Floor& floor);
		//今の時刻で突起が出ている割合
		float CalculateRise() const;
		//プレイヤーが突起に重なっているか
		bool IsTouching(const Floor& floor, const RyoEngine::Vector3& target) const;

	private:
		std::vector<Tower> towers_;       // 今ある突起
		std::vector<Cell> blockingCells_; // プレイヤーが入れないマス
		float elapsed_ = 0.0f;            // 始めてからの秒数
		float rise_ = 0.0f;               // 突起が出ている割合

		// Startで今の形態の値を写す
		float warning_ = 0.0f;            // 予告の秒数
		float riseDuration_ = 0.0f;       // せり上がる秒数
		float lifetime_ = 0.0f;           // 出てから沈み始めるまでの秒数
		float sinkDuration_ = 0.0f;       // 沈む秒数
		float height_ = 0.0f;             // 突起の高さ
		float width_ = 0.0f;              // 突起の太さ

		RyoEngine::Vector2 tileSize_{};   // 1マスの大きさ
		float blinkTime_ = 0.75f;         // 出る何秒前から予告を点滅させるか
		float blinkSpeed_ = 5.0f;         // 予告の点滅の速さ。1秒に何回
		float touchRate_ = 0.625f;        // 突起の太さに対する当たりの半分の大きさ
	};
}
