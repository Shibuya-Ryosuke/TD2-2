#include "ClearBoss.h"
#include "../../Config/ClearConfig.h"
#include "../../Object/ModelColor.h"
#include "../../Object/MeshWinding.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//6つのパーツを読みこんで、足元を親にして仰向けに寝かせる
	void ClearBoss::Initialize()
	{
		//正面が上を向くようにXで倒して、頭をプレイヤーと反対へ向ける
		const float scale = ClearConfig::kBossScale;
		rootRotate_ = { -90.0f, ClearConfig::kBossYaw, 0.0f };
		const float yawRad = ClearConfig::kBossYaw * std::numbers::pi_v<float> / 180.0f;
		const Vector3 headward = { -std::sin(yawRad), 0.0f, -std::cos(yawRad) };
		const Vector3 feet = ClearConfig::kBossCenter - headward * (ClearConfig::kBossLength * 0.5f * scale) + Vector3{ 0.0f, ClearConfig::kBossBackDepth * scale, 0.0f };
		root_.SetLocal({ { scale, scale, scale }, rootRotate_, feet });

		//パーツのモデルとまん中と仮の色
		struct PartSetup
		{
			const char* model;
			Vector3 center;
			Vector4 color;
		};
		const std::array<PartSetup, kPartCount> setups = { {
			{ ClearConfig::kBossBody, ClearConfig::kBodyCenter, ClearConfig::kBossBodyColor },
			{ ClearConfig::kBossHead, ClearConfig::kHeadCenter, ClearConfig::kBossHeadColor },
			{ ClearConfig::kBossLeftArm, ClearConfig::kLeftArmCenter, ClearConfig::kBossArmColor },
			{ ClearConfig::kBossRightArm, ClearConfig::kRightArmCenter, ClearConfig::kBossArmColor },
			{ ClearConfig::kBossLeftFeet, ClearConfig::kLeftFeetCenter, ClearConfig::kBossFeetColor },
			{ ClearConfig::kBossRightFeet, ClearConfig::kRightFeetCenter, ClearConfig::kBossFeetColor },
		} };
		for (size_t i = 0; i < kPartCount; ++i)
		{
			Part& part = parts_[i];
			part.center = setups[i].center;
			part.holder.SetParent(&root_);
			part.holder.SetLocal({ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, part.center });
			part.model = Model::Create(setups[i].model);
			//右腕のobjは手の面が内向きで透けて見えるので外向きに直す
			MeshWinding::Correct(*part.model);
			ModelColor::Apply(*part.model, setups[i].model);
			if (ClearConfig::kUseBossTint)
			{
				part.model->SetColor(setups[i].color);
			}
			part.model->SetParent(&part.holder);
			part.model->SetTranslate({ -part.center.x, -part.center.y, -part.center.z });
		}
		timer_ = 0.0f;
		isLaunched_ = false;
		isHidden_ = false;
		Update(0.0f, 0.0f);
	}

	//impactからtargetへパーツをバラバラにかっ飛ばす
	void ClearBoss::Launch(const Vector3& impact, const Vector3& target)
	{
		if (isLaunched_)
		{
			return;
		}
		isLaunched_ = true;
		launchPoint_ = impact;
		target_ = target;
		flightCenter_ = impact;
		std::uniform_real_distribution<float> unit(-1.0f, 1.0f);
		const float spin = ClearConfig::kFlightSpin;
		for (Part& part : parts_)
		{
			//今のワールドの位置から、親を外して自分で飛ぶ
			const Matrix4x4& world = part.holder.GetWorldMatrix();
			const Vector3 position = { world.m[3][0], world.m[3][1], world.m[3][2] };
			part.offset = position - impact;
			part.rotate = rootRotate_;
			part.holder.SetParent(nullptr);
			part.spread = Normalize(Vector3{ unit(random_), unit(random_) * 0.6f + 0.4f, unit(random_) * 0.3f });
			part.spin = { spin * unit(random_), spin * unit(random_), spin * unit(random_) };
		}
	}

	//倒れてふらふらか、お城へ飛んでいくのを1フレーム進める
	void ClearBoss::Update(float deltaTime, float progress)
	{
		timer_ += deltaTime;
		if (isLaunched_)
		{
			UpdateFlight(deltaTime, progress);
		}
		else
		{
			UpdateDizzy();
		}
		for (Part& part : parts_)
		{
			part.holder.UpdateMatrix();
			part.model->TransferMatrix();
		}
	}

	//目を回して頭がふらふら、体はすうすう
	void ClearBoss::UpdateDizzy()
	{
		Part& head = parts_[1];
		head.holder.SetLocal({ { 1.0f, 1.0f, 1.0f }, { 0.0f, 10.0f * std::sin(timer_ * 5.0f), 0.0f }, head.center });
		const float breath = 1.0f + 0.03f * std::sin(timer_ * 2.5f);
		Transform root = root_.GetLocal();
		root.scale = { ClearConfig::kBossScale, ClearConfig::kBossScale, ClearConfig::kBossScale * breath };
		root_.SetLocal(root);
		root_.UpdateMatrix();
	}

	//飛び出しは速くお城の前でゆっくりの山なりで、パーツは離れながらくるくる回る
	void ClearBoss::UpdateFlight(float deltaTime, float progress)
	{
		const float p = std::clamp(progress, 0.0f, 1.0f);
		const float along = 1.0f - std::pow(1.0f - p, ClearConfig::kFlightEase);
		const float arc = ClearConfig::kFlightArc * 4.0f * p * (1.0f - p);
		flightCenter_ = launchPoint_ + (target_ - launchPoint_) * along + Vector3{ 0.0f, arc, 0.0f };
		const float scale = ClearConfig::kBossScale * (1.0f + (ClearConfig::kFlightScale - 1.0f) * std::min(p * 4.0f, 1.0f));
		const float spread = ClearConfig::kFlightSpread * std::sqrt(p);
		for (Part& part : parts_)
		{
			part.rotate = part.rotate + part.spin * deltaTime;
			const Vector3 position = flightCenter_ + part.offset * (1.0f - p) + part.spread * spread;
			part.holder.SetLocal({ { scale, scale, scale }, part.rotate, position });
		}
	}

	//消すまで6つのパーツを描く
	void ClearBoss::Draw()
	{
		if (isHidden_)
		{
			return;
		}
		for (Part& part : parts_)
		{
			part.model->Draw();
		}
	}
}
