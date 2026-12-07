#include "DizzyStars.h"
#include "../Showcase/Billboard.h"
#include "../../Config/BossDefeatConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//シェーダーで星を描く形の番号
		constexpr float kStarShape = 0.0f;
	}

	//星の板を用意して、消えた状態にする
	void DizzyStars::Initialize()
	{
		using namespace BossDefeatConfig;
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kStarShader);
		for (int32_t i = 0; i < kStarCount; ++i)
		{
			std::unique_ptr<Model> model = Model::Create(ModelConfig::kPlaneModel);
			model->SetShader(shader);
			model->SetBlendMode(BlendMode::Normal);
			model->SetCastShadow(false);
			model->SetEnableLighting(false);
			model->SetColor(kStarColors[static_cast<size_t>(i) % kStarColors.size()]);
			model->SetShaderParam(0, kStarShape);
			models_.push_back(std::move(model));
		}
		Reset();
	}

	//すぐに消す
	void DizzyStars::Reset()
	{
		time_ = 0.0f;
		fade_ = 0.0f;
	}

	//首の上の輪にそって等しい間をあけて星を回し、上下にふわふわさせて、出たり消えたりさせる
	void DizzyStars::Update(float deltaTime, const Vector3& neck, bool isShown)
	{
		using namespace BossDefeatConfig;
		time_ += deltaTime;
		float change = -deltaTime / kStarFadeTime;
		if (isShown)
		{
			change = deltaTime / kStarFadeTime;
		}
		fade_ = std::clamp(fade_ + change, 0.0f, 1.0f);
		if (fade_ <= 0.0f)
		{
			return;
		}
		const float step = std::numbers::pi_v<float> * 2.0f / static_cast<float>(models_.size());
		const Vector3 center = neck + Vector3{ 0.0f, kStarHeight, 0.0f };
		for (size_t i = 0; i < models_.size(); ++i)
		{
			const float angle = time_ * kStarSpeed + step * static_cast<float>(i);
			const float bob = kStarBob * std::sin(time_ * kStarSpeed * 2.0f + static_cast<float>(i));
			const Vector3 position = center + Vector3{ std::cos(angle) * kStarRadius, bob, std::sin(angle) * kStarRadius };
			Model& model = *models_[i];
			model.SetShaderParam(1, fade_);
			model.SetShaderParam(2, angle * (180.0f / std::numbers::pi_v<float>));
			Billboard::Place(model, position, kStarSize * (0.5f + 0.5f * fade_));
		}
	}

	//見えているときだけ描く
	void DizzyStars::Draw()
	{
		if (fade_ <= 0.0f)
		{
			return;
		}
		for (std::unique_ptr<Model>& model : models_)
		{
			model->Draw();
		}
	}
}
