#include "BossFallFlow.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossConfig.h"
#include "../../Config/BossFallConfig.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/FloorConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/LayerFloors.h"
#include <vector>
#include "SpawnPlanner.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return clamped * clamped * (3.0f - 2.0f * clamped);
		}
	}

	//プレイヤーを動かせない場面か
	bool BossFallFlow::IsLockedPhase(GamePhase phase)
	{
		if (phase == GamePhase::Descent || phase == GamePhase::LandingImpact)
		{
			return true;
		}
		return false;
	}

	//段階を変えて、その段階の場面にする
	void BossFallFlow::SetStage(Stage stage)
	{
		stage_ = stage;
		stageTimer_ = 0.0f;
		if (stage == Stage::ZoomIn || stage == Stage::Drop || stage == Stage::Slam || stage == Stage::Widen)
		{
			phase_ = GamePhase::Descent;
		}
		else
		{
			phase_ = GamePhase::LandingImpact;
		}
	}

	//ドスンなどの大事な瞬間に、エンジンの時を止めて一瞬止める
	void BossFallFlow::StartHitStop(float duration)
	{
		if (!previousTimeScale_.has_value())
		{
			previousTimeScale_ = GetTimeScale();
		}
		SetTimeScale(0.0f);
		hitStop_ = duration;
	}

	//一瞬止めていた時の速さを元に戻す
	void BossFallFlow::RestoreTime()
	{
		hitStop_ = 0.0f;
		if (previousTimeScale_.has_value())
		{
			SetTimeScale(*previousTimeScale_);
			previousTimeScale_.reset();
		}
	}

	void BossFallFlow::BeginSeated(const Vector3& feet, const StageCamera& camera)
	{
		const Vector3 forward = camera.GetViewForward();
		show_.Begin(feet, ToYawDeg({ -forward.x, 0.0f, -forward.z }) + BossFallConfig::kFaceCameraOffsetDeg);
		show_.Slam();
		show_.Update(0.0f);
	}

	void BossFallFlow::UpdateSeated(float deltaTime, const StageCamera& camera)
	{
		damage_.Update(deltaTime, camera);
		show_.Update(deltaTime);
	}

	//タコ殴りの1発で、むにゅっと大きくつぶれて白く光り、ダメージの数字を出して、2つの音を交互に鳴らす
	void BossFallFlow::HitSeated(int32_t damage)
	{
		show_.Hit(BossBeatConfig::kHitSquash);
		damage_.Play(show_.GetFeet(), damage);
		const char* sound = SoundConfig::kBossHit1;
		if (seatedHitCount_ % 2 == 1)
		{
			sound = SoundConfig::kBossHit2;
		}
		++seatedHitCount_;
		Audio::PlaySE(sound, SoundConfig::kSeVolume);
	}

	//座りこんだボスを、squashだけむぎゅっとつぶして白く光らせる
	void BossFallFlow::PokeSeated(float squash)
	{
		show_.Hit(squash);
	}

	//ボスをパーツのボスに入れかえてカメラを寄せ始め、プレイヤーは上の層の近くの足場へ着地しなおさせる
	void BossFallFlow::BeginDrop(LayerFloors& floors, Player& player, Boss& boss, const StageCamera& camera, float damageRate, int32_t timeDamageBonus)
	{
		timeBonus_ = std::max(timeDamageBonus, 0);
		rateHundredths_ = static_cast<int32_t>(std::lround(damageRate * 100.0f));
		isTimerHeld_ = timeBonus_ > 0;
		//式に見せる小数2けたの倍率で計算して、式と合計がずれないようにする
		fallDamage_ = static_cast<int32_t>(std::lround(static_cast<float>(BossConfig::kBossFallDamage * rateHundredths_) / 100.0f)) + timeBonus_;
		floors.EnsureBelow();
		const Floor& current = floors.GetCurrent();
		const Floor& below = *floors.GetBelow();
		upperHeight_ = current.GetHeight();
		lowerHeight_ = below.GetHeight();
		isAdvanced_ = false;

		//跳んでいる途中なら着く先から、近くの立てる足場を探す
		Vector3 stand = player.GetPosition();
		if (player.IsJumping())
		{
			stand = current.GetCellCenter(player.GetJumpDestination());
		}
		settleFrom_ = player.GetPosition();
		//落ちている間にヒビの入ったタイルは割れきって穴になるので、崩れる予定のマスには立たせない
		std::vector<Cell> cracking;
		for (int32_t z = 0; z < current.GetDepth(); ++z)
		{
			for (int32_t x = 0; x < current.GetWidth(); ++x)
			{
				const Cell cell = { x, z };
				if (current.IsSolid(cell) && current.IsCollapseScheduled(cell))
				{
					cracking.push_back(cell);
				}
			}
		}
		settleTo_ = SpawnPlanner::FindStandAvoiding(current, stand, cracking);
		isSettled_ = false;

		//ボスは下の層の着地点へ落ちて、パーツのボスはカメラの方を少しななめに向く
		if (boss.GetPhaseController().WillEnterSeatedPhase(fallDamage_))
		{
			//空中で横にすべらないように真下のマスへ落とし、まん中へはコーティングが剥がれたあとに歩かせる
			bossLanding_ = SpawnPlanner::FindNearestStand(below, boss.GetPosition());
			//ボスを倒す層になるので、柵だけからお城に変える
			floors.SetFinalLayer(floors.GetLayer() + 1);
		}
		else
		{
			bossLanding_ = SpawnPlanner::FindBossPosition(below, boss.GetPosition());
		}
		const Vector3 forward = camera.GetViewForward();
		show_.Begin(boss.GetPosition(), ToYawDeg({ -forward.x, 0.0f, -forward.z }) + BossFallConfig::kFaceCameraOffsetDeg);
		boss.SetFade(0.0f);

		camera_.Begin(camera);
		isPlayerZoomStarted_ = false;
		playerZoomTimer_ = 0.0f;
		hitStop_ = 0.0f;
		isGetUpDecided_ = false;
		isBossStaysDown_ = false;
		isBossRevealed_ = false;
		SetStage(Stage::ZoomIn);
	}

	//場面ごとに1フレーム進める
	BossFallFlow::Result BossFallFlow::Update(float deltaTime, LayerFloors& floors, Player& player, Boss& boss, StageCamera& camera, GameDirection& direction)
	{
		Result result{};

		//一瞬止めている間は何も進めない
		if (hitStop_ > 0.0f)
		{
			hitStop_ -= deltaTime;
			if (hitStop_ <= 0.0f)
			{
				RestoreTime();
			}
			return result;
		}

		stageTimer_ += deltaTime;
		damage_.Update(deltaTime, camera);
		//ボスが落ちていくまでの間も、ヒビの入ったタイルの時間を進めて、割れきったら穴にして落とす
		if (stage_ == Stage::ZoomIn || stage_ == Stage::Drop)
		{
			floors.GetCurrent().Tick(deltaTime);
		}
		//式を吸いこんだ合計が叩きつけられて着いたら、一瞬止めて画面を揺らす
		if (damage_.ConsumeTotalImpact())
		{
			direction.Shake(BossDamageConfig::kTotalShake);
			StartHitStop(BossDamageConfig::kTotalHitStop);
		}
		//ドスンのあと、ボーナスの時計がタイマーから飛び出したらタイマーを消す
		if (isTimerHeld_ && isAdvanced_ && damage_.IsClockLaunched())
		{
			isTimerHeld_ = false;
		}
		if (stage_ == Stage::ZoomIn)
		{
			UpdateZoomIn(floors, player, boss, camera);
		}
		else if (stage_ == Stage::Drop)
		{
			UpdateDrop(deltaTime, floors, boss, camera, direction, result);
		}
		else if (stage_ == Stage::Slam)
		{
			UpdateSlam(camera);
		}
		else if (stage_ == Stage::Widen)
		{
			UpdateWiden(floors, player, camera);
		}
		else if (stage_ == Stage::Dive)
		{
			UpdateDive(deltaTime, floors, player, boss, camera, direction);
		}
		else if (stage_ == Stage::Land)
		{
			UpdateLand(deltaTime, floors, player, camera);
		}
		else
		{
			UpdateGetUp(floors, boss, camera, result);
		}
		//着いてから尻もちで座っている間も進めて、立ち上がらせる
		if (stage_ == Stage::Land || stage_ == Stage::GetUp)
		{
			spring_.Update(deltaTime, player);
		}
		show_.Update(deltaTime);
		return result;
	}

	//ボスへ寄りながら今の層のタイルを透かして、ボスは足元がなくなって「えっ」となる
	void BossFallFlow::UpdateZoomIn(LayerFloors& floors, Player& player, Boss& boss, StageCamera& camera)
	{
		//跳んでいる途中だったプレイヤーは近くの足場へ小さく跳んで立ちなおす
		if (!isSettled_)
		{
			const float t = std::clamp(stageTimer_ / BossFallConfig::kSettleTime, 0.0f, 1.0f);
			Vector3 position = settleFrom_ + (settleTo_ - settleFrom_) * t;
			position.y += 4.0f * BossFallConfig::kSettleHop * t * (1.0f - t);
			player.SetPosition(position);
			if (t >= 1.0f)
			{
				player.Place(settleTo_);
				isSettled_ = true;
			}
		}

		const float t = stageTimer_ / BossFallConfig::kZoomInTime;
		camera_.Focus(camera, show_.GetFocus(), BossFallConfig::kBossZoomOrthoSize, t);
		SetTopFade(floors, 1.0f + (BossFallConfig::kTileFadeAlpha - 1.0f) * Smooth(t));
		if (t < 1.0f)
		{
			return;
		}

		//寄りきったらじたばた落ち始める
		if (!isSettled_)
		{
			player.Place(settleTo_);
			isSettled_ = true;
		}
		descent_.Begin(boss.GetPosition(), bossLanding_);
		show_.StartFlail();
		RyoEngine::Audio::PlaySE(SoundConfig::kBossFall, SoundConfig::kSeVolume);
		SetStage(Stage::Drop);
	}

	//ボスはじたばた落ちてカメラがついていき、着いたらドスンと叩きつけられて層を進める
	void BossFallFlow::UpdateDrop(float deltaTime, LayerFloors& floors, Boss& boss, StageCamera& camera, GameDirection& direction, Result& result)
	{
		const bool isLanded = descent_.Advance(deltaTime, floors.GetCurrent(), boss);
		show_.SetFeet(boss.GetPosition());
		camera_.Focus(camera, show_.GetFocus(), BossFallConfig::kBossZoomOrthoSize, 1.0f);
		if (!isLanded)
		{
			return;
		}

		//着いたら怒りと残り時間を反映した落下ダメージを入れて層を1つ進める
		result.bossDamage += fallDamage_;
		floors.AdvanceLayer();
		isAdvanced_ = true;
		result.isArrived = true;

		//ドスンでつぶれて煙が出て、画面と床が揺れる。赤白にチカチカして、頭の上にダメージの数字が飛び出し、星とかけらがはじける。あとから残り時間のボーナスが足される
		show_.Slam();
		show_.StartDamageBlink();
		Audio::PlaySE(SoundConfig::kBossFallLanding, SoundConfig::kSeVolume);
		damage_.PlayFormula(boss.GetPosition(), BossConfig::kBossFallDamage, rateHundredths_, timeBonus_, fallDamage_);
		direction.Shake(BossFallConfig::kSlamShake);
		Floor& lower = floors.GetCurrent();
		lower.Jiggle(lower.GetCellAt(boss.GetPosition()), BossFallConfig::kSlamJiggle);
		SetStage(Stage::Slam);
		StartHitStop(BossFallConfig::kHitStopTime);
	}

	//座りこんで頭を押さえるのを寄ったまま見せる。ダメージの式があれば、合計がドン！と出て少しするまで寄ったまま
	void BossFallFlow::UpdateSlam(StageCamera& camera)
	{
		camera_.Focus(camera, show_.GetFocus(), BossFallConfig::kBossZoomOrthoSize, 1.0f);
		const float holdTime = std::max(BossFallConfig::kSlamHoldTime, damage_.GetHoldTime());
		if (stageTimer_ < holdTime)
		{
			return;
		}
		camera_.Cut(camera);
		SetStage(Stage::Widen);
	}

	//両方の層を映す所まで引いて透かしたタイルを戻し、引ききったら足場ごとぐっと沈み始める
	void BossFallFlow::UpdateWiden(LayerFloors& floors, Player& player, StageCamera& camera)
	{
		const float t = stageTimer_ / BossFallConfig::kWideReturnTime;
		camera_.Wide(camera, upperHeight_, lowerHeight_, t);
		SetTopFade(floors, BossFallConfig::kTileFadeAlpha + (1.0f - BossFallConfig::kTileFadeAlpha) * Smooth(t));
		if (t < 1.0f)
		{
			return;
		}
		SetTopFade(floors, 1.0f);
		spring_.Begin(player.GetPosition(), playerLanding_, player);
		SetStage(Stage::Dive);
	}
}
