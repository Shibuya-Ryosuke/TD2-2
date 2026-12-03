#include "FloorCastle.h"
#include "Floor.h"
#include "../../Config/LayerConfig.h"
#include "../../Config/StageCastleConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//お城のモデルを作り、床に影を落とさないようにする
	void FloorCastle::Initialize()
	{
		model_ = Model::Create(StageCastleConfig::kModel);
		model_->SetShader(ShaderManager::Load(StageCastleConfig::kShader));
		model_->SetCastShadow(false);
		isPlaced_ = false;
	}

	//床の内側の大きさに合わせて横と奥行きを別々に縮め、手前の壁の内側を床の手前のふちに、床の上の面を壁の下に合わせる
	//下の層は暗く、ボスが落ちる間の上の層は床と同じだけ透かす
	void FloorCastle::Place(const Floor& floor, float clipTop, float nearAlpha)
	{
		using namespace StageCastleConfig;
		const Vector3 first = floor.GetCellCenter({ 0, 0 });
		const Vector3 last = floor.GetCellCenter({ floor.GetWidth() - 1, floor.GetDepth() - 1 });
		const float minX = first.x - floor.GetTileSizeX() * 0.5f;
		const float maxX = last.x + floor.GetTileSizeX() * 0.5f;
		const float minZ = first.z - floor.GetTileSizeZ() * 0.5f;
		const float maxZ = last.z + floor.GetTileSizeZ() * 0.5f;
		const float width = (maxX - minX) / (kInnerRight - kInnerLeft);
		const float depth = (maxZ - minZ) / (kInnerFar - kInnerNear);
		const float top = floor.GetHeight();

		//Yで回すので、モデルのXが奥行きに、Zが横になる
		model_->SetScale({ depth, width, width });
		model_->SetRotate({ 0.0f, kYawDeg, 0.0f });
		model_->SetTranslate({
			(minX + maxX) * 0.5f - width * (kInnerLeft + kInnerRight) * 0.5f,
			top - width * kFloorTop,
			minZ - depth * kInnerNear });
		model_->TransferMatrix();

		float brightness = 1.0f;
		if (!floor.IsForeground())
		{
			brightness = LayerConfig::kLowerFloorBrightness;
		}
		const float fade = std::max(floor.GetFade(), 0.0f);
		model_->SetShaderParam(0, clipTop);
		model_->SetShaderParam(1, minZ - kNearWallDepth);
		model_->SetShaderParam(2, nearAlpha);
		model_->SetShaderParam(3, brightness);
		model_->SetShaderParam(4, fade);
		model_->SetShaderParam(5, maxX + kNearWallDepth);
		isPlaced_ = fade > 0.0f;
	}

	//床にはめていて透けきっていなければ描く
	void FloorCastle::Draw()
	{
		if (isPlaced_)
		{
			model_->Draw();
		}
	}
}
