#include "WarningArea.h"
#include "../../Config/WarningConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//このフレームの警告を空にする
	void WarningArea::Begin()
	{
		count_ = 0;
	}

	//板を1枚使えるようにして返す。足りなければ作る
	Model& WarningArea::Next()
	{
		if (shader_ == 0)
		{
			shader_ = ShaderManager::Load(WarningConfig::kShader);
		}
		if (count_ >= plates_.size())
		{
			std::unique_ptr<Model> plate = Model::Create(ModelConfig::kPlaneModel);
			plate->SetShader(shader_);
			plate->SetBlendMode(BlendMode::Normal);
			plate->SetCastShadow(false);
			plates_.push_back(std::move(plate));
		}
		Model& plate = *plates_[count_];
		++count_;
		return plate;
	}

	//マスごとに4方向のとなりに同じ範囲のマスがあるかを調べてシェーダーに渡し、ふちの線を範囲の外側だけにする
	//しましまのないときは、しましまの向きの代わりに範囲のまん中を、マスの大きさの代わりに波紋の速さの上がり具合を渡す
	void WarningArea::Add(const std::vector<Vector3>& centers, const Vector2& tileSize, float height, const Vector4& color, const Vector3& flow, bool isLocked, float urgency)
	{
		if (centers.empty())
		{
			return;
		}
		const float toleranceX = tileSize.x * WarningConfig::kNeighborTolerance;
		const float toleranceZ = tileSize.y * WarningConfig::kNeighborTolerance;
		const auto hasNeighbor = [&](const Vector3& center, float dx, float dz)
		{
			for (const Vector3& other : centers)
			{
				if (std::abs(other.x - center.x - dx) < toleranceX && std::abs(other.z - center.z - dz) < toleranceZ)
				{
					return 1.0f;
				}
			}
			return 0.0f;
		};
		const float flowLength = std::sqrt(flow.x * flow.x + flow.z * flow.z);
		float hasFlow = 0.0f;
		float flowX = 0.0f;
		float flowZ = 0.0f;
		float lastParam = std::clamp(urgency, 0.0f, 1.0f);
		if (flowLength > 0.0001f)
		{
			hasFlow = 1.0f;
			flowX = flow.x / flowLength;
			flowZ = flow.z / flowLength;
			lastParam = tileSize.x;
		}
		else
		{
			//範囲のまん中から波紋を広げる
			Vector3 middle{};
			for (const Vector3& center : centers)
			{
				middle = middle + center;
			}
			middle = middle * (1.0f / static_cast<float>(centers.size()));
			flowX = middle.x;
			flowZ = middle.z;
		}
		const float scale = 1.0f / ModelConfig::kPlaneModelSize;
		for (const Vector3& center : centers)
		{
			Model& plate = Next();
			plate.SetColor(color);
			plate.SetShaderParam(0, hasNeighbor(center, tileSize.x, 0.0f));
			plate.SetShaderParam(1, hasNeighbor(center, -tileSize.x, 0.0f));
			plate.SetShaderParam(2, hasNeighbor(center, 0.0f, tileSize.y));
			plate.SetShaderParam(3, hasNeighbor(center, 0.0f, -tileSize.y));
			plate.SetShaderParam(4, flowX);
			plate.SetShaderParam(5, flowZ);
			//しましまを流すなら1、場所が決まっていれば2を足して、シェーダーで濃く速く脈打たせる
			float lockFlag = 0.0f;
			if (isLocked)
			{
				lockFlag = 2.0f;
			}
			plate.SetShaderParam(6, hasFlow + lockFlag);
			plate.SetShaderParam(7, lastParam);
			//板をXで90度倒して、前の面を上へ、板の上をZのプラスへ向ける
			plate.SetScale({ tileSize.x * scale, tileSize.y * scale, 1.0f });
			plate.SetRotate({ 90.0f, 0.0f, 0.0f });
			plate.SetTranslate(center + Vector3{ 0.0f, height, 0.0f });
			plate.TransferMatrix();
		}
	}

	//このフレームで使った板だけ描く
	void WarningArea::Draw()
	{
		for (size_t i = 0; i < count_; ++i)
		{
			plates_[i]->Draw();
		}
	}
}
