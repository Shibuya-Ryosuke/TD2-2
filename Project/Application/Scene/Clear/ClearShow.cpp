#include "ClearShow.h"
#include "ClearPoses.h"
#include "../Showcase/ShowcasePoses.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/ShowcaseConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../Object/ModelColor.h"
#include "../../Stage/Sky/FloatingCastle.h"
#include "../../../Engine/Audio/Audio.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kRadToDeg = 180.0f / std::numbers::pi_v<float>; //ラジアンから度へ

		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float c = std::clamp(t, 0.0f, 1.0f);
			return c * c * (3.0f - 2.0f * c);
		}

		//aからbへ近いほうに回る度
		float TurnBetween(float a, float b, float t)
		{
			const float delta = std::fmod(b - a + 540.0f, 360.0f) - 180.0f;
			return a + delta * t;
		}
	}

	//パーツとglbのプレイヤーとハンマーとボスと爆発を作って、ボスを飛ばす先のお城をつなぐ
	void ClearShow::Initialize(FloatingCastle& castle)
	{
		castle_ = &castle;
		rig_.Initialize();
		hammer_ = Model::Create(DirectionConfig::kHammerModel);
		ModelColor::Apply(*hammer_, DirectionConfig::kHammerModel);
		hammer_->SetParent(rig_.GetRightHand());
		player_.Initialize();
		player_.Place(ClearConfig::kPlayerAddress);
		//プレイヤーは顔や服に自分の影を落とさず、足元にだけ体の形の影を落とす
		flatShadow_.Initialize();
		flatShadow_.SetFloor(ClearConfig::kPlayerAddress.y);
		boss_.Initialize();
		blast_.Initialize();
		rings_.Initialize();
		flash_.Initialize();
		debris_.Initialize();
		timer_ = 0.0f;
		hitStop_ = 0.0f;
		shake_ = 0.0f;
		blastTime_ = -1.0f;
		isSwapped_ = false;
		isPosing_ = false;
		Update(0.0f);
	}

	//スキップで来るときに向く度
	float ClearShow::GetWalkYaw() const
	{
		const Vector3 to = ClearConfig::kPlayerAddress - ClearConfig::kPlayerStart;
		return std::atan2(to.x, to.z) * kRadToDeg;
	}

	//ギャルピースでカメラの方を向く度で、ボスの方から左回りに回った先になるように1周ぶん引く
	float ClearShow::GetGalYaw() const
	{
		const Vector3 to = ClearConfig::kGalEye - ClearConfig::kPlayerAddress;
		return std::atan2(to.x, to.z) * kRadToDeg - 360.0f;
	}

	//ボスの方を向いた水平な向き
	Vector3 ClearShow::GetAddressForward() const
	{
		const float yaw = ClearConfig::kAddressYaw / kRadToDeg;
		return { std::sin(yaw), 0.0f, std::cos(yaw) };
	}

	//くるっと回る向きの進み具合
	float ClearShow::GetSpinRatio() const
	{
		return Smooth((timer_ - kSpinStart) / ClearConfig::kSpinTime);
	}

	//カメラに背中を向けた向きの進み具合
	float ClearShow::GetSwapRatio() const
	{
		const float backYaw = GetGalYaw() + 180.0f;
		return (backYaw - ClearConfig::kAddressYaw) / (GetGalYaw() - ClearConfig::kAddressYaw);
	}

	//今の流れのパーツの姿勢で、スキップ、構え、テイクバック、振り抜き、見送り、くるっと回る
	RigPose ClearShow::MakePose(float& yaw, Vector3& feet) const
	{
		using namespace ClearConfig;
		yaw = kAddressYaw;
		feet = kPlayerAddress;
		const float t = timer_;

		//ボスの横へスキップで来て、最後は呼吸に落ち着く
		if (t < kAddressStart)
		{
			const float walk = t / kWalkTime;
			feet = kPlayerStart + (kPlayerAddress - kPlayerStart) * walk;
			yaw = GetWalkYaw();
			return LerpPose(ShowcasePoses::SkipPose(t, true), ShowcasePoses::BreathePose(t, true), Smooth((walk - 0.8f) / 0.2f));
		}

		//ボスの方を向いて構え、右へひねって振り上げ、一気に振り下ろす
		if (t < kBackswingStart)
		{
			const float address = Smooth((t - kAddressStart) / kAddressTime);
			yaw = TurnBetween(GetWalkYaw(), kAddressYaw, address);
			return LerpPose(ShowcasePoses::BreathePose(t, true), ClearPoses::AddressPose(t), address);
		}
		if (t < kDownswingStart)
		{
			return LerpPose(ClearPoses::AddressPose(kBackswingStart), ClearPoses::BackswingPose(), Smooth((t - kBackswingStart) / kBackswingTime));
		}

		//振り下ろしながらボスの方へ一歩ふみこみ、ハンマーの頭がボスの足の裏にぴったり当たるようにして、そのあとも戻らない
		const float step = Smooth((t - kDownswingStart) / kDownswingTime);
		feet = kPlayerAddress + GetAddressForward() * (kSwingStep * step);
		if (t < kImpact)
		{
			const float down = (t - kDownswingStart) / kDownswingTime;
			//最後に一気に加速して、ボスの足の裏の手前で頭が下りてきて食いこまないようにする
			return LerpPose(ClearPoses::BackswingPose(), ClearPoses::ImpactPose(), down * down * down);
		}

		//振り抜いたまま飛んでいくボスを見送る
		if (t < kSpinStart)
		{
			return LerpPose(ClearPoses::ImpactPose(), ClearPoses::FollowPose(), Smooth((t - kImpact) / 0.12f));
		}

		//背中を見せながら左回りにくるっと回って、ぴょんと跳ねる
		const float spin = GetSpinRatio();
		yaw = kAddressYaw + (GetGalYaw() - kAddressYaw) * spin;
		RigPose pose = LerpPose(ClearPoses::FollowPose(), ShowcasePoses::BreathePose(0.0f, true), spin);
		pose.bob += 0.3f * std::sin(spin * std::numbers::pi_v<float>);
		return pose;
	}

	//流れを1フレーム進める
	void ClearShow::Update(float deltaTime)
	{
		shake_ = std::max(shake_ - deltaTime, 0.0f);
		rings_.Update(deltaTime);
		flash_.Update(deltaTime);

		//当たった瞬間は金の輪だけ広げて止めて見せる
		if (hitStop_ > 0.0f)
		{
			hitStop_ -= deltaTime;
			return;
		}

		//当たったあと少しの間はゆっくり進める
		float speed = 1.0f;
		if (timer_ >= kImpact && timer_ < kImpact + ClearConfig::kSlowTime)
		{
			speed = ClearConfig::kSlowScale;
		}
		const float showDelta = deltaTime * speed;
		const float before = timer_;
		timer_ += showDelta;
		UpdateEvents(before);

		//入れかえるまではパーツ、入れかえたらglbのプレイヤーを動かす
		float yaw = 0.0f;
		Vector3 feet{};
		const RigPose pose = MakePose(yaw, feet);
		rig_.Apply(pose, feet, yaw, ShowcaseConfig::kPlayerScale);
		UpdateHammer();
		if (isSwapped_ && !isPosing_)
		{
			player_.SnapPoseYaw(yaw);
		}
		player_.UpdateVisuals();

		const float flight = (timer_ - kImpact) / (kArrive - kImpact);
		boss_.Update(showDelta, flight);
		blast_.Update(deltaTime);
		debris_.Update(deltaTime);
	}

	//当たる、入れかえる、ポーズ、爆発、お城が消えるを起こす
	void ClearShow::UpdateEvents(float before)
	{
		if (before <= 0.0f && timer_ > 0.0f)
		{
			Audio::PlaySE(SoundConfig::kClearWalk, SoundConfig::kSeVolume);
		}
		if (before < kDownswingStart && timer_ >= kDownswingStart)
		{
			Audio::PlaySE(SoundConfig::kClearSwing, SoundConfig::kSeVolume);
		}
		if (before < kImpact && timer_ >= kImpact)
		{
			timer_ = kImpact;
			Hit();
		}

		//カメラに背中を向けた瞬間にglbのプレイヤーへ入れかえる
		if (!isSwapped_ && timer_ >= kSpinStart && GetSpinRatio() >= GetSwapRatio())
		{
			isSwapped_ = true;
		}

		//カメラの方を向いたらギャルピースを1回する
		if (!isPosing_ && timer_ >= kPoseStart)
		{
			isSwapped_ = true;
			isPosing_ = true;
			player_.SnapPoseYaw(GetGalYaw());
			player_.StartPose();
		}

		//ポーズが決まった瞬間にお城でハートの大爆発
		if (isPosing_ && blastTime_ < 0.0f && player_.IsPoseFinished())
		{
			Blast();
		}

		//爆発のまっ白な光の中でお城を消す
		if (blastTime_ >= 0.0f && !castle_->IsVanished() && timer_ >= blastTime_ + ClearConfig::kCastleVanishDelay)
		{
			castle_->Vanish();
		}
	}

	//カキーンで止めて揺らし、ボスをお城のまん中へかっ飛ばす
	void ClearShow::Hit()
	{
		boss_.Launch(ClearConfig::kImpactPoint, castle_->GetCenter());
		rings_.SpawnGold(ClearConfig::kImpactPoint, ClearConfig::kGoldRingSize);
		hitStop_ = ClearConfig::kHitStopTime;
		StartShake(ClearConfig::kImpactShake, ClearConfig::kImpactShakeTime);
	}

	//ポーズが決まった瞬間にボスがお城に当たって、お城の手前に炎のハートの大爆発と虹の輪と白いフラッシュ、積み木が飛び散り、プレイヤーのまわりにハートと星
	void ClearShow::Blast()
	{
		blastTime_ = timer_;
		Vector3 eye{};
		Vector3 target{};
		GetShot(eye, target);
		const Vector3 center = castle_->GetCenter();
		const Vector3 front = center + Normalize(eye - center) * ClearConfig::kBlastForward;
		blast_.Start(front, ClearConfig::kBlastSize);
		rings_.SpawnRainbow(front, ClearConfig::kRainbowRingSize);
		debris_.Burst(center, castle_->GetHeight());
		flash_.Play();
		StartShake(ClearConfig::kBlastShake, ClearConfig::kBlastShakeTime);
		boss_.Hide();

		//カメラの向きでプレイヤーの肩の外にハートと星を出す
		const Vector3 forward = Normalize(target - eye);
		const Vector3 right = Normalize(Cross({ 0.0f, 1.0f, 0.0f }, forward));
		const Vector3 up = Cross(forward, right);
		const Vector3 chest = ClearConfig::kPlayerAddress + Vector3{ 0.0f, DirectionConfig::kClearFocusHeight, 0.0f };
		player_.PlayVictoryParticles(chest, right, up, forward);
	}

	//カメラを揺らし始める
	void ClearShow::StartShake(float power, float time)
	{
		shake_ = time;
		shakeTime_ = time;
		shakePower_ = power;
	}

	//右手のハンマーを腕の先にのばした向きで持たせる
	void ClearShow::UpdateHammer()
	{
		const float scale = ClearConfig::kHammerScale;
		hammer_->SetScale({ scale, scale, scale });
		hammer_->SetRotate({ ClearConfig::kHammerAlongArm, 0.0f, 0.0f });
		hammer_->SetTranslate({ 0.0f, 0.0f, 0.0f });
		hammer_->TransferMatrix();
	}

	//爆発が落ち着いてタイトルへ戻るメニューを出せるか
	bool ClearShow::IsFinished() const
	{
		return blastTime_ >= 0.0f && timer_ >= blastTime_ + ClearConfig::kMenuDelay;
	}

	//入れかえる前はパーツのプレイヤーとハンマー、入れかえたらglbのプレイヤー、それとボスと爆発
	void ClearShow::Draw()
	{
		boss_.Draw();
		debris_.Draw();
		if (isSwapped_)
		{
			player_.Draw();
			player_.CastFlatShadow(flatShadow_);
		}
		else
		{
			rig_.Draw();
			hammer_->Draw();
			rig_.CastFlatShadow(flatShadow_);
			flatShadow_.Cast(*hammer_);
		}
		blast_.Draw();
		rings_.Draw();
	}
}
