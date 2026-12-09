#pragma once
#include "../../Object/Boss/BossTuning.h"
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;
	class Player;
	class Boss;
	class PlayerHealth;

	//プレイヤーと同時に動くボスとのやりとりで、起きたことをGameに返す
	class BossBattle
	{
	public:
		//このフレームで起きたこと
		enum class Event
		{
			None, //何もなく戦闘を続ける
			BossFell, //ボスが穴に落ちた
			StuckNoMove, //動ける足場がなくなった
			StuckSeparated, //床が分断されてボスのところへ行けなくなった
			PlayerDefeated //プレイヤーのHPが0になった
		};

		//配置し直したときに何も起きていない状態に戻す
		void Reset() { separationNeedsCheck_ = false; }
		//戦闘を始めるときに詰んだか調べなくてよくする
		void ClearSeparationCheck() { separationNeedsCheck_ = false; }

		//ボスの足元が崩れて逃げられずに落ちたらBossFell
		Event CheckBossFooting(const Floor& floor, Boss& boss, const BossTuning& tuning, bool isFloorChanged, const Cell& bossCell);

		//戦闘中の1フレーム
		Event Update(Floor& floor, Player& player, Boss& boss, PlayerHealth& health, const BossTuning& tuning,
			bool isFloorChanged, float deltaTime);

	private:
		//壊しすぎてボスを倒せないか動けなくなったか
		Event CheckStuck(const Floor& floor, const Player& player, const Boss& boss);

		bool separationNeedsCheck_ = false; //床が変わったので詰んだか調べる
	};
}
