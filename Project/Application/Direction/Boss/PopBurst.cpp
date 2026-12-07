#include "PopBurst.h"
#include "../Showcase/Billboard.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//板を用意して、何も出ていない状態にする
	void PopBurst::Initialize()
	{
		using namespace BossBeatConfig;
		pops_.assign(static_cast<size_t>(kMaxPops), Pop{});
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kPopShader);
		for (int32_t i = 0; i < kMaxPops; ++i)
		{
			std::unique_ptr<Model> model = Model::Create(ModelConfig::kPlaneModel);
			model->SetShader(shader);
			model->SetBlendMode(BlendMode::Normal);
			model->SetCastShadow(false);
			model->SetEnableLighting(false);
			models_.push_back(std::move(model));
		}
	}

	//星とハートとキラキラを、決めた数ずつはじけさせる
	void PopBurst::Burst(const Vector3& center, int32_t stars, int32_t hearts, int32_t sparkles, float hue)
	{
		for (int32_t i = 0; i < stars; ++i)
		{
			Spawn(center, Shape::Star, hue);
		}
		for (int32_t i = 0; i < hearts; ++i)
		{
			Spawn(center, Shape::Heart, hue);
		}
		for (int32_t i = 0; i < sparkles; ++i)
		{
			Spawn(center, Shape::Sparkle, hue);
		}
	}

	//色相を少しばらつかせて、パステルの色にする
	Vector4 PopBurst::PickColor(float hue)
	{
		using namespace BossBeatConfig;
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		float pick = unit(random_);
		if (hue >= 0.0f)
		{
			pick = hue + (pick * 2.0f - 1.0f) * kHueSpread;
		}
		pick -= std::floor(pick);
		//色相から、赤と緑と青のそれぞれの山をつくる
		const float red = std::clamp(std::abs(pick * 6.0f - 3.0f) - 1.0f, 0.0f, 1.0f);
		const float green = std::clamp(2.0f - std::abs(pick * 6.0f - 2.0f), 0.0f, 1.0f);
		const float blue = std::clamp(2.0f - std::abs(pick * 6.0f - 4.0f), 0.0f, 1.0f);
		const float white = 1.0f - kPastelSaturation;
		return {
			(white + kPastelSaturation * red) * kPastelValue,
			(white + kPastelSaturation * green) * kPastelValue,
			(white + kPastelSaturation * blue) * kPastelValue,
			1.0f };
	}

	//空いている所に1つ、上寄りのばらばらな向きへ、形に合った色と大きさで飛ばす
	void PopBurst::Spawn(const Vector3& center, Shape shape, float hue)
	{
		using namespace BossBeatConfig;
		for (Pop& pop : pops_)
		{
			if (pop.isAlive)
			{
				continue;
			}
			std::uniform_real_distribution<float> unit(-1.0f, 1.0f);
			std::uniform_real_distribution<float> rate(0.6f, 1.0f);
			Vector3 direction = { unit(random_), unit(random_) + kPopUpRate, unit(random_) };
			const float length = std::max(std::sqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z), 0.001f);
			direction = direction * (1.0f / length);
			pop.position = center;
			pop.velocity = direction * (kPopSpeed * rate(random_));
			pop.shape = shape;
			pop.spin = unit(random_) * 360.0f;
			pop.age = 0.0f;
			pop.color = PickColor(hue);
			if (shape == Shape::Heart)
			{
				pop.size = kHeartSize * rate(random_);
			}
			else if (shape == Shape::Sparkle)
			{
				pop.size = kSparkleSize * rate(random_);
			}
			else
			{
				pop.size = kStarSize * rate(random_);
			}
			pop.isAlive = true;
			return;
		}
	}

	//空気でゆっくりになりながら落ち、ぽんと大きくなってから小さくうすれて消える
	void PopBurst::Update(float deltaTime)
	{
		using namespace BossBeatConfig;
		const float drag = std::exp(-kPopDrag * deltaTime);
		for (size_t i = 0; i < pops_.size(); ++i)
		{
			Pop& pop = pops_[i];
			if (!pop.isAlive)
			{
				continue;
			}
			pop.age += deltaTime;
			if (pop.age >= kPopLife)
			{
				pop.isAlive = false;
				continue;
			}
			pop.velocity = pop.velocity * drag;
			pop.velocity.y -= kPopGravity * deltaTime;
			pop.position = pop.position + pop.velocity * deltaTime;

			const float grow = std::clamp(pop.age / kPopGrowTime, 0.0f, 1.0f);
			const float fade = 1.0f - std::clamp((pop.age - kPopLife * 0.5f) / (kPopLife * 0.5f), 0.0f, 1.0f);
			const float size = pop.size * (0.4f + 0.6f * grow) * (0.6f + 0.4f * fade);
			Model& model = *models_[i];
			model.SetColor(pop.color);
			model.SetShaderParam(0, static_cast<float>(static_cast<int32_t>(pop.shape)));
			model.SetShaderParam(1, fade);
			model.SetShaderParam(2, pop.spin * pop.age);
			Billboard::Place(model, pop.position, size);
		}
	}

	//出ているものだけ描く
	void PopBurst::Draw()
	{
		for (size_t i = 0; i < pops_.size(); ++i)
		{
			if (pops_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}

	//出ているものをすべて消す
	void PopBurst::Clear()
	{
		for (Pop& pop : pops_)
		{
			pop.isAlive = false;
		}
	}
}
