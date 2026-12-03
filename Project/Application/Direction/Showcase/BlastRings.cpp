#include "BlastRings.h"
#include "Billboard.h"
#include "../../Config/ShowcaseFxConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//使い回す輪の板を作る
	void BlastRings::Initialize()
	{
		rings_.clear();
		next_ = 0;
		const uint32_t shader = ShaderManager::Load(ShowcaseFxConfig::kRingShader);
		for (uint32_t i = 0; i < ShowcaseFxConfig::kRingPoolSize; ++i)
		{
			Ring ring;
			ring.board = Model::Create(ModelConfig::kPlaneModel);
			ring.board->SetShader(shader);
			ring.board->SetBlendMode(BlendMode::Add);
			ring.board->SetCastShadow(false);
			rings_.push_back(std::move(ring));
		}
	}

	//centerから1辺sizeまで広がる虹の輪を出す
	void BlastRings::SpawnRainbow(const Vector3& center, float size)
	{
		Spawn(center, size, ShowcaseFxConfig::kRainbowRingTime, ShowcaseFxConfig::kRainbowRingThickness, 0.0f);
	}

	//centerから1辺sizeまで広がるカキーンの金の輪を出す
	void BlastRings::SpawnGold(const Vector3& center, float size)
	{
		Spawn(center, size, ShowcaseFxConfig::kGoldRingTime, ShowcaseFxConfig::kGoldRingThickness, 1.0f);
	}

	//空いている輪を使って出す
	void BlastRings::Spawn(const Vector3& center, float size, float time, float thickness, float gold)
	{
		if (rings_.empty())
		{
			return;
		}
		Ring& ring = rings_[next_];
		next_ = (next_ + 1) % rings_.size();
		ring.center = center;
		ring.size = size;
		ring.time = time;
		ring.thickness = thickness;
		ring.age = 0.0f;
		ring.board->SetShaderParam(1, thickness);
		ring.board->SetShaderParam(3, gold);
	}

	//勢いよく広がって、広がりきるころに薄くなって消える
	void BlastRings::Update(float deltaTime)
	{
		for (Ring& ring : rings_)
		{
			if (ring.age < 0.0f)
			{
				continue;
			}
			ring.age += deltaTime;
			const float t = ring.age / ring.time;
			if (t >= 1.0f)
			{
				ring.age = -1.0f;
				continue;
			}
			const float spread = 1.0f - (1.0f - t) * (1.0f - t);
			const float radius = 0.08f + 0.86f * spread;
			ring.board->SetShaderParam(0, radius);
			ring.board->SetShaderParam(2, ShowcaseFxConfig::kRingIntensity * (1.0f - t * t));
			Billboard::Place(*ring.board, ring.center, ring.size);
		}
	}

	//出ている輪だけ描く
	void BlastRings::Draw()
	{
		for (Ring& ring : rings_)
		{
			if (ring.age >= 0.0f)
			{
				ring.board->Draw();
			}
		}
	}
}
