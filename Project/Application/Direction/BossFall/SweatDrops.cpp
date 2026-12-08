#include "SweatDrops.h"
#include "../Showcase/Billboard.h"
#include "../../Config/BossFallConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//しずくの板を作って、何も出ていない状態にする
	void SweatDrops::Initialize()
	{
		using namespace BossFallConfig;
		drops_.assign(static_cast<size_t>(kSweatCount), Drop{});
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kSweatShader);
		for (int32_t i = 0; i < kSweatCount; ++i)
		{
			std::unique_ptr<Model> model = Model::Create(ModelConfig::kPlaneModel);
			model->SetShader(shader);
			model->SetBlendMode(BlendMode::Normal);
			model->SetCastShadow(false);
			model->SetEnableLighting(false);
			models_.push_back(std::move(model));
		}
		Clear();
	}

	//しずくをすぐに消す
	void SweatDrops::Clear()
	{
		for (Drop& drop : drops_)
		{
			drop.isAlive = false;
		}
	}

	//headのまわりから、ばらばらな横向きと上向きの速さでcount個飛ばす
	void SweatDrops::Burst(const Vector3& head, int32_t count)
	{
		using namespace BossFallConfig;
		if (drops_.empty())
		{
			return;
		}
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		for (int32_t i = 0; i < count; ++i)
		{
			const size_t index = next_;
			next_ = (next_ + 1) % drops_.size();
			Drop& drop = drops_[index];
			const float angle = unit(random_) * std::numbers::pi_v<float> * 2.0f;
			const Vector3 side = { std::cos(angle), 0.0f, std::sin(angle) };
			const float sideSpeed = kSweatSideSpeedMin + (kSweatSideSpeedMax - kSweatSideSpeedMin) * unit(random_);
			const float upSpeed = kSweatUpSpeedMin + (kSweatUpSpeedMax - kSweatUpSpeedMin) * unit(random_);
			drop.position = head + side * (kSweatSpread * unit(random_));
			drop.velocity = side * sideSpeed + Vector3{ 0.0f, upSpeed, 0.0f };
			drop.size = kSweatSize + kSweatSizeRandom * (unit(random_) * 2.0f - 1.0f);
			drop.age = 0.0f;
			drop.isAlive = true;
			PlaceDrop(index);
		}
	}

	//しずくを重力で落としながら進め、時間がたったら消す
	void SweatDrops::Update(float deltaTime)
	{
		using namespace BossFallConfig;
		for (size_t i = 0; i < drops_.size(); ++i)
		{
			Drop& drop = drops_[i];
			if (!drop.isAlive)
			{
				continue;
			}
			drop.age += deltaTime;
			if (drop.age >= kSweatLife)
			{
				drop.isAlive = false;
				continue;
			}
			drop.velocity.y -= kSweatGravity * deltaTime;
			drop.position += drop.velocity * deltaTime;
			PlaceDrop(i);
		}
	}

	//カメラの右と上の向きで、進む向きが画面の上でどちらかを出し、しずくのとがった方を進む向きの反対へ向ける
	void SweatDrops::PlaceDrop(size_t index)
	{
		using namespace BossFallConfig;
		const Drop& drop = drops_[index];
		const Vector3 rotate = CameraManager::GetGameCamera().GetRotate();
		const Vector3 right = { std::cos(rotate.y), 0.0f, -std::sin(rotate.y) };
		const Vector3 up = { std::sin(rotate.x) * std::sin(rotate.y), std::cos(rotate.x), std::sin(rotate.x) * std::cos(rotate.y) };
		const Vector3& velocity = drop.velocity;
		const float screenX = velocity.x * right.x + velocity.y * right.y + velocity.z * right.z;
		const float screenY = velocity.x * up.x + velocity.y * up.y + velocity.z * up.z;
		const float tailAngle = std::atan2(-screenX, -screenY);
		const float t = drop.age / kSweatLife;
		const float fade = 1.0f - std::clamp((t - (1.0f - kSweatFadeRate)) / kSweatFadeRate, 0.0f, 1.0f);
		const float pop = std::min(t * 8.0f, 1.0f);
		Model& model = *models_[index];
		model.SetShaderParam(0, fade);
		model.SetShaderParam(1, tailAngle);
		Billboard::Place(model, drop.position, std::max(drop.size * (0.4f + 0.6f * pop), 0.001f));
	}

	//出ているものだけ描く
	void SweatDrops::Draw()
	{
		for (size_t i = 0; i < drops_.size(); ++i)
		{
			if (drops_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}
}
