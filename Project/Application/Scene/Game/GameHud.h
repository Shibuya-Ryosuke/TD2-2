#pragma once
#include <cstdint>
#include "GamePhase.h"

namespace App
{
	class PlayerHealth;
	class Boss;
	class LayerFloors;
	class BossFallFlow;

	//デバッグ表示に出すもの
	struct GameHudInfo
	{
		int32_t hearts = 0; //プレイヤーのHP
		int32_t layer = 0; //0から数えた層
		int32_t bossHealth = 0; //ボスのHP
		int32_t bossMaxHealth = 0; //今の形態のボスの最大HP
		int32_t bossPhase = 0; //0から数えた今の形態
		int32_t bossPhaseCount = 0; //形態の数
		GamePhase phase = GamePhase::Battle;
		bool isPaused = false;
		float stuckTimer = 0.0f; //詰んだプレイヤーの島が落ちるまで
		int32_t fallDamage = 0; //怒りの倍率をかけた今回の落下ダメージ
		//[アイテム] アイテムは一旦使わないのでコメントアウト
		// bool hasBomb = false;        //十字爆弾を持っているか
		// bool hasJumpBoost = false;   //2マス乗り越えを持っているか
	};

	//Debugのときだけ出るゲームシーンのデバッグ表示
	class GameHud
	{
	public:
		//ゲームシーンの状態から出すものを集める
		static GameHudInfo MakeInfo(const PlayerHealth& health, const LayerFloors& floors, const Boss& boss,
			GamePhase phase, bool isPaused, const BossFallFlow& bossFall, float stuckTimer);

		static void Draw(const GameHudInfo& info);

	private:
		//場面ごとのお知らせ
		static void DrawNotice(const GameHudInfo& info);
	};
}
