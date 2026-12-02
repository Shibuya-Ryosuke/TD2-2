#include "PauseIcon.h"
#include "../../Config/PauseIconConfig.h"
#include <cmath>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kDegToRad = std::numbers::pi_v<float> / 180.0f; //度からラジアンへ
		constexpr float kTwoPi = std::numbers::pi_v<float> * 2.0f; //1回りのラジアン

		//画面の向きで右回りにdegreeだけ回す
		Vector2 Turn(const Vector2& v, float degree)
		{
			const float c = std::cos(degree * kDegToRad);
			const float s = std::sin(degree * kDegToRad);
			return { v.x * c - v.y * s, v.x * s + v.y * c };
		}

		//画像を読み込んで、重ねた絵の中での置き方を持たせる
		void Load(RyoEngine::Sprite& sprite, const char* file)
		{
			sprite.Initialize(std::string(PauseIconConfig::kFolder) + file, PauseIconConfig::kScreenCenter, Anchor::Center);
		}
	}

	//3枚の画像を読み込む
	void PauseIcon::Initialize()
	{
		using namespace PauseIconConfig;
		Load(face_.sprite, kFaceTexture);
		face_.corner = kFaceCorner;
		face_.pivot = kFacePivot;
		Load(leftTwin_.sprite, kLeftTwinTexture);
		leftTwin_.corner = kLeftTwinCorner;
		leftTwin_.pivot = kLeftTwinPivot;
		Load(rightTwin_.sprite, kRightTwinTexture);
		rightTwin_.corner = kRightTwinCorner;
		rightTwin_.pivot = kRightTwinPivot;
		timer_ = 0.0f;
	}

	//ゆらゆらに、ときどきのぴょこっとを足す
	PauseIcon::Motion PauseIcon::MakeMotion() const
	{
		using namespace PauseIconConfig;
		Motion motion;

		//ツインテールを少しずらして振り子みたいに揺らし、首をゆっくりかしげる
		const float sway = timer_ * kSwaySpeed * kTwoPi;
		motion.leftTwin = kSwayAngle * std::sin(sway);
		motion.rightTwin = kSwayAngle * std::sin(sway + kSwayLag);
		motion.head = kHeadAngle * std::sin(timer_ * kHeadSpeed * kTwoPi);

		//間の秒数ごとに1回跳ねて、着地でつぶれ、ツインテールが遅れてはねる
		const float hopTime = std::fmod(timer_, kHopInterval);
		if (timer_ >= kHopInterval && hopTime < kHopTime + kHopTime)
		{
			const float t = hopTime / kHopTime;
			if (t < 1.0f)
			{
				const float height = std::sin(t * std::numbers::pi_v<float>);
				motion.lift += kHopHeight * height;
				motion.leftTwin -= kHopTwinAir * height;
				motion.rightTwin += kHopTwinAir * height;
			}
			else
			{
				const float after = (t - 1.0f) * kHopTime;
				motion.squash += kHopSquash * std::exp(-after * kHopSquashFade);
				const float kick = kHopTwinKick * std::exp(-after * kHopTwinFade) * std::sin(after * kHopTwinWave);
				motion.leftTwin += kick;
				motion.rightTwin -= kick;
			}
		}

		return motion;
	}

	//partを頭の軸のまわりにかしげてから自分の軸で回し、つぶれと高さを足して、絵ごと傾けて画面に置く
	void PauseIcon::Place(Part& part, float turn, const Motion& motion, const Vector2& headPivot)
	{
		using namespace PauseIconConfig;
		const Vector2 imageSize = part.sprite.GetTexSize();
		const Vector2 pivot = part.corner + part.pivot;
		const Vector2 toCenter = imageSize * 0.5f - part.pivot;

		//頭の軸のまわりに軸を回し、そこから自分の向きで画像の真ん中を置く
		const Vector2 movedPivot = headPivot + Turn(pivot - headPivot, motion.head);
		const float angle = motion.head + turn;
		Vector2 local = movedPivot + Turn(toCenter, angle) - kBodyPivot;

		//足もとを軸に縦へつぶして横に広げ、上へ浮かせる
		const Vector2 squash = { 1.0f + motion.squash, 1.0f - motion.squash };
		local = { local.x * squash.x, local.y * squash.y - motion.lift };

		//重ねた絵ごと大きさを合わせて傾け、前の画像のアイコンと同じ所に置く
		const Vector2 bodyScreen = kScreenCenter + Turn((kBodyPivot - kIconCenter) * kScale, kTilt);
		Transform2D transform;
		transform.scale = { kScale * squash.x, kScale * squash.y };
		transform.rotate = (kTilt + angle) * kDegToRad;
		transform.translate = bodyScreen + Turn(local * kScale, kTilt);
		part.sprite.SetTransform2D(transform);
		part.sprite.TransferMatrix();
	}

	//動きを進めて3枚の位置と回転を決める
	void PauseIcon::Update(float deltaTime)
	{
		timer_ += deltaTime;
		const Motion motion = MakeMotion();
		const Vector2 headPivot = face_.corner + face_.pivot;
		Place(leftTwin_, motion.leftTwin, motion, headPivot);
		Place(rightTwin_, motion.rightTwin, motion, headPivot);
		Place(face_, 0.0f, motion, headPivot);
	}

	//ツインテールを顔の後ろに描く
	void PauseIcon::Draw()
	{
		leftTwin_.sprite.Draw();
		rightTwin_.sprite.Draw();
		face_.sprite.Draw();
	}
}
