#include "FloatingCastle.h"
#include "../../Config/SkyConfig.h"
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//お城とcloudsの雲のモデルを作って置き方の位置につなぎ、最初の位置で行列を確定する
	void FloatingCastle::Initialize(const CastleConfig::Placement& placement, std::span<const CastleConfig::CastleCloud> clouds)
	{
		using namespace CastleConfig;
		placement_ = placement;

		//お城は土台の底のまん中を親の位置に合わせて、雲と一緒に大きさをかける
		scaled_.SetParent(&group_);
		scaled_.SetLocal({ { placement.scale, placement.scale, placement.scale }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } });
		turn_.SetParent(&scaled_);
		turn_.SetLocal({ { 1.0f, 1.0f, 1.0f }, { 0.0f, placement.yawDeg, 0.0f }, { 0.0f, 0.0f, 0.0f } });
		castle_ = Model::Create(kModel);
		castle_->SetParent(&turn_);
		castle_->SetTranslate({ -kPivot.x, -kPivot.y, -kPivot.z });
		castle_->SetCastShadow(false);
		//お城の中のもとの旗を隠して、作った旗を立てる。ふだんはボスの顔の旗
		flags_.Initialize(*castle_, &turn_, kFlagPoles);
		flags_.Set(false, 0.0f, 1.0f);

		//雲はゲームと同じ雲のシェーダーで遠くの空になじませる
		const uint32_t shader = ShaderManager::Load(SkyConfig::kCloudShader);
		spots_.assign(clouds.begin(), clouds.end());
		clouds_.clear();
		for (const CastleCloud& spot : spots_)
		{
			std::unique_ptr<Model> cloud = Model::Create(SkyConfig::kCloudModel);
			cloud->SetShader(shader);
			cloud->SetShaderParam(0, kCloudHaze);
			cloud->SetCastShadow(false);
			cloud->SetParent(&scaled_);
			cloud->SetScale({ spot.size, spot.size, spot.size });
			cloud->SetRotate({ 0.0f, kCloudYawDeg + spot.turnDeg, 0.0f });
			clouds_.push_back(std::move(cloud));
		}

		time_ = 0.0f;
		vanishTime_ = -1.0f;
		Update(0.0f);
	}

	//お城を消して、下の雲を外へ流し始める
	void FloatingCastle::Vanish()
	{
		if (IsVanished())
		{
			return;
		}
		vanishTime_ = 0.0f;
	}

	//お城と雲をまとめて上下させ、雲は1つずつ少しずらしてふわふわさせる
	void FloatingCastle::Update(float deltaTime)
	{
		using namespace CastleConfig;
		time_ += deltaTime;
		if (IsVanished())
		{
			vanishTime_ += deltaTime;
		}

		Vector3 position = placement_.position;
		position.y += kBobHeight * std::sin(time_ * kBobSpeed);
		group_.SetLocal({ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, position });
		group_.UpdateMatrix();
		scaled_.UpdateMatrix();
		turn_.UpdateMatrix();
		castle_->TransferMatrix();
		flags_.Place(*castle_);

		//消えたら雲はまん中から外へ流れていく
		float scatter = 0.0f;
		if (IsVanished())
		{
			scatter = kCloudScatterSpeed * vanishTime_;
		}
		for (size_t i = 0; i < clouds_.size(); ++i)
		{
			const CastleCloud& spot = spots_[i];
			Vector3 offset = spot.offset;
			const float length = std::sqrt(offset.x * offset.x + offset.z * offset.z) + 0.001f;
			offset.x += offset.x / length * scatter;
			offset.z += offset.z / length * scatter;
			offset.y += kCloudBobHeight * std::sin(time_ * kCloudBobSpeed + spot.phase);
			clouds_[i]->SetTranslate(offset);
			clouds_[i]->TransferMatrix();
		}
	}

	//お城のまん中のワールドの位置
	Vector3 FloatingCastle::GetCenter() const
	{
		const Matrix4x4& world = group_.GetWorldMatrix();
		return { world.m[3][0], world.m[3][1] + GetHeight() * 0.5f, world.m[3][2] };
	}

	//お城と旗と雲を描いて、消えたお城と旗は描かない
	void FloatingCastle::Draw()
	{
		if (!IsVanished())
		{
			castle_->Draw();
			flags_.Draw();
		}
		for (std::unique_ptr<Model>& cloud : clouds_)
		{
			cloud->Draw();
		}
	}
}
