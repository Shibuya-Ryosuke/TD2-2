#include "BossBattle.h"
#include "BossContact.h"
#include "../../Config/BossConfig.h"
#include "../../Object/Player/PlayerHealth.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include "StuckCheck.h"

using namespace RyoEngine;

namespace App
{
	//ボスの足元が崩れたか調べる
	BossBattle::Event BossBattle::CheckBossFooting(const Floor& floor, Boss& boss, const BossTuning& tuning, bool isFloorChanged, const Cell& bossCell)
	{
		//攻撃中に足元が崩れそうならやめて逃げることにする
		boss.TryInterruptUnsafeFooting(floor, tuning);
		if (!isFloorChanged || boss.IsJumping() || !floor.IsHole(bossCell))
		{
			return Event::None;
		}
		//となりの床へ跳んで逃げられなければ落ちる
		if (boss.TryEvadeCollapse(floor, tuning))
		{
			return Event::None;
		}
		return Event::BossFell;
	}

	//戦闘中の1フレーム
	BossBattle::Event BossBattle::Update(Floor& floor, Player& player, Boss& boss, PlayerHealth& health, const BossTuning& tuning,
		bool isFloorChanged, float deltaTime)
	{
		//床が変わったらあとで詰んだか調べ直す
		if (isFloorChanged)
		{
			separationNeedsCheck_ = true;
		}

		//床が減るほど速くなるボスをプレイヤーと同時に動かして、攻撃が当たったらダメージ
		const float bossSpeed = tuning.moveSpeed * (1.0f + BossConfig::kMaxBossSpeedBonus * floor.GetCollapsedFraction());
		const bool wasVulnerable = !health.IsInvincible();
		health.Damage(boss.Tick(floor, player.GetPosition(), tuning, bossSpeed, deltaTime, wasVulnerable));
		if (health.IsDead())
		{
			return Event::PlayerDefeated;
		}

		//地面パンチが地面を叩いたら、歩数だけ遅らせて盤面を跳ねさせる
		const GroundPunch& groundPunch = boss.GetGroundPunch();
		if (groundPunch.IsImpactThisTick()) {
			floor.Bounce(groundPunch.GetSteps(), groundPunch.GetBounceHeight(), groundPunch.GetWaveStepDelay(),
				groundPunch.GetBounceSpeed(), groundPunch.GetBounceDamping());
		}
		//地面パンチが当たったら、外へ向かってマスの数だけ吹っ飛ばす
		if (wasVulnerable && groundPunch.IsHitThisTick()) {
			const Cell& direction = groundPunch.GetKnockbackDirection();
			const Vector3 push = { static_cast<float>(direction.x), 0.0f, static_cast<float>(direction.z) };
			const float tileSize = (direction.x != 0) ? floor.GetTileSizeX() : floor.GetTileSizeZ();
			const float distance = tileSize * static_cast<float>(groundPunch.GetKnockbackCells());
			player.ApplyKnockback(floor, push, distance / tuning.groundPunchKnockbackDuration, tuning.groundPunchKnockbackDuration, tuning.groundPunchKnockbackLiftSpeed, false);
		}

		//ボスの着地した所が穴なら落ちる
		if (boss.LandedThisTick())
		{
			const Cell landedCell = floor.GetCellAt(boss.GetPosition());
			if (floor.IsHole(landedCell))
			{
				return Event::BossFell;
			}
		}

		//ボスに触れていたらハートが減る
		BossContact::Check(player, boss, health);
		if (health.IsDead())
		{
			return Event::PlayerDefeated;
		}
		return CheckStuck(floor, player, boss);
	}

	//床が落ち着いてから詰みを調べる。第三形態は突起のない足場の数も調べ、外周にずっと出ている突起のマスは足場にしない
	BossBattle::Event BossBattle::CheckStuck(const Floor& floor, const Player& player, const Boss& boss)
	{
		constexpr int32_t kThirdPhaseIndex = 2;
		const bool isThirdPhase = boss.GetPhaseController().GetIndex() == kThirdPhaseIndex;
		if ((!separationNeedsCheck_ && !isThirdPhase) || !player.IsGrounded() || player.IsJumping())
		{
			return Event::None;
		}
		//ボスが跳んでいるか攻撃している間は、詰んでいても攻撃が終わるまで待って、床の揺れと攻撃が重ならないようにする
		if (boss.IsBusy())
		{
			return Event::None;
		}
		const Cell playerCell = floor.GetCellAt(player.GetPosition());
		if (!floor.IsSolid(playerCell) || StuckCheck::IsSettling(floor))
		{
			return Event::None;
		}
		//第三形態の外周の突起だけを、床があっても足場にならないマスとして集める。攻撃で出る突起は入れない
		std::vector<Cell> perimeterCells;
		if (isThirdPhase)
		{
			for (const Cell& cell : boss.GetFloorSpikes().GetBlockingCells())
			{
				if (floor.IsPerimeter(cell))
				{
					perimeterCells.push_back(cell);
				}
			}
		}
		if (isThirdPhase && StuckCheck::HasAtMostOneOpenCell(floor, perimeterCells))
		{
			return Event::StuckNoMove;
		}

		//第三形態は外周の突起が出ると床が変わらなくても島が分かれるので、毎回調べる
		const Cell bossCell = floor.GetCellAt(boss.GetPosition());
		const bool needsSeparation = separationNeedsCheck_ || isThirdPhase;
		if (!needsSeparation || boss.IsJumping() || !floor.IsSolid(bossCell))
		{
			return Event::None;
		}
		//ボスかプレイヤーが突起のマスにいる間は、内側へ着地しなおすのを待つ
		for (const Cell& cell : perimeterCells)
		{
			if (cell == bossCell || cell == playerCell)
			{
				return Event::None;
			}
		}
		separationNeedsCheck_ = false;
		switch (StuckCheck::Find(floor, playerCell, bossCell, perimeterCells))
		{
		case StuckCheck::Reason::NoMove:
			return Event::StuckNoMove;
		case StuckCheck::Reason::Separated:
			return Event::StuckSeparated;
		default:
			return Event::None;
		}
	}
}
