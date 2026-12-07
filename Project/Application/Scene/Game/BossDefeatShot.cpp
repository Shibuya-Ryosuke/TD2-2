#include "BossDefeatShow.h"
#include "../../Config/BossDefeatConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include "../../Stage/Floor/LayerFloors.h"
#include "../../Stage/Floor/FloorCastle.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

//ボスのやられ演出のカメラと、倒れる向きと、見上げる旗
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
	}

	//ボスが後ろへ倒れる向きを、柵までの長さが足りて、プレイヤーにかぶらない向きから選ぶ。正面はその反対
	Vector3 BossDefeatShow::ChooseForward(const Floor& floor) const
	{
		using namespace BossDefeatConfig;
		const Vector3 first = floor.GetCellCenter({ 0, 0 });
		const Vector3 last = floor.GetCellCenter({ floor.GetWidth() - 1, floor.GetDepth() - 1 });
		const float minX = first.x - floor.GetTileSizeX() * 0.5f;
		const float maxX = last.x + floor.GetTileSizeX() * 0.5f;
		const float minZ = first.z - floor.GetTileSizeZ() * 0.5f;
		const float maxZ = last.z + floor.GetTileSizeZ() * 0.5f;
		Vector3 best = Flat(playerFeet_ - feet_);
		float bestScore = -100000.0f;
		const float pi = std::numbers::pi_v<float>;
		for (int32_t i = 0; i < kFallDirections; ++i)
		{
			const float angle = static_cast<float>(i) / static_cast<float>(kFallDirections) * pi * 2.0f;
			const Vector3 fall = { std::sin(angle), 0.0f, std::cos(angle) };
			//倒れる向きの柵までの長さ
			float room = 100000.0f;
			if (fall.x > 0.001f)
			{
				room = std::min(room, (maxX - feet_.x) / fall.x);
			}
			if (fall.x < -0.001f)
			{
				room = std::min(room, (minX - feet_.x) / fall.x);
			}
			if (fall.z > 0.001f)
			{
				room = std::min(room, (maxZ - feet_.z) / fall.z);
			}
			if (fall.z < -0.001f)
			{
				room = std::min(room, (minZ - feet_.z) / fall.z);
			}
			//倒れた体の線からプレイヤーまでの近さ
			const Vector3 toPlayer = { playerFeet_.x - feet_.x, 0.0f, playerFeet_.z - feet_.z };
			const float along = std::clamp(Dot(toPlayer, fall), 0.0f, kFallLength);
			const float apart = Length(toPlayer - fall * along);
			float score = std::min(room - kFallLength, 0.0f) * 10.0f + std::min(apart - kFallPlayerGap, 0.0f) * 10.0f;
			//同じくらいなら、プレイヤーと反対へ倒れて、正面がプレイヤーを向く方
			score -= Dot(Flat(toPlayer), fall);
			if (score > bestScore)
			{
				bestScore = score;
				best = fall * -1.0f;
			}
		}
		return best;
	}

	//カメラから近い方の旗を見上げ、その旗の顔の面の向きを覚える
	void BossDefeatShow::ChooseFlag(LayerFloors& floors)
	{
		flag_ = feet_ + Vector3{ 0.0f, 12.0f, 0.0f };
		flagFace_ = forward_;
		FloorCastle* castle = floors.GetCurrentCastle();
		if (castle != nullptr)
		{
			const Vector3 eye = GetBossShotEye();
			const Vector3 first = castle->GetFlagPosition(0);
			const Vector3 second = castle->GetFlagPosition(1);
			size_t index = 0;
			flag_ = first;
			if (Length(second - eye) < Length(first - eye))
			{
				index = 1;
				flag_ = second;
			}
			//旗の顔の面を正面から見るので、もう1本の旗がうしろに重ならない。ボスのいる側の面を見る
			flagFace_ = castle->GetFlagFace(index);
			const Vector3 toBoss = { feet_.x - flag_.x, 0.0f, feet_.z - flag_.z };
			if (Dot(flagFace_, toBoss) < 0.0f)
			{
				flagFace_ = flagFace_ * -1.0f;
			}
		}
	}

	//ボスを正面から映すカメラの位置
	Vector3 BossDefeatShow::GetBossShotEye() const
	{
		using namespace BossDefeatConfig;
		return feet_ + forward_ * kBossShotDistance + Vector3{ 0.0f, kBossShotHeight, 0.0f };
	}

	//今の場面のカメラ。ボスは正面から、旗へは顔の面の正面へ振り上げ、プレイヤーとガーンと倒れるのは切り替える
	void BossDefeatShow::MakeShot(const Player& player, Vector3& eye, Vector3& target) const
	{
		using namespace BossDefeatConfig;
		const Vector3 up = { 0.0f, 1.0f, 0.0f };
		const Vector3 bossEye = GetBossShotEye();
		const Vector3 bossTarget = feet_ + up * kBossShotTarget;
		const Vector3 head = feet_ + up * kBossHeadHeight;
		//旗の顔の面の正面から、少し下から見上げる
		const Vector3 fromFlag = Normalize(flagFace_ - up * kFlagShotLow);
		if (stage_ == Stage::Zoom)
		{
			const float distance = kZoomStartDistance + (kBossShotDistance - kZoomStartDistance) * Smooth(timer_ / kZoomTime);
			eye = feet_ + forward_ * distance + up * kBossShotHeight;
			target = bossTarget;
			return;
		}
		if (stage_ == Stage::LookUp)
		{
			const float swing = Smooth(timer_ / kLookUpTime);
			eye = bossEye + (flag_ + fromFlag * kFlagShotDistance - bossEye) * swing;
			target = bossTarget + (flag_ - bossTarget) * swing;
			return;
		}
		if (stage_ == Stage::Flag)
		{
			eye = flag_ + fromFlag * (kFlagShotDistance - kFlagShotPush * Smooth(timer_ / kFlagTime));
			target = flag_;
			return;
		}
		if (stage_ == Stage::Cheer)
		{
			const Vector3 toBoss = Flat(feet_ - playerFeet_);
			eye = playerFeet_ + toBoss * kPlayerShotDistance + up * kPlayerShotHeight;
			target = player.GetPosition() + up * kPlayerShotTarget;
			return;
		}
		if (stage_ == Stage::Shock)
		{
			eye = feet_ + forward_ * (kShockShotDistance - kShockShotPush * Smooth(timer_ / kShockTime)) + up * (kBossHeadHeight - 0.3f);
			target = head - up * 0.3f;
			return;
		}
		if (stage_ == Stage::Fall || stage_ == Stage::Rest)
		{
			const Vector3 side = { forward_.z, 0.0f, -forward_.x };
			eye = feet_ + forward_ * kFallShotDistance + side * kFallShotSide + up * kFallShotHeight;
			target = feet_ - forward_ * 2.0f + up * 1.5f;
			return;
		}
		eye = bossEye;
		target = bossTarget;
	}

	//カメラを目当てへなめらかに寄せ、画面の揺れを足す
	void BossDefeatShow::ApplyCamera(float deltaTime, const Player& player, const GameDirection& direction)
	{
		Vector3 eye{};
		Vector3 target{};
		MakeShot(player, eye, target);
		eye = ClampEye(eye);
		if (stage_ == Stage::Zoom && timer_ <= deltaTime)
		{
			eye_ = eye;
			target_ = target;
		}
		const float rate = 1.0f - std::exp(-BossDefeatConfig::kShotSpeed * deltaTime);
		eye_ = eye_ + (eye - eye_) * rate;
		target_ = target_ + (target - target_) * rate;
		const Vector3 shaken = eye_ + direction.GetShakeOffset();
		const Vector3 to = target_ - shaken;
		const float flat = std::sqrt(to.x * to.x + to.z * to.z);
		perspective_->SetTranslate(shaken);
		perspective_->SetRotate({ std::atan2(-to.y, flat), std::atan2(to.x, to.z), 0.0f });
		perspective_->Update();
	}

	//カメラを寄せておく、床のふちより少し内側の範囲を決める
	void BossDefeatShow::SetCameraBounds(const Floor& floor)
	{
		const float inset = BossDefeatConfig::kCameraWallInset;
		const Vector3 first = floor.GetCellCenter({ 0, 0 });
		const Vector3 last = floor.GetCellCenter({ floor.GetWidth() - 1, floor.GetDepth() - 1 });
		eyeMin_ = { first.x - floor.GetTileSizeX() * 0.5f + inset, 0.0f, first.z - floor.GetTileSizeZ() * 0.5f + inset };
		eyeMax_ = { last.x + floor.GetTileSizeX() * 0.5f - inset, 0.0f, last.z + floor.GetTileSizeZ() * 0.5f - inset };
	}

	//旗を見上げる場面でなければ、柵がカメラと映す所の間に入らないように、カメラを床の内側へ寄せる
	Vector3 BossDefeatShow::ClampEye(const Vector3& eye) const
	{
		if (stage_ == Stage::LookUp || stage_ == Stage::Flag)
		{
			return eye;
		}
		Vector3 clamped = eye;
		clamped.x = std::clamp(eye.x, std::min(eyeMin_.x, eyeMax_.x), std::max(eyeMin_.x, eyeMax_.x));
		clamped.z = std::clamp(eye.z, std::min(eyeMin_.z, eyeMax_.z), std::max(eyeMin_.z, eyeMax_.z));
		return clamped;
	}

	//やられの間に使っている遠近法のカメラ
	const Camera* BossDefeatShow::GetPerspective() const
	{
		if (stage_ == Stage::None)
		{
			return nullptr;
		}
		return perspective_;
	}
}
