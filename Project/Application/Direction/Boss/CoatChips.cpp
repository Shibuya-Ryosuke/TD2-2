#include "CoatChips.h"
#include "../../Config/BossCoatConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//かけらと火花の積み木を用意して、何も飛んでいない状態にする
	void CoatChips::Initialize()
	{
		using namespace BossCoatConfig;
		pieces_.assign(static_cast<size_t>(kMaxPieces), Piece{});
		models_.clear();
		for (int32_t i = 0; i < kMaxPieces; ++i)
		{
			std::unique_ptr<Model> model = Tsumiki::Create();
			model->SetTex(kChipTexture);
			model->SetCastShadow(false);
			model->SetBlendMode(BlendMode::Normal);
			models_.push_back(std::move(model));
		}
	}

	//空いている所に、かけらと火花を飛ばす
	void CoatChips::Burst(const Vector3& center, int32_t chips, int32_t sparks, float speed)
	{
		for (int32_t i = 0; i < chips; ++i)
		{
			Spawn(center, speed, false);
		}
		for (int32_t i = 0; i < sparks; ++i)
		{
			Spawn(center, speed * BossCoatConfig::kSparkSpeedRate, true);
		}
	}

	//空いている所に1つ、上寄りのばらばらな向きへ飛ばす
	void CoatChips::Spawn(const Vector3& center, float speed, bool isSpark)
	{
		using namespace BossCoatConfig;
		for (Piece& piece : pieces_)
		{
			if (piece.isAlive)
			{
				continue;
			}
			std::uniform_real_distribution<float> unit(-1.0f, 1.0f);
			std::uniform_real_distribution<float> rate(0.5f, 1.0f);
			Vector3 direction = { unit(random_), unit(random_) + kUpRate, unit(random_) };
			const float length = std::max(std::sqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z), 0.001f);
			direction = direction * (1.0f / length);
			piece.position = center;
			piece.velocity = direction * (speed * rate(random_));
			piece.rotate = { unit(random_) * 180.0f, unit(random_) * 180.0f, unit(random_) * 180.0f };
			piece.spin = { unit(random_) * 720.0f, unit(random_) * 720.0f, unit(random_) * 720.0f };
			piece.age = 0.0f;
			piece.life = kChipLife * rate(random_);
			if (isSpark)
			{
				piece.life = kSparkLife * rate(random_);
			}
			piece.isSpark = isSpark;
			piece.isAlive = true;
			return;
		}
	}

	//かけらはくるくる回りながら落ちてうすれ、火花は光りながら小さくなる
	void CoatChips::ApplyLook(Model& model, const Piece& piece) const
	{
		using namespace BossCoatConfig;
		const float rate = std::clamp(piece.age / piece.life, 0.0f, 1.0f);
		if (piece.isSpark)
		{
			const float size = kSparkSize * (1.0f - rate);
			model.SetColor(kSparkColor);
			model.SetEmissive(kSparkGlow, kSparkGlowPower);
			Tsumiki::Place(model, piece.position, { size, size, size }, piece.rotate);
			return;
		}
		Vector4 color = kChipColor;
		color.w = 1.0f - rate * rate;
		model.SetColor(color);
		model.SetEmissive(kChipGlow, kChipGlowPower);
		Tsumiki::Place(model, piece.position, { kChipSize, kChipSize * kChipThin, kChipSize }, piece.rotate);
	}

	//飛ばして落とし、消えたら片づけて行列を確定する
	void CoatChips::Update(float deltaTime)
	{
		for (size_t i = 0; i < pieces_.size(); ++i)
		{
			Piece& piece = pieces_[i];
			if (!piece.isAlive)
			{
				continue;
			}
			piece.age += deltaTime;
			if (piece.age >= piece.life)
			{
				piece.isAlive = false;
				continue;
			}
			piece.velocity.y -= BossCoatConfig::kGravity * deltaTime;
			piece.position = piece.position + piece.velocity * deltaTime;
			piece.rotate = piece.rotate + piece.spin * deltaTime;
			ApplyLook(*models_[i], piece);
			models_[i]->TransferMatrix();
		}
	}

	//飛んでいるものだけ描く
	void CoatChips::Draw()
	{
		for (size_t i = 0; i < pieces_.size(); ++i)
		{
			if (pieces_[i].isAlive)
			{
				models_[i]->Draw();
			}
		}
	}

	//飛んでいるものをすべて消す
	void CoatChips::Clear()
	{
		for (Piece& piece : pieces_)
		{
			piece.isAlive = false;
		}
	}
}
