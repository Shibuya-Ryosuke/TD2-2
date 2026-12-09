#include "HeartFountain.h"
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
	//ハートの板を作って、何も出ていない状態にする
	void HeartFountain::Initialize()
	{
		using namespace RankingConfig;
		hearts_.assign(static_cast<size_t>(kFountainCount), Heart{});
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kFountainShader);
		for (int32_t i = 0; i < kFountainCount; ++i)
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

	//噴き上げ始める
	void HeartFountain::Start()
	{
		timer_ = 0.0f;
		spawnCarry_ = 0.0f;
	}

	//画面の下の左はしから右はしのどこかから、上へ強く飛ばす。色はピンクからラベンダーのあたりでえらぶ
	void HeartFountain::Spawn()
	{
		using namespace RankingConfig;
		if (hearts_.empty())
		{
			return;
		}
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		Heart& heart = hearts_[next_];
		next_ = (next_ + 1) % hearts_.size();
		heart.position = { 1920.0f * unit(random_), kFountainStartY };
		heart.velocity = {
			kFountainSideSpeed * (unit(random_) * 2.0f - 1.0f),
			-(kFountainUpSpeedMin + (kFountainUpSpeedMax - kFountainUpSpeedMin) * unit(random_)) };
		heart.size = kFountainSizeMin + (kFountainSizeMax - kFountainSizeMin) * unit(random_);
		heart.swayPhase = unit(random_) * std::numbers::pi_v<float> * 2.0f;
		heart.age = 0.0f;
		heart.isAlive = true;

		//色相から、赤と緑と青のそれぞれの山をつくり、白へ寄せてパステルにする
		float hue = kFountainHueMin + (kFountainHueMax - kFountainHueMin) * unit(random_);
		hue -= std::floor(hue);
		const float red = std::clamp(std::abs(hue * 6.0f - 3.0f) - 1.0f, 0.0f, 1.0f);
		const float green = std::clamp(2.0f - std::abs(hue * 6.0f - 2.0f), 0.0f, 1.0f);
		const float blue = std::clamp(2.0f - std::abs(hue * 6.0f - 4.0f), 0.0f, 1.0f);
		const float white = 1.0f - kFountainSaturation;
		heart.color = {
			white + kFountainSaturation * red,
			white + kFountainSaturation * green,
			white + kFountainSaturation * blue,
			1.0f };
	}

	//決めた秒数だけ決めた数ずつ噴き上げ、重力と空気でふわふわにして、落ちるときは左右にゆらしてかたむける
	void HeartFountain::Update(float deltaTime, const Camera& camera)
	{
		using namespace RankingConfig;
		if (timer_ >= 0.0f && timer_ < kFountainTime)
		{
			timer_ += deltaTime;
			spawnCarry_ += kFountainRate * deltaTime;
			while (spawnCarry_ >= 1.0f)
			{
				Spawn();
				spawnCarry_ -= 1.0f;
			}
		}
		const float drag = std::exp(-kFountainDrag * deltaTime);
		for (size_t i = 0; i < hearts_.size(); ++i)
		{
			Heart& heart = hearts_[i];
			if (!heart.isAlive)
			{
				continue;
			}
			heart.age += deltaTime;
			//うすくせずに、画面の下まで落ちきって見えなくなったら消す
			const bool isBelow = heart.velocity.y > 0.0f && heart.position.y - heart.size * 0.5f > kFountainBottomY;
			if (isBelow || heart.age >= kFountainLife)
			{
				heart.isAlive = false;
				continue;
			}
			heart.velocity.x *= drag;
			heart.velocity.y = std::min(heart.velocity.y + kFountainGravity * deltaTime, kFountainFallSpeed);
			heart.position.x += heart.velocity.x * deltaTime;
			heart.position.y += heart.velocity.y * deltaTime;

			//上がりきって落ち始めたら、だんだん左右にゆらす
			const float falling = std::clamp(heart.velocity.y / kFountainFallSpeed, 0.0f, 1.0f);
			const float swing = std::sin(heart.age * kFountainSwaySpeed + heart.swayPhase);
			const Vector2 screen = { heart.position.x + kFountainSway * swing * falling, heart.position.y };
			const float grow = std::min(heart.age * 6.0f, 1.0f);
			Model& model = *models_[i];
			model.SetColor(heart.color);
			model.SetShaderParam(0, 1.0f);
			model.SetShaderParam(1, 1.0f);
			model.SetShaderParam(2, kFountainTilt * swing * falling);
			const float size = heart.size * kPopPixel * (0.5f + 0.5f * grow);
			Billboard::Place(model, ScreenToWorld::Convert(camera, screen, kPopPixel), std::max(size, 0.001f));
		}
	}

	//出ているハートを描く
	void HeartFountain::Draw()
	{
		for (size_t i = 0; i < hearts_.size(); ++i)
		{
			if (hearts_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}
}
