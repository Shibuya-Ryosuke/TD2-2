#include "BossRig.h"
#include "../../Config/AngerConfig.h"
#include "../../Config/BossRigConfig.h"
#include "../../Object/ModelColor.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//関節をparentの子にして、parentから見た関節の位置に置く
		void AttachJoint(WorldTransform& joint, WorldTransform& parent, const Vector3& offset)
		{
			joint.SetParent(&parent);
			joint.SetLocal({ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, offset });
		}

		//fromからtoへtの割合だけ近づけた値
		float LerpValue(float from, float to, float t)
		{
			return from + (to - from) * t;
		}
	}

	//aからbへtの割合だけ近づけた姿勢
	BossPose LerpBossPose(const BossPose& a, const BossPose& b, float t)
	{
		BossPose pose;
		pose.sink = LerpValue(a.sink, b.sink, t);
		pose.bodyLean = LerpValue(a.bodyLean, b.bodyLean, t);
		pose.bodyRoll = LerpValue(a.bodyRoll, b.bodyRoll, t);
		pose.bodyTwist = LerpValue(a.bodyTwist, b.bodyTwist, t);
		pose.headNod = LerpValue(a.headNod, b.headNod, t);
		pose.headRoll = LerpValue(a.headRoll, b.headRoll, t);
		pose.armForwardL = LerpValue(a.armForwardL, b.armForwardL, t);
		pose.armForwardR = LerpValue(a.armForwardR, b.armForwardR, t);
		pose.armOutL = LerpValue(a.armOutL, b.armOutL, t);
		pose.armOutR = LerpValue(a.armOutR, b.armOutR, t);
		pose.legForwardL = LerpValue(a.legForwardL, b.legForwardL, t);
		pose.legForwardR = LerpValue(a.legForwardR, b.legForwardR, t);
		pose.legOutL = LerpValue(a.legOutL, b.legOutL, t);
		pose.legOutR = LerpValue(a.legOutR, b.legOutR, t);
		return pose;
	}

	//6つのパーツを読みこんで、関節の位置を原点にずらして関節につなぐ
	void BossRig::Initialize()
	{
		using namespace BossRigConfig;
		AttachJoint(joints_[kPelvis], root_, kPelvisPivot);
		AttachJoint(joints_[kNeck], joints_[kPelvis], kNeckPivot - kPelvisPivot);
		AttachJoint(joints_[kShoulderL], joints_[kPelvis], kLeftShoulderPivot - kPelvisPivot);
		AttachJoint(joints_[kShoulderR], joints_[kPelvis], kRightShoulderPivot - kPelvisPivot);
		AttachJoint(joints_[kHipL], root_, kLeftHipPivot);
		AttachJoint(joints_[kHipR], root_, kRightHipPivot);

		//パーツと親の関節と、関節の位置で、BossPartと同じ順
		struct PartSetup
		{
			const char* model;
			Joint joint;
			Vector3 pivot;
		};
		const std::array<PartSetup, kPartCount> setups = { {
			{ kBody, kPelvis, kPelvisPivot },
			{ kHead, kNeck, kNeckPivot },
			{ kLeftArm, kShoulderL, kLeftShoulderPivot },
			{ kRightArm, kShoulderR, kRightShoulderPivot },
			{ kLeftFeet, kHipL, kLeftHipPivot },
			{ kRightFeet, kHipR, kRightHipPivot },
		} };
		const uint32_t shader = ShaderManager::Load(AngerConfig::kBossShader);
		for (size_t i = 0; i < setups.size(); ++i)
		{
			std::unique_ptr<Model> part = Model::Create(setups[i].model);
			ModelColor::Apply(*part, setups[i].model);
			part->SetParent(&joints_[static_cast<size_t>(setups[i].joint)]);
			part->SetTranslate({ -setups[i].pivot.x, -setups[i].pivot.y, -setups[i].pivot.z });
			part->SetShader(shader);
			colors_[i].clear();
			blends_[i].clear();
			for (size_t mesh = 0; mesh < part->GetMeshCount(); ++mesh)
			{
				colors_[i].push_back(part->GetColor(mesh));
				blends_[i].push_back(part->GetBlendMode(mesh));
			}
			parts_[i] = std::move(part);
			isFree_[i] = false;
			isVisible_[i] = true;
		}

		//一度も行列を確定していないモデルは原点に元の大きさで出てしまうので、最初から確定しておく
		Apply(BossPose{}, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f);
		SetFlash(0.0f);
	}

	//関節の回転を変える
	void BossRig::SetJointRotate(Joint joint, const Vector3& rotate)
	{
		Transform local = joints_[static_cast<size_t>(joint)].GetLocal();
		local.rotate = rotate;
		joints_[static_cast<size_t>(joint)].SetLocal(local);
	}

	//足元の位置と向きの度数と姿勢と、縦につぶす量から全部のパーツの行列を確定する
	void BossRig::Apply(const BossPose& pose, const Vector3& feet, float yawDeg, float squash)
	{
		//縦につぶした分だけ横にふくらませ、マイナスなら縦にのびて細くなる
		const float scale = BossRigConfig::kScale;
		const float height = std::max(1.0f - squash, 0.2f);
		const float widen = 1.0f / std::sqrt(height);
		root_.SetLocal({
			{ scale * widen, scale * height, scale * widen },
			{ 0.0f, yawDeg, 0.0f },
			{ feet.x, feet.y - pose.sink * scale * height, feet.z } });

		//前へはXのマイナス、外へは左がZのマイナスで右がZのプラス、上半身を前へ倒すのはXのプラス
		SetJointRotate(kPelvis, { pose.bodyLean, pose.bodyTwist, -pose.bodyRoll });
		SetJointRotate(kNeck, { pose.headNod, 0.0f, -pose.headRoll });
		SetJointRotate(kShoulderL, { -pose.armForwardL, 0.0f, -pose.armOutL });
		SetJointRotate(kShoulderR, { -pose.armForwardR, 0.0f, pose.armOutR });
		SetJointRotate(kHipL, { -pose.legForwardL, 0.0f, -pose.legOutL });
		SetJointRotate(kHipR, { -pose.legForwardR, 0.0f, pose.legOutR });

		//親から順に行列を確定する
		root_.UpdateMatrix();
		for (WorldTransform& joint : joints_)
		{
			joint.UpdateMatrix();
		}
		for (WorldTransform& free : frees_)
		{
			free.UpdateMatrix();
		}
		for (std::unique_ptr<Model>& part : parts_)
		{
			part->TransferMatrix();
		}
	}

	//partを関節から外して、関節の位置をpivotに、回転をrotateDegにして、squashだけ縦につぶした分だけ横にふくらませて置く
	void BossRig::SetFree(BossPart part, const Vector3& pivot, const Vector3& rotateDeg, float squash)
	{
		const size_t index = static_cast<size_t>(part);
		const float scale = BossRigConfig::kScale;
		const float height = std::max(1.0f - squash, 0.2f);
		const float widen = 1.0f / std::sqrt(height);
		frees_[index].SetLocal({ { scale * widen, scale * height, scale * widen }, rotateDeg, pivot });
		if (!isFree_[index])
		{
			parts_[index]->SetParent(&frees_[index]);
			isFree_[index] = true;
		}
	}

	//partを関節に戻す
	void BossRig::Attach(BossPart part)
	{
		const size_t index = static_cast<size_t>(part);
		if (!isFree_[index])
		{
			return;
		}
		const std::array<Joint, kPartCount> joints = { { kPelvis, kNeck, kShoulderL, kShoulderR, kHipL, kHipR } };
		parts_[index]->SetParent(&joints_[static_cast<size_t>(joints[index])]);
		isFree_[index] = false;
	}

	//partを見せるか
	void BossRig::SetVisible(BossPart part, bool isVisible)
	{
		isVisible_[static_cast<size_t>(part)] = isVisible;
	}

	//最後にApplyしたときの、partがつながる関節のワールドの位置
	Vector3 BossRig::GetJointPosition(BossPart part) const
	{
		const std::array<Joint, kPartCount> joints = { { kPelvis, kNeck, kShoulderL, kShoulderR, kHipL, kHipR } };
		return joints_[static_cast<size_t>(joints[static_cast<size_t>(part)])].GetWorldPosition();
	}

	//白く光る強さ
	void BossRig::SetFlash(float flash)
	{
		SetFlash(flash, BossRigConfig::kFlashColor);
	}

	//colorの色で光る強さ
	void BossRig::SetFlash(float flash, const Vector3& color)
	{
		for (std::unique_ptr<Model>& part : parts_)
		{
			part->SetEmissive(color, std::max(flash, 0.0f));
		}
	}

	//怒りの強さをパーツに渡す
	void BossRig::SetAnger(float level, float puff)
	{
		for (std::unique_ptr<Model>& part : parts_)
		{
			part->SetShaderParam(0, level);
			part->SetShaderParam(1, puff);
		}
	}

	//メッシュごとの色の濃さを変えて、透けている間はふつうに混ぜて影を落とさない
	void BossRig::SetFade(float alpha)
	{
		fade_ = std::clamp(alpha, 0.0f, 1.0f);
		const bool isOpaque = fade_ >= 1.0f;
		for (size_t i = 0; i < parts_.size(); ++i)
		{
			for (size_t mesh = 0; mesh < colors_[i].size(); ++mesh)
			{
				Vector4 color = colors_[i][mesh];
				color.w *= fade_;
				BlendMode blend = blends_[i][mesh];
				if (!isOpaque)
				{
					blend = BlendMode::Normal;
				}
				parts_[i]->SetColor(color, static_cast<int32_t>(mesh));
				parts_[i]->SetBlendMode(blend, static_cast<int32_t>(mesh));
			}
			parts_[i]->SetCastShadow(isOpaque);
		}
	}

	//見えているパーツを描く
	void BossRig::Draw()
	{
		if (fade_ <= 0.0f)
		{
			return;
		}
		for (size_t i = 0; i < parts_.size(); ++i)
		{
			if (isVisible_[i])
			{
				parts_[i]->Draw();
			}
		}
	}
}
