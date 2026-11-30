#include "FloatingCastle.h"
#include "../../Config/SkyConfig.h"
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//お城と雲のモデルを作って親につなぎ、最初の位置で行列を確定する
	void FloatingCastle::Initialize()
	{
		using namespace TitleConfig;

		//お城は土台の底のまん中を親の位置に合わせる
		turn_.SetParent(&group_);
		turn_.SetLocal({ { kCastleScale, kCastleScale, kCastleScale }, { 0.0f, kCastleYawDeg, 0.0f }, { 0.0f, 0.0f, 0.0f } });
		castle_ = Model::Create(kCastleModel);
		castle_->SetParent(&turn_);
		castle_->SetTranslate({ -kCastlePivot.x, -kCastlePivot.y, -kCastlePivot.z });
		castle_->SetCastShadow(false);

		//雲はゲームと同じ雲のシェーダーで遠くの空になじませる
		const uint32_t shader = ShaderManager::Load(SkyConfig::kCloudShader);
		for (size_t i = 0; i < kCloudCount; ++i)
		{
			const CastleCloud& spot = kCastleClouds[i];
			clouds_[i] = Model::Create(SkyConfig::kCloudModel);
			clouds_[i]->SetShader(shader);
			clouds_[i]->SetShaderParam(0, kCastleCloudHaze);
			clouds_[i]->SetCastShadow(false);
			clouds_[i]->SetParent(&group_);
			clouds_[i]->SetScale({ spot.size, spot.size, spot.size });
			clouds_[i]->SetRotate({ 0.0f, kCastleCloudYawDeg + spot.turnDeg, 0.0f });
		}

		time_ = 0.0f;
		Update(0.0f);
	}

	//お城と雲をまとめて上下させ、雲は1つずつ少しずらしてふわふわさせる
	void FloatingCastle::Update(float deltaTime)
	{
		using namespace TitleConfig;
		time_ += deltaTime;

		Vector3 position = kCastlePosition;
		position.y += kCastleBobHeight * std::sin(time_ * kCastleBobSpeed);
		group_.SetLocal({ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, position });
		group_.UpdateMatrix();
		turn_.UpdateMatrix();
		castle_->TransferMatrix();

		for (size_t i = 0; i < kCloudCount; ++i)
		{
			const CastleCloud& spot = kCastleClouds[i];
			Vector3 offset = spot.offset;
			offset.y += kCastleCloudBobHeight * std::sin(time_ * kCastleCloudBobSpeed + spot.phase);
			clouds_[i]->SetTranslate(offset);
			clouds_[i]->TransferMatrix();
		}
	}

	//お城と雲を描く
	void FloatingCastle::Draw()
	{
		castle_->Draw();
		for (std::unique_ptr<Model>& cloud : clouds_)
		{
			cloud->Draw();
		}
	}
}
