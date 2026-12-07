#include "FloorCastle.h"
#include "Floor.h"
#include "../../Config/LayerConfig.h"
#include "../../Config/StageCastleConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//お城のモデルと旗を作り、床に影を落とさないようにする
	//透かす手前の壁は、同じお城をもう1つ半透明で作って、そちらで描く
	void FloorCastle::Initialize()
	{
		model_ = Model::Create(StageCastleConfig::kModel);
		model_->SetShader(ShaderManager::Load(StageCastleConfig::kShader));
		model_->SetCastShadow(false);
		nearModel_ = Model::Create(StageCastleConfig::kModel);
		nearModel_->SetShader(ShaderManager::Load(StageCastleConfig::kNearShader));
		nearModel_->SetBlendMode(BlendMode::Normal);
		nearModel_->SetCastShadow(false);
		isNearShown_ = false;
		flags_.Initialize(*model_);
		isPlaced_ = false;
	}

	//床の内側の大きさに合わせて横と奥行きを別々に縮め、手前の壁の内側を床の手前のふちに、床の上の面を壁の下に合わせる
	//下の層は暗くし、今の層は手前と右の壁を半透明のお城でうすく描く。演出で見ている所があればカメラからの間の壁も透かす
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
		const float originX = (minX + maxX) * 0.5f - width * (kInnerLeft + kInnerRight) * 0.5f;
		model_->SetTranslate({ originX, top - width * kFloorTop, minZ - depth * kInnerNear });
		model_->TransferMatrix();
		nearModel_->SetScale(model_->GetScale());
		nearModel_->SetRotate(model_->GetRotate());
		nearModel_->SetTranslate(model_->GetTranslate());
		nearModel_->TransferMatrix();
		flags_.Place(*model_);

		float brightness = 1.0f;
		if (!floor.IsForeground())
		{
			brightness = LayerConfig::kLowerFloorBrightness;
		}
		const float fade = std::max(floor.GetFade(), 0.0f);
		model_->SetShaderParam(0, clipTop);
		//手前の壁は、屋根のはみ出しの分だけ床の方まで、左はしの家より右だけ透かす
		model_->SetShaderParam(1, minZ + depth * kNearOverhang);
		model_->SetShaderParam(3, originX + width * kFrontNearStart);
		//右の壁は、屋根のはみ出しの分だけ床の方まで、奥の塔と家より手前だけ透かす
		model_->SetShaderParam(5, maxX - width * kNearOverhang);
		model_->SetShaderParam(4, minZ + depth * (kRightNearEnd - kInnerNear));
		//演出で見ている所があるときは、手前の壁はいつも透かす
		float wallAlpha = nearAlpha;
		if (isFocused_)
		{
			wallAlpha = std::min(nearAlpha, kFocusAlpha);
		}
		//透かすときは濃さに-1を掛けて渡し、明るさは1にする。透かさないときは明るさを渡す
		float shade = brightness;
		if (wallAlpha < 0.999f)
		{
			shade = -wallAlpha;
		}
		model_->SetShaderParam(2, shade);
		//演出で見ている所がなければ、カメラからの線で透かすのは使わない
		float focusX = -10000.0f;
		if (isFocused_)
		{
			focusX = focus_.x;
		}
		model_->SetShaderParam(6, focusX);
		model_->SetShaderParam(7, focus_.z);
		//半透明のお城にも同じ値を渡す
		for (uint32_t i = 0; i < 8; ++i)
		{
			nearModel_->SetShaderParam(i, model_->GetShaderParam(i));
		}
		isPlaced_ = fade > 0.0f;
		isNearShown_ = wallAlpha < 0.999f;
	}

	//床にはめていて透けきっていなければ描く
	void FloorCastle::Draw()
	{
		if (isPlaced_)
		{
			model_->Draw();
			if (isNearShown_)
			{
				nearModel_->Draw();
			}
			flags_.Draw();
		}
	}
}
