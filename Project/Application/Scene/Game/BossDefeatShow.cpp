#include "BossDefeatShow.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossDefeatConfig.h"
#include "../../Direction/BossDefeat/DefeatBossPoses.h"
#include "../../Direction/BossFall/BossFallPoses.h"
#include "../../Direction/GameDirection.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include "../../Stage/Floor/FloorCastle.h"
#include "../../Stage/Floor/LayerFloors.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//0から1を、はじめと終わりがゆっくりになるように変える
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}

		//水平にした向き
		Vector3 Flat(const Vector3& v)
		{
			Vector3 flat = { v.x, 0.0f, v.z };
			if (flat.x * flat.x + flat.z * flat.z < 0.0001f)
			{
				return { 0.0f, 0.0f, -1.0f };
			}
			return Normalize(flat);
		}

		//旗がくるっと回りながら、ぽんと大きくなって元の大きさに戻る大きさ
		float FlagScale(float t)
		{
			const float pop = BossDefeatConfig::kSpinPopScale;
			if (t < 0.3f)
			{
				return pop * Smooth(t / 0.3f);
			}
			return pop + (1.0f - pop) * Smooth((t - 0.3f) / 0.7f);
		}
	}

	//パーツのボスと遠近法のカメラと演出を用意する
	void BossDefeatShow::Initialize()
	{
		rig_.Initialize();
		rig_.SetShader(BossDefeatConfig::kBossShader);
		effects_.Initialize();
		skipGuide_.Initialize();
		perspectiveIndex_ = CameraManager::CreateCamera<TransitionCamera>("BossDefeat");
		perspective_ = CameraManager::GetCamera<TransitionCamera>(perspectiveIndex_);
		perspective_->SetFovY(BossDefeatConfig::kFovY);
		stage_ = Stage::None;
		isStarted_ = false;
	}

	//尻もちのボスをプレイヤーの方へ向け、見上げる旗を決めて、遠近法のカメラに切り替える
	void BossDefeatShow::Start(const Vector3& feet, Player& player, LayerFloors& floors)
	{
		const Floor& floor = floors.GetCurrent();
		feet_ = { feet.x, floor.GetHeight(), feet.z };
		playerFeet_ = player.GetPosition();
		playerFeet_.y = floor.GetHeight();
		player.Land(playerFeet_);
		//後ろへ倒れても柵やプレイヤーに当たらない向きを向く
		forward_ = ChooseForward(floor);
		SetCameraBounds(floor);
		yawDeg_ = std::atan2(forward_.x, forward_.z) * (180.0f / std::numbers::pi_v<float>);
		player.SetPose(PlayerPose::Kind::Normal);
		player.SetFacingDirection(feet_ - playerFeet_);
		isStarted_ = true;
		time_ = 0.0f;
		pale_ = 0.0f;
		heartCount_ = 0;
		isExhaling_ = false;
		isSwapped_ = false;
		jumpCount_ = 0;
		isLanded_ = false;
		pose_ = BossFallPoses::HurtSitPose(0.0f);
		from_ = pose_;
		rig_.SetTilt(0.0f);
		for (size_t i = 0; i < static_cast<size_t>(BossPart::Count); ++i)
		{
			rig_.SetVisible(static_cast<BossPart>(i), true);
		}

		ChooseFlag(floors);
		stageIndex_ = CameraManager::GetActiveIndex();
		CameraManager::SetActive(perspectiveIndex_);
		skipGuide_.Show();
		SetStage(Stage::Zoom);
	}

	//場面を変えて、カメラを切り替える場面ならすぐ合わせる
	void BossDefeatShow::SetStage(Stage stage)
	{
		from_ = pose_;
		stage_ = stage;
		timer_ = 0.0f;
	}

	//場面ごとに進めて、旗とプレイヤーとボスとカメラを動かす。Aで飛ばせる
	bool BossDefeatShow::Update(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera, GameDirection& direction)
	{
		using namespace BossDefeatConfig;
		if (stage_ == Stage::None)
		{
			return true;
		}
		timer_ += deltaTime;
		time_ += deltaTime;
		skipGuide_.Update(deltaTime);
		effects_.Update(deltaTime);
		if (GameInput::IsEnterTriggered())
		{
			Finish(floors, player, camera);
			return true;
		}

		//場面の秒数が過ぎたら次へ。プレイヤーとボスを映す所はパッと切り替える
		const Stage before = stage_;
		if (stage_ == Stage::Zoom && timer_ >= kZoomTime)
		{
			SetStage(Stage::GetUp);
		}
		else if (stage_ == Stage::GetUp && timer_ >= kGetUpTime)
		{
			SetStage(Stage::Tired);
		}
		else if (stage_ == Stage::Tired && timer_ >= kTiredTime)
		{
			SetStage(Stage::LookUp);
		}
		else if (stage_ == Stage::LookUp && timer_ >= kLookUpTime)
		{
			SetStage(Stage::Flag);
		}
		else if (stage_ == Stage::Flag && timer_ >= kFlagTime)
		{
			SetStage(Stage::Cheer);
		}
		else if (stage_ == Stage::Cheer && timer_ >= kCheerTime)
		{
			player.SetPose(PlayerPose::Kind::Normal);
			player.Land(playerFeet_);
			SetStage(Stage::Shock);
			direction.Shake(kShockShake);
		}
		else if (stage_ == Stage::Shock && timer_ >= kShockTime)
		{
			SetStage(Stage::Fall);
		}
		else if (stage_ == Stage::Fall && timer_ >= kFallTime)
		{
			SetStage(Stage::Rest);
		}
		else if (stage_ == Stage::Rest && timer_ >= kRestTime)
		{
			Finish(floors, player, camera);
			return true;
		}
		const bool isCut = stage_ != before && (stage_ == Stage::Cheer || stage_ == Stage::Shock || stage_ == Stage::Fall);

		effects_.SetPink(stage_ == Stage::Cheer);
		//プレイヤーはわーいの間だけ映し、ほかはボスと旗だけにする
		player.SetVisible(stage_ == Stage::Cheer);
		UpdateBoss(deltaTime, floors, direction);
		UpdateFlag(floors, direction);
		UpdatePlayer(player);
		if (isCut)
		{
			MakeShot(player, eye_, target_);
			eye_ = ClampEye(eye_);
		}
		//柵は透かさずに、カメラを柵の内側に寄せてボスを映す
		ApplyCamera(deltaTime, player, direction);
		return false;
	}

	//場面ごとのボスの姿勢と、真っ青のシェーダーと、体ごと倒れるのを決める
	void BossDefeatShow::UpdateBoss(float deltaTime, LayerFloors& floors, GameDirection& direction)
	{
		using namespace BossDefeatConfig;
		float tilt = 0.0f;
		if (stage_ == Stage::Zoom)
		{
			//足場が落ちたときと同じ、頭を押さえた尻もち
			pose_ = BossFallPoses::HurtSitPose(time_);
		}
		else if (stage_ == Stage::GetUp)
		{
			//尻もちからよろよろ立ち上がる
			pose_ = LerpBossPose(from_, BossFallPoses::StandPose(), Smooth(timer_ / kGetUpTime));
		}
		else if (stage_ == Stage::Tired)
		{
			//立ったら前かがみになって、吸いきって吐き始めるたびに頭からうすい湯気をふわっと出す
			float breath = 0.0f;
			pose_ = LerpBossPose(from_, DefeatBossPoses::Tired(time_, breath), Smooth(timer_ / kTiredBlendTime));
			const float phase = std::fmod(time_ / kTiredBreathTime, 1.0f);
			const bool isExhaling = phase >= kTiredInhaleRate;
			if (isExhaling && !isExhaling_)
			{
				effects_.Steam(rig_.GetJointPosition(BossPart::Head) + Vector3{ 0.0f, kSteamHeadOffset, 0.0f });
			}
			isExhaling_ = isExhaling;
		}
		else if (stage_ == Stage::LookUp || stage_ == Stage::Flag || stage_ == Stage::Cheer)
		{
			pose_ = LerpBossPose(from_, DefeatBossPoses::LookUp(), Smooth(timer_ / 0.4f));
		}
		else
		{
			//ほっぺに手を当てて真っ青になり、倒れるときは震えが止まって石みたいにピンとかたまる
			if (stage_ == Stage::Shock)
			{
				pose_ = LerpBossPose(from_, DefeatBossPoses::Shock(time_), Smooth(timer_ / kHandsTime));
			}
			else if (stage_ == Stage::Fall)
			{
				pose_ = LerpBossPose(from_, DefeatBossPoses::Stone(), std::min(timer_ / kStiffenTime, 1.0f));
			}
			else
			{
				pose_ = DefeatBossPoses::Stone();
			}
			pale_ = std::min(pale_ + deltaTime / kPaleTime, 1.0f);
		}
		if (stage_ == Stage::Fall)
		{
			//かたまってから、棒が倒れるようにだんだん速く後ろへ倒れる
			const float t = std::clamp((timer_ - kStiffenTime) / (kFallTime - kStiffenTime), 0.0f, 1.0f);
			tilt = kFallTilt * t * t * t;
		}
		if (stage_ == Stage::Rest)
		{
			//床に当たって少し跳ね返る
			const float bounce = std::clamp(timer_ / 0.4f, 0.0f, 1.0f);
			tilt = kFallTilt + kFallBounce * std::sin(bounce * std::numbers::pi_v<float>) * (1.0f - bounce);
			if (!isLanded_)
			{
				isLanded_ = true;
				direction.Shake(kFallShake);
				Floor& floor = floors.GetCurrent();
				const Vector3 head = feet_ - forward_ * (kBossHeadHeight * 0.6f);
				floor.Jiggle(floor.GetCellAt(head), kFallJiggle);
				effects_.Dust(head);
				effects_.Dust(feet_ - forward_ * (kBossHeadHeight * 0.3f));
			}
		}
		//倒れるほど体の厚みの半分だけ持ち上げて、背中が床にうまらないようにする
		rig_.SetTilt(tilt);
		rig_.SetShaderParam(1, pale_);
		const float lift = kFallLift * std::sin(std::abs(tilt) * (std::numbers::pi_v<float> / 180.0f));
		rig_.Apply(pose_, feet_ + Vector3{ 0.0f, lift, 0.0f }, yawDeg_, 0.0f);
		//立っている間は、足が床にうまったらその分だけ体ごと持ち上げる
		if (std::abs(tilt) < 1.0f)
		{
			const float sunk = feet_.y - rig_.GetLowestFootY();
			if (sunk > 0.0f)
			{
				rig_.Apply(pose_, feet_ + Vector3{ 0.0f, sunk, 0.0f }, yawDeg_, 0.0f);
			}
		}
	}

	//旗を見上げたら、ハートをたくさんはじけさせ、旗をくるっと回しながらプレイヤーの顔に変える
	void BossDefeatShow::UpdateFlag(LayerFloors& floors, GameDirection& direction)
	{
		using namespace BossDefeatConfig;
		FloorCastle* castle = floors.GetCurrentCastle();
		if (stage_ != Stage::Flag)
		{
			return;
		}
		const int32_t waves = std::clamp(static_cast<int32_t>((timer_ - kHeartStart) / kHeartInterval) + 1, 0, kHeartWaves);
		while (heartCount_ < waves)
		{
			++heartCount_;
			effects_.Hearts(flag_ - Vector3{ 0.0f, 1.0f, 0.0f });
			effects_.Sparkle(flag_);
		}
		if (castle == nullptr || timer_ < kSwapAt)
		{
			return;
		}
		//ボスの旗がくるくる回り始め、半分回ったところで白く光ってプレイヤーの旗に変わり、ぽんと大きくなって止まる
		const float spin = std::clamp((timer_ - kSwapAt) / kSpinTime, 0.0f, 1.0f);
		const float turn = 1.0f - (1.0f - spin) * (1.0f - spin);
		const bool isPlayerFlag = spin >= 0.5f;
		if (isPlayerFlag && !isSwapped_)
		{
			isSwapped_ = true;
			effects_.Flash(kSwapFlash);
			direction.Shake(kSwapShake);
			effects_.Sparkle(flag_);
		}
		float scale = 1.0f;
		if (isPlayerFlag)
		{
			scale = FlagScale((spin - 0.5f) * 2.0f);
		}
		castle->SetFlags(isPlayerFlag, 360.0f * static_cast<float>(kSpinTurns) * turn, scale);
	}

	//プレイヤーは両手を上にあげて、わーい、わーいと跳ねるたびにハートとキラキラを出す
	void BossDefeatShow::UpdatePlayer(Player& player)
	{
		using namespace BossDefeatConfig;
		if (stage_ != Stage::Cheer)
		{
			return;
		}
		player.SetPose(PlayerPose::Kind::Cheer);
		const float cycle = kCheerJumpTime + kCheerJumpGap;
		const int32_t index = static_cast<int32_t>(timer_ / cycle);
		const float local = timer_ - cycle * static_cast<float>(index);
		float height = 0.0f;
		if (index < kCheerJumps && local < kCheerJumpTime)
		{
			const float t = local / kCheerJumpTime;
			height = 4.0f * kCheerJumpHeight * t * (1.0f - t);
			if (index >= jumpCount_)
			{
				jumpCount_ = index + 1;
				effects_.Hearts(playerFeet_);
				effects_.Sparkle(playerFeet_ + Vector3{ 0.0f, 2.0f, 0.0f });
			}
		}
		player.SetPosition(playerFeet_ + Vector3{ 0.0f, height, 0.0f });
	}

	//旗を変えきって、プレイヤーを立たせ、画面とスキップの案内を消して、いつものカメラに戻す
	void BossDefeatShow::Finish(LayerFloors& floors, Player& player, StageCamera& camera)
	{
		FloorCastle* castle = floors.GetCurrentCastle();
		if (castle != nullptr)
		{
			castle->SetFlags(true, 0.0f, 1.0f);
			castle->SetFocus(false, feet_);
		}
		player.SetPose(PlayerPose::Kind::Normal);
		player.Land(playerFeet_);
		player.SetVisible(true);
		//飛ばしたときも、ほっぺに手を当てたまま真っ青で倒れた姿にして、場面が変わるまで見せる
		pose_ = DefeatBossPoses::Shock(0.0f);
		rig_.SetTilt(BossDefeatConfig::kFallTilt);
		rig_.SetShaderParam(1, 1.0f);
		rig_.Apply(pose_, feet_ + Vector3{ 0.0f, BossDefeatConfig::kFallLift, 0.0f }, yawDeg_, 0.0f);
		effects_.End();
		skipGuide_.Hide();
		CameraManager::SetActive(stageIndex_);
		camera.ResetShot();
		stage_ = Stage::None;
	}

	//やられが始まったらパーツのボスを描き、終わっても場面が変わるまで倒れた姿を見せる。ハートはやられの間だけ
	void BossDefeatShow::Draw()
	{
		if (!isStarted_)
		{
			return;
		}
		//わーいわーいはプレイヤーだけのカットなので、ボスがプレイヤーにかぶらないように描かない
		if (stage_ != Stage::Cheer)
		{
			rig_.Draw();
		}
		if (stage_ != Stage::None)
		{
			effects_.Draw();
		}
	}

	//スキップの案内を描く
	void BossDefeatShow::DrawScreen()
	{
		skipGuide_.Draw();
	}
}
