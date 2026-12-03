#include "CastleDebris.h"
#include "../../Config/FloorConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//積み木のモデルを作って、足場と同じカラフルな画像を順番につける
	void CastleDebris::Initialize()
	{
		for (size_t i = 0; i < blocks_.size(); ++i)
		{
			blocks_[i].model = Tsumiki::Create();
			Tsumiki::ApplyTileTexture(*blocks_[i].model, FloorConfig::kTileTextures[i % FloorConfig::kTileTextures.size()]);
			blocks_[i].model->SetCastShadow(false);
		}
		timer_ = -1.0f;
	}

	//お城のまん中と高さから、外と上へばらばらに飛び散らせる
	void CastleDebris::Burst(const Vector3& center, float height)
	{
		using namespace ShowcaseFxConfig;
		std::uniform_real_distribution<float> unit(-1.0f, 1.0f);
		std::uniform_real_distribution<float> ratio(0.0f, 1.0f);
		for (Block& block : blocks_)
		{
			const Vector3 spread = { unit(random_), unit(random_), unit(random_) };
			block.position = center + spread * (height * kDebrisSpread);
			//カメラのいる手前へはあまり飛ばさない
			Vector3 away = spread;
			away.y = 0.0f;
			away.z = std::max(away.z, away.z * 0.3f);
			const float length = std::sqrt(away.x * away.x + away.z * away.z) + 0.001f;
			away = away * (1.0f / length);
			const float speed = kDebrisSpeedMin + (kDebrisSpeedMax - kDebrisSpeedMin) * ratio(random_);
			block.velocity = { away.x * speed, kDebrisLift * (0.6f + 0.6f * ratio(random_)), away.z * speed };
			block.size = kDebrisSizeMin + (kDebrisSizeMax - kDebrisSizeMin) * ratio(random_);
			block.rotate = { 360.0f * ratio(random_), 360.0f * ratio(random_), 360.0f * ratio(random_) };
			block.spin = { kDebrisSpin * unit(random_), kDebrisSpin * unit(random_), kDebrisSpin * unit(random_) };
		}
		timer_ = 0.0f;
	}

	//重力で落としながら回す
	void CastleDebris::Update(float deltaTime)
	{
		if (timer_ < 0.0f)
		{
			return;
		}
		timer_ += deltaTime;
		if (timer_ >= ShowcaseFxConfig::kDebrisLife)
		{
			timer_ = -1.0f;
			return;
		}
		for (Block& block : blocks_)
		{
			block.velocity.y -= ShowcaseFxConfig::kDebrisGravity * deltaTime;
			block.position = block.position + block.velocity * deltaTime;
			block.rotate = block.rotate + block.spin * deltaTime;
			Tsumiki::Place(*block.model, block.position, { block.size, block.size, block.size }, block.rotate);
			block.model->TransferMatrix();
		}
	}

	//飛んでいる間だけ描く
	void CastleDebris::Draw()
	{
		if (timer_ < 0.0f)
		{
			return;
		}
		for (Block& block : blocks_)
		{
			block.model->Draw();
		}
	}
}
