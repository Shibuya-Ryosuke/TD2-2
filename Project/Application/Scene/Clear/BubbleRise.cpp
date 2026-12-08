#include "BubbleRise.h"
#include "ScreenToWorld.h"
#include "../../Direction/Showcase/Billboard.h"
#include "../../Config/RankingConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//シャボン玉の板を作って、何も出ていない状態にする
	void BubbleRise::Initialize()
	{
		using namespace RankingConfig;
		bubbles_.assign(static_cast<size_t>(kBubbleCount), Bubble{});
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kBubbleShader);
		for (int32_t i = 0; i < kBubbleCount; ++i)
		{
			std::unique_ptr<Model> model = Model::Create(ModelConfig::kPlaneModel);
			model->SetShader(shader);
			model->SetBlendMode(BlendMode::Normal);
			model->SetCastShadow(false);
			model->SetEnableLighting(false);
			models_.push_back(std::move(model));
		}
		timer_ = -1.0f;
		spawnCarry_ = 0.0f;
		next_ = 0;
	}

	//のぼらせ始める
	void BubbleRise::Start()
	{
		timer_ = 0.0f;
		spawnCarry_ = 0.0f;
	}

	//画面の下の左はしから右はしのどこかから、ばらばらな大きさと速さで出す
	void BubbleRise::Spawn()
	{
		using namespace RankingConfig;
		if (bubbles_.empty())
		{
			return;
		}
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		Bubble& bubble = bubbles_[next_];
		next_ = (next_ + 1) % bubbles_.size();
		bubble.position = { 1920.0f * unit(random_), kBubbleStartY };
		bubble.rise = kBubbleRiseMin + (kBubbleRiseMax - kBubbleRiseMin) * unit(random_);
		bubble.size = kBubbleSizeMin + (kBubbleSizeMax - kBubbleSizeMin) * unit(random_);
		bubble.swaySpeed = kBubbleSwaySpeedMin + (kBubbleSwaySpeedMax - kBubbleSwaySpeedMin) * unit(random_);
		bubble.phase = unit(random_) * std::numbers::pi_v<float> * 2.0f;
		bubble.life = kBubbleLifeMin + (kBubbleLifeMax - kBubbleLifeMin) * unit(random_);
		bubble.age = 0.0f;
		bubble.popAge = -1.0f;
		bubble.isAlive = true;
	}

	//決めた秒数だけ決めた数ずつ出し、ゆらゆらゆらしてぷよぷよさせながらのぼらせる。時間が来るか上まで行ったら、ぱちんと割る
	void BubbleRise::Update(float deltaTime, const Camera& camera)
	{
		using namespace RankingConfig;
		if (timer_ >= 0.0f && timer_ < kBubbleTime)
		{
			timer_ += deltaTime;
			spawnCarry_ += kBubbleRate * deltaTime;
			while (spawnCarry_ >= 1.0f)
			{
				Spawn();
				spawnCarry_ -= 1.0f;
			}
		}
		for (size_t i = 0; i < bubbles_.size(); ++i)
		{
			Bubble& bubble = bubbles_[i];
			if (!bubble.isAlive)
			{
				continue;
			}
			bubble.age += deltaTime;
			if (bubble.popAge < 0.0f)
			{
				bubble.position.y -= bubble.rise * deltaTime;
				if (bubble.age >= bubble.life || bubble.position.y < kBubbleTopY)
				{
					bubble.popAge = 0.0f;
				}
			}
			else
			{
				bubble.popAge += deltaTime;
				if (bubble.popAge >= kBubblePopTime)
				{
					bubble.isAlive = false;
					continue;
				}
			}

			const float swing = std::sin(bubble.age * bubble.swaySpeed + bubble.phase);
			const Vector2 screen = { bubble.position.x + kBubbleSway * swing, bubble.position.y };
			const float wobble = 1.0f + kBubbleWobble * std::sin(bubble.age * bubble.swaySpeed * 2.3f + bubble.phase);
			float burst = 0.0f;
			if (bubble.popAge >= 0.0f)
			{
				burst = bubble.popAge / kBubblePopTime;
			}
			const float fadeIn = std::min(bubble.age / kBubbleFadeIn, 1.0f);
			Model& model = *models_[i];
			model.SetShaderParam(0, fadeIn);
			model.SetShaderParam(1, burst);
			model.SetShaderParam(2, bubble.phase);
			const float size = bubble.size * kPopPixel * wobble;
			Billboard::Place(model, ScreenToWorld::Convert(camera, screen, kPopPixel), std::max(size, 0.001f));
		}
	}

	//出ているシャボン玉を描く
	void BubbleRise::Draw()
	{
		for (size_t i = 0; i < bubbles_.size(); ++i)
		{
			if (bubbles_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}
}
