#include "AngerSteam.h"
#include "../Showcase/Billboard.h"
#include "../../Config/AngerConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//湯気の板を作る
	void AngerSteam::Initialize()
	{
		puffs_.clear();
		const uint32_t shader = ShaderManager::Load(AngerConfig::kSteamShader);
		for (int32_t i = 0; i < AngerConfig::kSteamCount; ++i)
		{
			Puff puff;
			puff.board = Model::Create(ModelConfig::kPlaneModel);
			puff.board->SetShader(shader);
			puff.board->SetBlendMode(BlendMode::Normal);
			puff.board->SetCastShadow(false);
			puff.board->SetShaderParam(1, static_cast<float>(i) * 1.37f);
			puffs_.push_back(std::move(puff));
		}
		Reset();
	}

	//すぐに怒っていない見た目へ戻して、湯気も消す
	void AngerSteam::Reset()
	{
		level_ = 0.0f;
		puffTimer_ = 0.0f;
		spawnTimer_ = 0.0f;
		for (Puff& puff : puffs_)
		{
			puff.isAlive = false;
		}
	}

	//プンプンの残りを1から0の強さにする
	float AngerSteam::GetPuff() const
	{
		return std::clamp(puffTimer_ / AngerConfig::kPuffTime, 0.0f, 1.0f);
	}

	//ボスのまわりのでたらめな所に湯気を1つ湧かせ、体の外へ少し流しながら上へのぼらせる
	void AngerSteam::Spawn(const Vector3& feet, float speedScale)
	{
		using namespace AngerConfig;
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		Puff& puff = puffs_[nextPuff_];
		nextPuff_ = (nextPuff_ + 1) % puffs_.size();

		const float angle = unit(random_) * 2.0f * std::numbers::pi_v<float>;
		const float radius = kSteamRadiusMin + (kSteamRadiusMax - kSteamRadiusMin) * unit(random_);
		const Vector3 side = { std::cos(angle), 0.0f, std::sin(angle) };
		puff.position = feet + side * radius + Vector3{ 0.0f, kSteamBottom + (kSteamTop - kSteamBottom) * unit(random_), 0.0f };
		const float rise = (kSteamRiseSpeed + kSteamRiseRandom * unit(random_)) * speedScale;
		puff.velocity = side * kSteamSideDrift + Vector3{ 0.0f, rise, 0.0f };
		puff.age = 0.0f;
		puff.life = kSteamLife + kSteamLifeRandom * (unit(random_) - 0.5f);
		puff.size = 1.0f + (kSteamStrongSize - 1.0f) * level_;
		puff.isAlive = true;
	}

	//出ている湯気をのぼらせて、だんだん大きくしながらカメラの方へ向けて置く
	void AngerSteam::Advance(float deltaTime)
	{
		using namespace AngerConfig;
		for (Puff& puff : puffs_)
		{
			if (!puff.isAlive)
			{
				continue;
			}
			puff.age += deltaTime;
			if (puff.age >= puff.life)
			{
				puff.isAlive = false;
				continue;
			}
			puff.position += puff.velocity * deltaTime;
			const float t = puff.age / puff.life;
			const float size = (kSteamStartSize + (kSteamEndSize - kSteamStartSize) * std::sqrt(t)) * puff.size;
			puff.board->SetShaderParam(0, 0.4f + 0.6f * level_);
			puff.board->SetShaderParam(2, t);
			Billboard::Place(*puff.board, puff.position, size);
		}
	}

	//怒りの強さを近づけ、強さに合わせた間かくで湯気を湧かせ、プンプンではいっせいに湧かせる
	void AngerSteam::Update(float target, bool isRisen, const Vector3& feet, bool isVisible, float deltaTime)
	{
		using namespace AngerConfig;
		const float ease = std::min(kLevelEaseSpeed * deltaTime, 1.0f);
		level_ += (target - level_) * ease;
		puffTimer_ = std::max(puffTimer_ - deltaTime, 0.0f);

		if (isVisible && isRisen)
		{
			puffTimer_ = kPuffTime;
			for (int32_t i = 0; i < kPuffBurst; ++i)
			{
				Spawn(feet, kPuffSpeed);
			}
		}

		//怒っていて見えているときだけ、怒りが強いほど間をつめて湧かせる
		if (isVisible && level_ > 0.01f)
		{
			spawnTimer_ += (kSteamRateMin + (kSteamRateMax - kSteamRateMin) * level_) * deltaTime;
			while (spawnTimer_ >= 1.0f)
			{
				spawnTimer_ -= 1.0f;
				Spawn(feet, 1.0f);
			}
		}
		else
		{
			spawnTimer_ = 0.0f;
		}
		Advance(deltaTime);
	}

	//出ている湯気だけ描く
	void AngerSteam::Draw()
	{
		for (Puff& puff : puffs_)
		{
			if (puff.isAlive)
			{
				puff.board->Draw();
			}
		}
	}
}
