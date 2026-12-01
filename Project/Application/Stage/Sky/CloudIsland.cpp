#include "CloudIsland.h"
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//雲のいちばん上の面を置き方の位置に合わせて、shaderで並べる
	void CloudIsland::Initialize(std::span<const SkyConfig::IslandCloud> clouds, const char* shader)
	{
		clouds_.clear();
		time_ = 0.0f;
		const uint32_t shaderIndex = ShaderManager::Load(shader);
		for (const SkyConfig::IslandCloud& spot : clouds)
		{
			Cloud cloud;
			cloud.spot = spot;
			cloud.model = Model::Create(SkyConfig::kCloudModel);
			cloud.model->SetShader(shaderIndex);
			cloud.model->SetShaderParam(0, 0.0f);
			cloud.model->SetCastShadow(false);
			Place(cloud);
			clouds_.push_back(std::move(cloud));
		}
	}

	//centerのまわりの半径radiusの雲をけずって穴をあけ、0で穴をふさぐ
	void CloudIsland::SetHole(const Vector3& center, float radius)
	{
		for (Cloud& cloud : clouds_)
		{
			cloud.model->SetShaderParams(1, { center.x, center.y, center.z, radius });
		}
	}

	//雲を1つずつずらしてふわふわさせる
	void CloudIsland::Update(float deltaTime)
	{
		time_ += deltaTime;
		for (Cloud& cloud : clouds_)
		{
			Place(cloud);
		}
	}

	//今のふわふわで行列を確定する
	void CloudIsland::Place(Cloud& cloud) const
	{
		const SkyConfig::IslandCloud& spot = cloud.spot;
		const float bob = SkyConfig::kIslandBobHeight * std::sin(time_ * SkyConfig::kIslandBobSpeed + spot.phase);
		cloud.model->SetScale({ spot.size, spot.size, spot.size });
		cloud.model->SetRotate({ 0.0f, SkyConfig::kCloudFaceYawDeg + spot.turnDeg, 0.0f });
		cloud.model->SetTranslate({ spot.top.x, spot.top.y - SkyConfig::kIslandCloudTop * spot.size + bob, spot.top.z });
		cloud.model->TransferMatrix();
	}

	//雲を描く
	void CloudIsland::Draw()
	{
		for (Cloud& cloud : clouds_)
		{
			cloud.model->Draw();
		}
	}
}
