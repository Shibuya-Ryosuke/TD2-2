#include "GameOpening.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/FallInConfig.h"
#include "../../Config/OpeningConfig.h"
#include "../../Config/EntranceConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Direction/Screen/FallFollow.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//なめらかに0から1へ
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}
	}

	//ボスの登場と雲の白とスキップの案内を用意する
	void GameOpening::Initialize()
	{
		entrance_.Initialize();
		cover_.Initialize(0.0f);
		skipGuide_.Initialize();
		stage_ = Stage::None;
	}

	//チュートリアルの最後と同じ、白くおおわれて落ちている絵から始め、白を晴らす
	void GameOpening::Begin(Player& player, const Vector3& landing, const Vector3& bossFeet, float yawDeg, StageCamera& camera)
	{
		landing_ = landing;
		bossFeet_ = bossFeet;
		yawDeg_ = yawDeg;
		floorHeight_ = landing.y;
		spin_ = 0.0f;
		player.SetPosition(landing + Vector3{ 0.0f, FallInConfig::kGameFallHeight, 0.0f });
		player.SetPose(PlayerPose::Kind::Flail);
		player.SetVisible(true);
		FallFollow::Apply(camera, player.GetPosition());
		cover_.Initialize(1.0f);
		cover_.FadeOut();
		SetStage(Stage::FallIn);
	}

	//場面を変える
	void GameOpening::SetStage(Stage stage)
	{
		stage_ = stage;
		timer_ = 0.0f;
	}

	//登場しきって立ち、ボスの方を向いて、いつものカメラにする
	void GameOpening::Finish(Player& player, StageCamera& camera)
	{
		entrance_.Skip();
		player.Place(landing_);
		player.SetPose(PlayerPose::Kind::Normal);
		player.SetFacingDirection(bossFeet_ - landing_);
		camera.SetFloorHeight(floorHeight_);
		camera.ResetShot();
		skipGuide_.Hide();
		stage_ = Stage::None;
	}

	//今の場面で映したい所と広さと傾き。落ちてくる胴体は見上げて追い、ボスには寄って、驚くときは二人を映す
	void GameOpening::MakeShot(const Player& player, Vector3& target, float& ortho, float& pitch, float& speed) const
	{
		using namespace OpeningConfig;
		const Vector3 chest = bossFeet_ + Vector3{ 0.0f, kChestHeight, 0.0f };
		target = chest;
		ortho = kBossOrthoSize;
		pitch = 0.0f;
		speed = kFollowSpeed;
		if (stage_ == Stage::Sit)
		{
			target = player.GetPosition() + Vector3{ 0.0f, FallInConfig::kFocusHeight, 0.0f };
			ortho = FallInConfig::kOrthoSize;
			return;
		}
		if (stage_ == Stage::Startle || stage_ == Stage::Return)
		{
			target = (chest + player.GetPosition()) * 0.5f;
			ortho = kBothOrthoSize;
			return;
		}
		const BossEntrance::Stage show = entrance_.GetStage();
		if (show == BossEntrance::Stage::TorsoFall)
		{
			const Vector3 torso = entrance_.GetTorsoPosition();
			const float height = std::clamp((torso.y - bossFeet_.y) / EntranceConfig::kTorsoHeight, 0.0f, 1.0f);
			target = { torso.x, std::max(torso.y, chest.y), torso.z };
			ortho = kTorsoOrthoSize;
			pitch = kLookUpPitch * height;
			speed = kTorsoFollowSpeed;
		}
		else if (show == BossEntrance::Stage::Roar || show == BossEntrance::Stage::Done)
		{
			ortho = kRoarOrthoSize;
		}
	}

	//映し方を目当てへなめらかに寄せ、戻る間はいつもの映し方へ混ぜていく
	void GameOpening::ApplyCamera(float deltaTime, const Player& player, StageCamera& camera)
	{
		Vector3 target{};
		float ortho = 0.0f;
		float pitch = 0.0f;
		float speed = 0.0f;
		MakeShot(player, target, ortho, pitch, speed);
		const float rate = 1.0f - std::exp(-speed * deltaTime);
		focus_ = focus_ + (target - focus_) * rate;
		ortho_ = ortho_ + (ortho - ortho_) * rate;
		pitch_ = pitch_ + (pitch - pitch_) * rate;
		float back = 0.0f;
		if (stage_ == Stage::Return)
		{
			back = Smooth(timer_ / OpeningConfig::kReturnTime);
		}
		camera.SetFloorHeight(floorHeight_);
		camera.SetFocusOffset(camera.GetCenteringOffset(focus_) * (1.0f - back));
		camera.SetOrthoSize(std::lerp(ortho_, camera.GetBaseOrthoSize(), back));
		camera.SetPitchOffset(pitch_ * (1.0f - back));
	}

	//落ちてきて尻もち、ボスの登場、驚いて構える、カメラを戻すの順に進め、登場からはAで飛ばせる
	bool GameOpening::Update(float deltaTime, Floor& floor, Player& player, StageCamera& camera, GameDirection& direction)
	{
		using namespace OpeningConfig;
		if (stage_ == Stage::None)
		{
			return true;
		}
		timer_ += deltaTime;
		cover_.Update(deltaTime);
		const bool canSkip = stage_ == Stage::Entrance || stage_ == Stage::Startle || stage_ == Stage::Return;
		if (canSkip)
		{
			skipGuide_.Show();
		}
		skipGuide_.Update(deltaTime);
		if (canSkip && GameInput::IsEnterTriggered())
		{
			Finish(player, camera);
			return true;
		}
		floor.Tick(deltaTime);

		//チュートリアルと同じ速さと映し方で落ちてきて、着いたら尻もち
		if (stage_ == Stage::FallIn)
		{
			spin_ += FallInConfig::kSpinSpeed * deltaTime;
			Vector3 position = player.GetPosition() - Vector3{ 0.0f, FallInConfig::kMaxFallSpeed * deltaTime, 0.0f };
			player.SetPoseSpin(spin_);
			if (position.y > landing_.y)
			{
				player.SetPosition(position);
				FallFollow::Apply(camera, position);
				return false;
			}
			player.Place(landing_);
			player.SetPose(PlayerPose::Kind::Sit);
			player.PlayLandingParticles();
			floor.Jiggle(floor.GetCellAt(landing_), FallInConfig::kLandJiggle);
			direction.Shake(FallInConfig::kLandShake);
			FallFollow::Apply(camera, landing_);
			focus_ = landing_ + Vector3{ 0.0f, FallInConfig::kFocusHeight, 0.0f };
			ortho_ = FallInConfig::kOrthoSize;
			pitch_ = 0.0f;
			SetStage(Stage::Sit);
			return false;
		}

		//立ち上がってボスの来る方を向いたら、ボスの胴体が落ちてくる
		if (stage_ == Stage::Sit && timer_ >= FallInConfig::kSitTime)
		{
			player.SetPose(PlayerPose::Kind::Normal);
			player.SetFacingDirection(bossFeet_ - landing_);
			entrance_.Begin(bossFeet_, yawDeg_);
			SetStage(Stage::Entrance);
		}
		if (stage_ == Stage::Entrance)
		{
			entrance_.Update(deltaTime, floor, direction);
			if (entrance_.GetStage() == BossEntrance::Stage::Done)
			{
				player.SetFacingDirection(bossFeet_ - landing_);
				player.PlayHopAnimation();
				SetStage(Stage::Startle);
			}
		}
		else if (stage_ == Stage::Startle)
		{
			//ビクッと跳ねて、着いたらハンマーを出して構える
			const float hop = std::clamp(timer_ / kStartleHopTime, 0.0f, 1.0f);
			player.SetPosition(landing_ + Vector3{ 0.0f, 4.0f * kStartleHopHeight * hop * (1.0f - hop), 0.0f });
			if (timer_ - deltaTime < kStartleHopTime && timer_ >= kStartleHopTime)
			{
				player.Place(landing_);
				player.StartSwing();
			}
			if (timer_ >= kStartleTime)
			{
				SetStage(Stage::Return);
			}
		}
		else if (stage_ == Stage::Return && timer_ >= kReturnTime)
		{
			Finish(player, camera);
			return true;
		}
		ApplyCamera(deltaTime, player, camera);
		return false;
	}

	//登場するボスを描く。始まりの演出が終わったらゲームのボスに任せる
	void GameOpening::Draw()
	{
		const bool isShown = stage_ == Stage::Entrance || stage_ == Stage::Startle || stage_ == Stage::Return;
		if (isShown)
		{
			entrance_.Draw();
		}
	}

	//雲の白とスキップの案内を描く
	void GameOpening::DrawScreen()
	{
		cover_.Draw();
		skipGuide_.Draw();
	}
}
