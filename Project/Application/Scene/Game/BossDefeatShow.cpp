#include "BossDefeatShow.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossDefeatConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../Direction/BossDefeat/DefeatBossPoses.h"
#include "../../Direction/BossFall/BossFallPoses.h"
#include "../../Direction/GameDirection.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include "../../Stage/Floor/FloorCastle.h"
#include "../../Stage/Floor/LayerFloors.h"
#include "../../../Engine/Audio/Audio.h"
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

		//fromからtoへ近い回り方でtだけ回した度数
		float LerpAngle(float from, float to, float t)
		{
			float delta = std::fmod(to - from + 540.0f, 360.0f) - 180.0f;
			if (delta < -180.0f)
			{
				delta += 360.0f;
			}
			return from + delta * t;
		}
	}

	//パーツのボスと遠近法のカメラと演出を用意する
	void BossDefeatShow::Initialize()
	{
		rig_.Initialize();
		rig_.SetShader(BossDefeatConfig::kBossShader);
		effects_.Initialize();
		stars_.Initialize();
		skipGuide_.Initialize();
		bossTalk_.Initialize(TalkConfig::kBossDefeatStyle);
		perspectiveIndex_ = CameraManager::CreateCamera<TransitionCamera>("BossDefeat");
		perspective_ = CameraManager::GetCamera<TransitionCamera>(perspectiveIndex_);
		perspective_->SetFovY(BossDefeatConfig::kFovY);
		stage_ = Stage::None;
		isStarted_ = false;
	}

	//座りこんだ向きのままのボスで始め、ずっとその向きのまま見上げて後ろへ倒れる。プレイヤーは正面のマスへ置き直し、見上げる旗を決めて、正面の遠近法のカメラに切り替える
	void BossDefeatShow::Start(const Vector3& feet, float yawDeg, Player& player, LayerFloors& floors)
	{
		const Floor& floor = floors.GetCurrent();
		feet_ = { feet.x, floor.GetHeight(), feet.z };
		yawDeg_ = yawDeg;
		faceYawDeg_ = yawDeg;
		const float yawRad = yawDeg * (std::numbers::pi_v<float> / 180.0f);
		forward_ = { std::sin(yawRad), 0.0f, std::cos(yawRad) };
		//倒れた体とかぶらないように、プレイヤーはボスの正面のマスに立たせる。正面が穴なら今の所のまま
		playerFeet_ = player.GetPosition();
		const Cell front = floor.GetCellAt(feet_ + forward_ * floor.GetTileSizeX());
		if (floor.IsSolid(front) && front != floor.GetCellAt(feet_))
		{
			playerFeet_ = floor.GetCellCenter(front);
		}
		playerFeet_.y = floor.GetHeight();
		player.Land(playerFeet_);
		SetCameraBounds(floor);
		player.SetPose(PlayerPose::Kind::Normal);
		player.SetFacingDirection(feet_ - playerFeet_);
		isStarted_ = true;
		time_ = 0.0f;
		pale_ = 0.0f;
		heartCount_ = 0;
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
		flagYawDeg_ = std::atan2(flag_.x - feet_.x, flag_.z - feet_.z) * (180.0f / std::numbers::pi_v<float>);
		stageIndex_ = CameraManager::GetActiveIndex();
		CameraManager::SetActive(perspectiveIndex_);
		skipGuide_.Show();
		stars_.Reset();
		SetStage(Stage::Dizzy);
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
		const float beforeTimer = timer_;
		timer_ += deltaTime;
		time_ += deltaTime;
		skipGuide_.Update(deltaTime);
		effects_.Update(deltaTime);
		if (stage_ != Stage::Shock && GameInput::IsEnterTriggered())
		{
			Finish(floors, player, camera);
			return true;
		}
		//倒れた音が終わる頃に、追いかけてチーンを鳴らす。音量を変えられるように、くり返さないBGMとして鳴らす
		if (stage_ == Stage::Rest && beforeTimer < kChimeDelay && timer_ >= kChimeDelay)
		{
			Audio::PlayBGM(SoundConfig::kBossDefeatChime, SoundConfig::kSeVolume, false);
			isChimePlaying_ = true;
			//チーンが鳴ったら、ゲームのBGMはここで止める
			Audio::StopBGM(SoundConfig::kGameScene);
		}
		//場面の切り替えが始まる前に聞こえなくなるように、倒れたままの終わりへ向けてまっすぐ小さくする
		if (stage_ == Stage::Rest && isChimePlaying_ && timer_ >= kChimeFadeStart)
		{
			const float fade = std::clamp((timer_ - kChimeFadeStart) / (kRestTime - kChimeFadeStart), 0.0f, 1.0f);
			Audio::SetBGMVolume(SoundConfig::kBossDefeatChime, SoundConfig::kSeVolume * (1.0f - fade));
		}

		//場面の秒数が過ぎたら次へ。プレイヤーとボスを映す所はパッと切り替える
		const Stage before = stage_;
		if (stage_ == Stage::Dizzy && timer_ >= kDizzyTime)
		{
			SetStage(Stage::GetUp);
		}
		else if (stage_ == Stage::GetUp && timer_ >= kGetUpTime)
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
			skipGuide_.Hide();
			direction.Shake(kShockShake);
		}
		else if (stage_ == Stage::Shock && bossTalk_.IsActive() && bossTalk_.Update(deltaTime))
		{
			SetStage(Stage::Fall);
			skipGuide_.Show();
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
		const bool isCut = stage_ != before && (stage_ == Stage::Flag || stage_ == Stage::Cheer || stage_ == Stage::Shock || stage_ == Stage::Fall);

		effects_.SetPink(stage_ == Stage::Cheer);
		//プレイヤーはわーいの間だけ映し、ほかはボスと旗だけにする
		player.SetVisible(stage_ == Stage::Cheer);
		UpdateBoss(deltaTime, floors, direction);
		//くらくらとふらふらの間だけ、頭の上で星を回す
		stars_.Update(deltaTime, rig_.GetJointPosition(BossPart::Head), stage_ == Stage::Dizzy || stage_ == Stage::GetUp);
		UpdateFlag(floors, direction);
		UpdatePlayer(player);
		if (isCut)
		{
			MakeShot(player, eye_, target_);
			eye_ = ClampEye(eye_);
			if (stage_ == Stage::Cheer)
			{
				//柵を避けて決めたカメラの方を、喜ぶプレイヤーの正面にする
				const Vector3 toCamera = eye_ - playerFeet_;
				const float yawDeg = std::atan2(toCamera.x, toCamera.z) * (180.0f / std::numbers::pi_v<float>);
				player.SnapPoseYaw(yawDeg);
			}
		}
		//柵は透かさずに、カメラを柵の内側に寄せてボスを映す
		ApplyCamera(deltaTime, player, direction);
		if (stage_ == Stage::Shock && pale_ >= 1.0f)
		{
			if (!bossTalk_.IsActive())
			{
				bossTalk_.Begin(0, TalkConfig::kBossDefeatLines.size());
			}
			const TalkTarget bossTarget = { feet_, TalkConfig::kBossTalkBody };
			bossTalk_.Follow(*perspective_, bossTarget, nullptr, false, deltaTime);
		}
		return false;
	}

	//場面ごとのボスの姿勢と、真っ青のシェーダーと、体ごと倒れるのを決める
	void BossDefeatShow::UpdateBoss(float deltaTime, LayerFloors& floors, GameDirection& direction)
	{
		using namespace BossDefeatConfig;
		float tilt = 0.0f;
		if (stage_ == Stage::Dizzy)
		{
			//叩かれた座りこみのまま、頭と体がぐるぐる回ってくらくら
			pose_ = LerpBossPose(from_, DefeatBossPoses::Dizzy(time_), Smooth(timer_ / kDizzyBlendTime));
		}
		else if (stage_ == Stage::GetUp)
		{
			//くらくらしたまま、向きは変えずにふらふら立ち上がる
			const float rise = Smooth(timer_ / kGetUpTime);
			pose_ = LerpBossPose(DefeatBossPoses::Dizzy(time_), DefeatBossPoses::Wobble(time_), rise);
		}
		else if (stage_ == Stage::LookUp || stage_ == Stage::Flag || stage_ == Stage::Cheer)
		{
			//体ごと旗の方へくるっと向いて見上げる
			yawDeg_ = LerpAngle(faceYawDeg_, flagYawDeg_, Smooth(timer_ / kLookTurnTime));
			if (stage_ != Stage::LookUp)
			{
				yawDeg_ = flagYawDeg_;
			}
			pose_ = LerpBossPose(from_, DefeatBossPoses::LookUp(), Smooth(timer_ / 0.4f));
		}
		else
		{
			//わーいの間はボスを描かないので、ガーンからは見えないうちに座りこんでいた向きへ戻しておく
			yawDeg_ = faceYawDeg_;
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
				Audio::PlaySE(SoundConfig::kBossDefeatFall, SoundConfig::kSeVolume);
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
		//鳴っているチーンは、ここで止めて次の場面へ持ちこまない
		if (isChimePlaying_)
		{
			Audio::StopBGM(SoundConfig::kBossDefeatChime);
			isChimePlaying_ = false;
		}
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
		stars_.Reset();
		yawDeg_ = faceYawDeg_;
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
			stars_.Draw();
			effects_.Draw();
		}
	}

	//セリフを待つ場面ではふきだしを、ほかの場面ではスキップの案内を描く
	void BossDefeatShow::DrawScreen()
	{
		if (stage_ == Stage::Shock)
		{
			bossTalk_.Draw();
			return;
		}
		skipGuide_.Draw();
	}
}
