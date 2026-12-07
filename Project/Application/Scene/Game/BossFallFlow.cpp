#include "BossFallFlow.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossConfig.h"
#include "../../Config/BossFallConfig.h"
#include "../../Config/FloorConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/LayerFloors.h"
#include "SpawnPlanner.h"
#include "ChasePath.h"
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

	void BossFallFlow::HitSeated(int32_t damage)
	{
		show_.Hit(BossFallConfig::kHitSquash);
		damage_.Play(show_.GetFeet(), damage);
		Audio::PlaySE(SoundConfig::kBossHit1, SoundConfig::kSeVolume);
	}

	//ボスをパーツのボスに入れかえてカメラを寄せ始め、プレイヤーは上の層の近くの足場へ着地しなおさせる
	void BossFallFlow::BeginDrop(LayerFloors& floors, Player& player, Boss& boss, const StageCamera& camera, float damageRate, int32_t timeDamageBonus)
	{
		fallDamage_ = static_cast<int32_t>(std::lround(static_cast<float>(BossConfig::kBossFallDamage) * damageRate)) + timeDamageBonus;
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
		settleTo_ = SpawnPlanner::FindNearestStand(current, stand);
		isSettled_ = false;

		//ボスは下の層の着地点へ落ちて、パーツのボスはカメラの方を少しななめに向く
		if (boss.GetPhaseController().WillEnterSeatedPhase(fallDamage_))
		{
			bossLanding_ = below.GetCellCenter({ below.GetWidth() / 2, below.GetDepth() / 2 });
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
		else if (stage_ == Stage::Hop)
		{
			UpdateHop(deltaTime, floors, player, camera);
		}
		else if (stage_ == Stage::Smash)
		{
			UpdateSmash(deltaTime, floors, player, camera);
		}
		else if (stage_ == Stage::Dive)
		{
			UpdateDive(deltaTime, floors, player, boss, camera, direction);
		}
		else if (stage_ == Stage::Land)
		{
			UpdateLand(floors, player, camera);
		}
		else
		{
			UpdateGetUp(floors, boss, camera, result);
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

		//ドスンでつぶれて煙が出て、画面と床が揺れる。赤白にチカチカして、頭の上にダメージの数字が飛び出し、星とかけらがはじける
		show_.Slam();
		show_.StartDamageBlink();
		damage_.Play(boss.GetPosition(), fallDamage_);
		direction.Shake(BossFallConfig::kSlamShake);
		Floor& lower = floors.GetCurrent();
		lower.Jiggle(lower.GetCellAt(boss.GetPosition()), BossFallConfig::kSlamJiggle);
		SetStage(Stage::Slam);
		StartHitStop(BossFallConfig::kHitStopTime);
	}

	//座りこんで頭を押さえるのを寄ったまま見せる
	void BossFallFlow::UpdateSlam(StageCamera& camera)
	{
		camera_.Focus(camera, show_.GetFocus(), BossFallConfig::kBossZoomOrthoSize, 1.0f);
		if (stageTimer_ < BossFallConfig::kSlamHoldTime)
		{
			return;
		}
		camera_.Cut(camera);
		SetStage(Stage::Widen);
	}

	//両方の層を映す所まで引いて、透かしたタイルを戻し、プレイヤーが跳ぶ穴のふちを決める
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

		//下の層の着地点の真上まで、床があるマスをつないで跳んでいく。真上が穴ならとなりまで行って飛びこみ、床なら足元をハンマーで壊す
		diveHole_ = player.GetPosition();
		isSmash_ = true;
		smashCell_ = {};
		std::vector<Vector3> path;
		const Floor* top = GetTopFloor(floors);
		if (top != nullptr)
		{
			const ChasePath chase = ChasePath::Find(*top, player.GetPosition(), playerLanding_);
			if (chase.isFound)
			{
				path = chase.path;
				diveHole_ = chase.hole;
				isSmash_ = chase.isSmash;
				smashCell_ = chase.smashCell;
			}
		}
		hop_.Begin(player.GetPosition(), path, player);
		SetStage(Stage::Hop);
	}
}
