#include "HammerChips.h"
#include "../../Config/DirectionConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//足場が砕けたときの木片と同じピンクの積み木で、かけらを作る
	void HammerChips::Initialize()
	{
		const uint32_t shader = ShaderManager::Load(DirectionConfig::kTransitionBlockShader);
		for (Chip& chip : chips_)
		{
			chip.model = Tsumiki::Create();
			chip.model->SetShader(shader);
			chip.model->SetShaderParam(3, 0.9f); //木目をうっすら残してピンクを強く出す
			chip.model->SetCastShadow(false);
			chip.isAlive = false;
		}
		next_ = 0;
	}

	//プレイヤーから遠ざかる向きを中心に左右へ散らし、少しだけプレイヤーの方へも飛ばす。形は少し細長い木のかけらにする
	void HammerChips::Burst(const Vector3& top, const Vector3& from)
	{
		using namespace DirectionConfig;
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		const float awayAngle = std::atan2(top.z - from.z, top.x - from.x);
		const float spread = kHammerChipSpread * std::numbers::pi_v<float> / 180.0f;
		for (int32_t i = 0; i < kHammerChipCount; ++i)
		{
			Chip& chip = chips_[next_];
			next_ = (next_ + 1) % chips_.size();
			float angle = awayAngle + (unit(random_) * 2.0f - 1.0f) * spread;
			if (unit(random_) < kHammerChipBackRate)
			{
				angle += std::numbers::pi_v<float>;
			}
			const float speed = kHammerChipSpeedMin + (kHammerChipSpeedMax - kHammerChipSpeedMin) * unit(random_);
			chip.position = top;
			chip.velocity = {
				std::cos(angle) * speed,
				kHammerChipUpMin + (kHammerChipUpMax - kHammerChipUpMin) * unit(random_),
				std::sin(angle) * speed };
			chip.rotate = { unit(random_) * 360.0f, unit(random_) * 360.0f, unit(random_) * 360.0f };
			chip.spin = { (unit(random_) - 0.5f) * 1440.0f, (unit(random_) - 0.5f) * 1440.0f, (unit(random_) - 0.5f) * 1440.0f };
			const float size = kHammerChipSize * (0.6f + unit(random_) * 0.8f);
			chip.size = { size * (1.2f + unit(random_) * 0.8f), size * (0.5f + unit(random_) * 0.4f), size * (0.7f + unit(random_) * 0.4f) };
			chip.floorY = top.y + chip.size.y * 0.5f;
			chip.position.y = chip.floorY;
			const float tint = unit(random_);
			chip.model->SetColor({ 1.0f, 0.41f + tint * 0.24f, 0.70f + tint * 0.17f, 1.0f });
			chip.age = 0.0f;
			chip.isBounced = false;
			chip.isAlive = true;
			Place(chip);
		}
	}

	//重力で落として回し、床に着いたら1回だけコツンとはねさせて、あとは床の上ですべらせる。終わりのほうで小さくして消す
	void HammerChips::Update(float deltaTime)
	{
		using namespace DirectionConfig;
		for (Chip& chip : chips_)
		{
			if (!chip.isAlive)
			{
				continue;
			}
			chip.age += deltaTime;
			if (chip.age >= kHammerChipLife)
			{
				chip.isAlive = false;
				continue;
			}
			chip.velocity.y -= kHammerChipGravity * deltaTime;
			chip.position += chip.velocity * deltaTime;
			chip.rotate += chip.spin * deltaTime;
			if (chip.position.y < chip.floorY && chip.velocity.y < 0.0f)
			{
				chip.position.y = chip.floorY;
				chip.velocity.x *= kHammerChipFriction;
				chip.velocity.z *= kHammerChipFriction;
				chip.velocity.y = 0.0f;
				chip.spin = chip.spin * kHammerChipFriction;
				if (!chip.isBounced)
				{
					chip.velocity.y = kHammerChipUpMin * kHammerChipBounce;
					chip.isBounced = true;
				}
			}
			Place(chip);
		}
	}

	//消えるまでの終わりのほうで小さくして置く
	void HammerChips::Place(Chip& chip) const
	{
		using namespace DirectionConfig;
		const float t = chip.age / kHammerChipLife;
		const float shrink = 1.0f - std::clamp((t - (1.0f - kHammerChipShrinkRate)) / kHammerChipShrinkRate, 0.0f, 1.0f);
		Tsumiki::Place(*chip.model, chip.position, chip.size * std::max(shrink, 0.001f), chip.rotate);
		chip.model->TransferMatrix();
	}

	//飛んでいるかけらだけ描く
	void HammerChips::Draw()
	{
		for (Chip& chip : chips_)
		{
			if (chip.isAlive)
			{
				chip.model->Draw();
			}
		}
	}
}
