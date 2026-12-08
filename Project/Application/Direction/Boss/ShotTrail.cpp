#include "ShotTrail.h"
#include "../Showcase/Billboard.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//光の粒の板を作って、何も出ていない状態にする
	void ShotTrail::Initialize()
	{
		using namespace DirectionConfig;
		sparks_.assign(static_cast<size_t>(kTrailCount), Spark{});
		models_.clear();
		const uint32_t shader = ShaderManager::Load(kTrailShader);
		for (int32_t i = 0; i < kTrailCount; ++i)
		{
			std::unique_ptr<Model> model = Model::Create(ModelConfig::kPlaneModel);
			model->SetShader(shader);
			model->SetBlendMode(BlendMode::Normal);
			model->SetCastShadow(false);
			model->SetEnableLighting(false);
			models_.push_back(std::move(model));
		}
		Clear();
	}

	//光の粒をすぐに消す
	void ShotTrail::Clear()
	{
		for (Spark& spark : sparks_)
		{
			spark.isAlive = false;
		}
		emitTimer_ = 0.0f;
		isEmitFrame_ = false;
	}

	//光の粒を少し浮かせて回し、最初にぽんと出てから小さくうすれて消す。決めた間ごとに新しい粒を置くフレームにする
	void ShotTrail::Advance(float deltaTime)
	{
		using namespace DirectionConfig;
		emitTimer_ -= deltaTime;
		isEmitFrame_ = emitTimer_ <= 0.0f;
		if (isEmitFrame_)
		{
			emitTimer_ = std::max(emitTimer_ + kTrailInterval, 0.0f);
		}
		for (size_t i = 0; i < sparks_.size(); ++i)
		{
			Spark& spark = sparks_[i];
			if (!spark.isAlive)
			{
				continue;
			}
			spark.age += deltaTime;
			if (spark.age >= kTrailLife)
			{
				spark.isAlive = false;
				continue;
			}
			spark.position.y += kTrailRise * deltaTime;
			PlaceSpark(i);
		}
	}

	//光の粒の板を、出てからの時間に合わせた大きさと濃さと回りで置く
	void ShotTrail::PlaceSpark(size_t index)
	{
		using namespace DirectionConfig;
		const Spark& spark = sparks_[index];
		const float t = spark.age / kTrailLife;
		const float pop = std::max(std::min(t * 6.0f, 1.0f), 0.2f);
		const float size = spark.size * pop * (1.0f - t * t);
		Model& model = *models_[index];
		model.SetColor(spark.color);
		model.SetShaderParam(0, spark.shape);
		model.SetShaderParam(1, 1.0f - t * t);
		model.SetShaderParam(2, kTrailSpin * spark.spin * spark.age);
		Billboard::Place(model, spark.position, std::max(size, 0.001f));
	}

	//置くフレームなら、空いている粒を1つ、弾の所に少しばらつかせて置く。色は1粒ごとにばらばらな虹色を白へ少し寄せる
	void ShotTrail::Emit(const Vector3& position)
	{
		using namespace DirectionConfig;
		if (!isEmitFrame_ || sparks_.empty())
		{
			return;
		}
		std::uniform_real_distribution<float> unit(-1.0f, 1.0f);
		const size_t index = next_;
		next_ = (next_ + 1) % sparks_.size();
		Spark& spark = sparks_[index];
		spark.position = position + Vector3{ unit(random_), unit(random_), unit(random_) } * kTrailJitter;
		//色相から、赤と緑と青のそれぞれの山をつくる
		std::uniform_real_distribution<float> hueRange(0.0f, 1.0f);
		const float hue = hueRange(random_);
		const float red = std::clamp(std::abs(hue * 6.0f - 3.0f) - 1.0f, 0.0f, 1.0f);
		const float green = std::clamp(2.0f - std::abs(hue * 6.0f - 2.0f), 0.0f, 1.0f);
		const float blue = std::clamp(2.0f - std::abs(hue * 6.0f - 4.0f), 0.0f, 1.0f);
		spark.color = {
			red + (1.0f - red) * kTrailWhiten,
			green + (1.0f - green) * kTrailWhiten,
			blue + (1.0f - blue) * kTrailWhiten,
			1.0f
		};
		spark.age = 0.0f;
		spark.size = kTrailSize + kTrailSizeRandom * unit(random_);
		spark.spin = unit(random_);
		spark.shape = 2.0f;
		if (unit(random_) * 0.5f + 0.5f < kTrailStarRate)
		{
			spark.shape = 0.0f;
		}
		spark.isAlive = true;
		PlaceSpark(index);
	}

	//出ているものだけ描く
	void ShotTrail::Draw()
	{
		for (size_t i = 0; i < sparks_.size(); ++i)
		{
			if (sparks_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}
}
