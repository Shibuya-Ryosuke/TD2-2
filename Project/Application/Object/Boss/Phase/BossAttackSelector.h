#pragma once
#include <RyoEngine.h>
#include <array>
#include <random>
#include <vector>
#include "BossPhaseData.h"
#include "../BossTuning.h"

namespace App {
	//今の形態の「選ばれる技」から、次に出す技を1つ選ぶ
	//選ぶだけで、技を始めるのはBossがやる
	class BossAttackSelector {
	public:
		//考える間隔の時間を進める
		void Update(float deltaTime);
		//考える間隔が終わって、技を選んでよいか
		bool CanThink() const;
		//考える間隔を最初に戻す。すぐ技を選べるようになる
		void Reset();
		//単発技ごとの、次に選べるようになるまでの時間を進める。ボスが何をしていても毎フレーム呼ぶ
		void TickCooldowns(float deltaTime);

		//使える技の中から選ばれやすさで1つ選んでresultに入れる。選べなかったらfalse
		//選べたら、次に考えるまでの時間を形態の考える間隔にする
		//tileSizeは1マスの大きさで、マスで決めた距離を比べるのに使う
		bool Choose(const BossPhaseData& phase, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& playerPos,
			const BossTuning& tuning, float tileSize, BossMoveEntry& result);

	private:
		//今その技を出せるか
		//distanceInTilesはボスとプレイヤーが何マス離れているか
		bool IsUsable(const BossMoveEntry& move, float distanceInTiles, const BossTuning& tuning) const;
		//単発技を選んだあと、次に選べるようになるまでの秒数。決まっていない技は0
		float GetCooldown(BossAttackType attack, const BossTuning& tuning) const;

	private:
		float thinkTimer_ = 0.0f;                         // 次に考えるまでの残り秒数
		std::array<float, kBossAttackTypeCount> cooldowns_{}; // 単発技ごとの、次に選べるようになるまでの残り秒数
		std::mt19937 random_{ std::random_device{}() };   // 抽選に使う乱数
	};
}
