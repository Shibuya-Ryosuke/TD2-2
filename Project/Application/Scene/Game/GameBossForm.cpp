#include "Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossFormConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Boss/Phase/BossPhaseTable.h"
#include <cmath>
#include <imgui.h>
#include <iterator>
#include <string>
#include <vector>

using namespace RyoEngine;

//Gameのうち、ボスが次の形態へ変わるときに戦闘を止めて、ぷるぷるボヨン！と変身を見せる流れ
namespace App
{
	//戦闘中にボスの形態が進んでいたら、形態が変わる演出を始めてtrue
	bool Game::CheckFormChange()
	{
		const int32_t phaseIndex = boss_->GetPhaseController().GetIndex();
		//試しに形態を戻したときは、そこから数え直す
		if (phaseIndex < knownPhase_)
		{
			knownPhase_ = phaseIndex;
			return false;
		}
		if (phaseIndex == knownPhase_ || boss_->IsDefeated())
		{
			return false;
		}
		knownPhase_ = phaseIndex;
		formShow_.Start(phaseIndex);
		Audio::PlaySE(SoundConfig::kBossCharge, SoundConfig::kSeVolume);
		phase_ = GamePhase::BossTransform;
		return true;
	}

	//形態が変わる演出を進めて、ボヨン！の瞬間にボスの足元から床を輪のように跳ねさせて揺らし、終わったら戦闘へ戻る
	void Game::UpdateBossForm(float deltaTime)
	{
		using namespace BossFormConfig;
		if (formShow_.Update(deltaTime))
		{
			Floor& floor = floors_.GetCurrent();
			const Vector3 center = boss_->GetPosition();
			const float tileSize = floor.GetTileSizeX();
			std::vector<int32_t> steps(floor.GetTileCount(), -1);
			for (size_t i = 0; i < steps.size(); ++i)
			{
				const Vector3 cell = floor.GetCellCenter(floor.ToCell(i));
				steps[i] = static_cast<int32_t>(std::lround(std::hypot(cell.x - center.x, cell.z - center.z) / tileSize));
			}
			floor.Bounce(steps, kWaveHeight, kWaveStepDelay, kWaveSpeed, kWaveDamping);
			direction_.Shake(kBoingShake);
			Audio::PlaySE(SoundConfig::kBossGroundPunch, SoundConfig::kSeVolume);
		}
		if (!formShow_.IsActive())
		{
			phase_ = GamePhase::Battle;
		}
	}

	//形態が変わる演出の見た目をボスに渡し、ふちの光は落ちる間のパーツのボスにも渡す
	//HPゲージは、形態が進んで演出を待っている間と、ボヨン！までは0のまま待たせる
	void Game::ApplyFormLook()
	{
		const BossFormLook look = formShow_.GetLook();
		boss_->SetFormLook(look);
		bossFall_.SetGlow(look.rim, look.rimColor);
		const bool isWaitingShow = boss_->GetPhaseController().GetIndex() > knownPhase_;
		const bool isBeforeBoing = formShow_.IsActive() && !formShow_.IsBoinged();
		gameUi_.SetGaugeHold(isWaitingShow || isBeforeBoing);
	}

	//押したらボスが前の形態から次の形態へ変わる演出をすぐ見せるエディタ。戦闘中だけ押せて、そのまま次の形態で戦闘が続く
	void Game::DrawFormEditor()
	{
#ifdef NRELEASE
		if (!ImGui::Begin("ボスの形態変化演出"))
		{
			ImGui::End();
			return;
		}
		const bool canShow = phase_ == GamePhase::Battle && !isCleared_ && !isGameOver_ && !transition_.IsBusy();
		if (!canShow)
		{
			ImGui::Text("戦闘中だけ押せるよ");
			ImGui::End();
			return;
		}
		const int32_t phaseCount = static_cast<int32_t>(BossPhaseTable::GetPhases().size());
		static const char* const kNames[] = { "第一", "第二", "第三", "第四", "第五", "第六" };
		const int32_t nameCount = static_cast<int32_t>(std::size(kNames));
		for (int32_t from = 0; from + 1 < phaseCount && from + 1 < nameCount; ++from)
		{
			const std::string label = std::string(kNames[from]) + "形態 → " + kNames[from + 1] + "形態";
			if (ImGui::Button(label.c_str()))
			{
				//変わる前の形態の満タンのゲージとふちの色にしてから、ボスを次の形態にすると、次のフレームで演出が始まる
				boss_->DebugForcePhase(from + 1);
				knownPhase_ = from;
				formShow_.SetShownPhase(from);
				gameUi_.SnapGauge(from);
			}
		}
		ImGui::End();
#endif
	}
}
