#include "FootDust.h"
#include "../Showcase/Billboard.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//ほこりの板を作って、何も出ていない状態にする
	void FootDust::Initialize()
	{
		using namespace DirectionConfig;
		puffs_.assign(static_cast<size_t>(kFootDustCount), Puff{});
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kFootDustShader);
		for (int32_t i = 0; i < kFootDustCount; ++i)
		{
			std::unique_ptr<Model> model = Model::Create(ModelConfig::kPlaneModel);
			model->SetShader(shader);
			model->SetBlendMode(BlendMode::Normal);
			model->SetCastShadow(false);
			model->SetEnableLighting(false);
			model->SetShaderParam(1, static_cast<float>(i) * 1.37f);
			models_.push_back(std::move(model));
		}
		hasLastFeet_ = false;
		walked_ = 0.0f;
		next_ = 0;
	}

	//歩いた距離をためて、決まった距離ごとに左右の足から交互にほこりを立てる
	void FootDust::Update(const Vector3& feet, bool isWalking, float deltaTime)
	{
		using namespace DirectionConfig;
		const Vector3 move = { feet.x - lastFeet_.x, 0.0f, feet.z - lastFeet_.z };
		const float moved = std::sqrt(move.x * move.x + move.z * move.z);
		const bool canCount = hasLastFeet_ && isWalking && moved < kFootDustTeleport;
		lastFeet_ = feet;
		hasLastFeet_ = true;
		if (!canCount)
		{
			walked_ = 0.0f;
		}
		else
		{
			walked_ += moved;
		}
		if (canCount && walked_ >= kFootDustStep && moved > 0.0001f)
		{
			walked_ -= kFootDustStep;
			const Vector3 forward = move * (1.0f / moved);
			const Vector3 right = { forward.z, 0.0f, -forward.x };
			float side = -kFootDustSide;
			if (isRightFoot_)
			{
				side = kFootDustSide;
			}
			isRightFoot_ = !isRightFoot_;
			const Vector3 position = feet + right * side - forward * kFootDustBehind + Vector3{ 0.0f, kFootDustLift, 0.0f };
			Spawn(position, forward * -1.0f);
		}

		for (size_t i = 0; i < puffs_.size(); ++i)
		{
			Puff& puff = puffs_[i];
			if (!puff.isAlive)
			{
				continue;
			}
			puff.age += deltaTime;
			if (puff.age >= kFootDustLife)
			{
				puff.isAlive = false;
				continue;
			}
			puff.position += puff.drift * deltaTime;
			PlacePuff(i);
		}
	}

	//空いているほこりを1つ、positionに立てて、awayの向きへ少し流しながら浮かせる
	void FootDust::Spawn(const Vector3& position, const Vector3& away)
	{
		using namespace DirectionConfig;
		if (puffs_.empty())
		{
			return;
		}
		const size_t index = next_;
		next_ = (next_ + 1) % puffs_.size();
		Puff& puff = puffs_[index];
		puff.position = position;
		puff.drift = away * kFootDustDrift + Vector3{ 0.0f, kFootDustRise, 0.0f };
		puff.age = 0.0f;
		puff.isAlive = true;
		PlacePuff(index);
	}

	//出てからの時間に合わせて、ふくらみながらカメラの方を向けて置く
	void FootDust::PlacePuff(size_t index)
	{
		using namespace DirectionConfig;
		const Puff& puff = puffs_[index];
		const float t = std::clamp(puff.age / kFootDustLife, 0.0f, 1.0f);
		const float grow = 1.0f - (1.0f - t) * (1.0f - t);
		const float size = kFootDustStartSize + (kFootDustEndSize - kFootDustStartSize) * grow;
		Model& model = *models_[index];
		model.SetShaderParam(0, kFootDustOpacity);
		model.SetShaderParam(2, t);
		Billboard::Place(model, puff.position, size);
	}

	//出ているものだけ描く
	void FootDust::Draw()
	{
		for (size_t i = 0; i < puffs_.size(); ++i)
		{
			if (puffs_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}
}
