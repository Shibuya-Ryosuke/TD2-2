#include "CastleRubble.h"
#include "../../Config/RubbleConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include "../Showcase/Billboard.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//空いている土煙を出す
	void CastleRubble::Puff(const Vector3& position, float size)
	{
		for (Cloud& cloud : clouds_)
		{
			if (cloud.isAlive)
			{
				continue;
			}
			cloud.position = position;
			cloud.velocity = { 0.0f, RubbleConfig::kPuffRise, 0.0f };
			cloud.size = size;
			cloud.age = 0.0f;
			cloud.isAlive = true;
			return;
		}
	}

	//降り始める時間を待ってから重力で回しながら落とし、決まった間ごとにもくもくを置いて、床の下まで落ちたら小さくして消す
	bool CastleRubble::UpdateRock(Rock& rock, float deltaTime, float puffInterval)
	{
		using namespace RubbleConfig;
		if (rock.delay > 0.0f)
		{
			rock.delay -= deltaTime;
			return true;
		}
		rock.age += deltaTime;
		rock.velocity.y -= kGravity * deltaTime;
		rock.position += rock.velocity * deltaTime;
		rock.rotate += rock.spin * deltaTime;
		if (rock.age >= kRockLife || rock.position.y < floorHeight_ - kFallBelow)
		{
			return false;
		}
		const float shrink = std::clamp((floorHeight_ - kShrinkBelow - rock.position.y) / (kFallBelow - kShrinkBelow), 0.0f, 1.0f);
		const float size = rock.size * (1.0f - shrink);
		Tsumiki::Place(*rock.model, rock.position, { size, size, size }, rock.rotate);
		rock.model->TransferMatrix();

		//落ちたあとに土煙が残るように、積み木の少し上へずらした所へもくもくを置く
		rock.puffTimer -= deltaTime;
		if (rock.puffTimer <= 0.0f)
		{
			rock.puffTimer += puffInterval;
			const Vector3 jitter = { Random(-kPuffJitter, kPuffJitter), Random(-kPuffJitter, kPuffJitter), Random(-kPuffJitter, kPuffJitter) };
			Puff(rock.position + Vector3{ 0.0f, size * 0.5f, 0.0f } + jitter * size, size * kPuffSizeRate);
		}
		return true;
	}

	//積み木を落として、土煙はゆっくり上りながら大きくなって消える
	void CastleRubble::Update(float deltaTime)
	{
		using namespace RubbleConfig;
		for (Rock& big : bigs_)
		{
			if (big.isAlive)
			{
				big.isAlive = UpdateRock(big, deltaTime, kBigPuffInterval);
			}
		}
		for (Rock& chip : chips_)
		{
			if (chip.isAlive)
			{
				chip.isAlive = UpdateRock(chip, deltaTime, kChipPuffInterval);
			}
		}
		const float strength = kDustStrengthMin + (kDustStrengthMax - kDustStrengthMin) * level_;
		for (Cloud& cloud : clouds_)
		{
			if (!cloud.isAlive)
			{
				continue;
			}
			cloud.age += deltaTime;
			if (cloud.age >= kPuffLife)
			{
				cloud.isAlive = false;
				continue;
			}
			cloud.velocity = cloud.velocity * std::max(1.0f - kPuffDrag * deltaTime, 0.0f);
			cloud.position += cloud.velocity * deltaTime;
			const float life = cloud.age / kPuffLife;
			const float grow = 1.0f + (kPuffGrow - 1.0f) * (1.0f - (1.0f - life) * (1.0f - life));
			cloud.board->SetShaderParam(0, strength);
			cloud.board->SetShaderParam(2, life);
			Billboard::Place(*cloud.board, cloud.position, cloud.size * grow);
		}
	}

	//降り始めたものだけ、積み木、土煙の順に描く
	void CastleRubble::Draw()
	{
		for (Rock& big : bigs_)
		{
			if (big.isAlive && big.delay <= 0.0f)
			{
				big.model->Draw();
			}
		}
		for (Rock& chip : chips_)
		{
			if (chip.isAlive && chip.delay <= 0.0f)
			{
				chip.model->Draw();
			}
		}
		for (Cloud& cloud : clouds_)
		{
			if (cloud.isAlive)
			{
				cloud.board->Draw();
			}
		}
	}
}
