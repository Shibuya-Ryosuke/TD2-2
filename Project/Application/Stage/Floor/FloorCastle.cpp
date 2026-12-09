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
		//柵だけのモデルも同じシェーダーで、同じ置き方にする
		fenceModel_ = Model::Create(StageCastleConfig::kFenceModel);
		fenceModel_->SetShader(ShaderManager::Load(StageCastleConfig::kShader));
		fenceModel_->SetCastShadow(false);
		fenceNearModel_ = Model::Create(StageCastleConfig::kFenceModel);
		fenceNearModel_->SetShader(ShaderManager::Load(StageCastleConfig::kNearShader));
		fenceNearModel_->SetBlendMode(BlendMode::Normal);
		fenceNearModel_->SetCastShadow(false);
		isFenceOnly_ = false;
		build_ = 1.0f;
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
		flags_.Place(*model_);

		float brightness = 1.0f;
		if (!floor.IsForeground())
		{
			brightness = LayerConfig::kLowerFloorBrightness;
		}
		const float fade = std::max(floor.GetFade(), 0.0f);
		//積み上げている間は、積み上がった高さより上を描かずに、ふちを光らせる印をつける
		const float buildTop = top + width * (kModelTop - kFloorTop) * std::clamp(build_, 0.0f, 1.0f);
		float shownTop = clipTop;
		if (build_ < 1.0f && buildTop < clipTop)
		{
			shownTop = buildTop + kBuildMark;
		}
		model_->SetShaderParam(0, shownTop);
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
		//柵だけのモデルは奥の柵の内側の所がお城とちがうので、奥行きだけ別に縮めて、奥の柵を床の奥のふちに合わせる
		const float fenceDepth = (maxZ - minZ) / (kFenceInnerFar - kInnerNear);
		const Vector3 fenceScale = { fenceDepth, width, width };
		const Vector3 fenceTranslate = { originX, top - width * kFloorTop, minZ - fenceDepth * kInnerNear };
		//半透明のお城と、柵だけのモデルにも置き方と同じ値を渡す
		for (Model* other : { nearModel_.get(), fenceModel_.get(), fenceNearModel_.get() })
		{
			other->SetScale(model_->GetScale());
			other->SetTranslate(model_->GetTranslate());
			if (other != nearModel_.get())
			{
				other->SetScale(fenceScale);
				other->SetTranslate(fenceTranslate);
			}
			other->SetRotate(model_->GetRotate());
			other->TransferMatrix();
			for (uint32_t i = 0; i < 8; ++i)
			{
				other->SetShaderParam(i, model_->GetShaderParam(i));
			}
		}
		isPlaced_ = fade > 0.0f;
		isNearShown_ = wallAlpha < 0.999f;

		//槍やミサイルが重なったかを見るために、床の内がわと、まわりの壁か柵の外がわを覚える
		innerMin_ = { minX, top, minZ };
		innerMax_ = { maxX, top, maxZ };
		if (isFenceOnly_)
		{
			outerMin_ = { originX + width * kFenceOuterLeft, top + width * (kOuterBottom - kFloorTop), minZ + fenceDepth * (kOuterNear - kInnerNear) };
			outerMax_ = { originX + width * kFenceOuterRight, top + width * (kFenceTop - kFloorTop), minZ + fenceDepth * (kFenceOuterFar - kInnerNear) };
		}
		else
		{
			outerMin_ = { originX + width * kOuterLeft, top + width * (kOuterBottom - kFloorTop), minZ + depth * (kOuterNear - kInnerNear) };
			outerMax_ = { originX + width * kOuterRight, top + width * (kModelTop - kFloorTop), minZ + depth * (kOuterFar - kInnerNear) };
		}
	}

	//外がわの箱には入っていて、床の内がわの上にはおさまりきっていなければ、壁か柵に重なっている
	bool FloorCastle::Overlaps(const Vector3& point, float halfSize) const
	{
		if (!isPlaced_)
		{
			return false;
		}
		const bool inOuter =
			point.x + halfSize > outerMin_.x && point.x - halfSize < outerMax_.x &&
			point.y + halfSize > outerMin_.y && point.y - halfSize < outerMax_.y &&
			point.z + halfSize > outerMin_.z && point.z - halfSize < outerMax_.z;
		if (!inOuter)
		{
			return false;
		}
		const bool inInner =
			point.x - halfSize > innerMin_.x && point.x + halfSize < innerMax_.x &&
			point.z - halfSize > innerMin_.z && point.z + halfSize < innerMax_.z;
		return !inInner;
	}

	//床にはめていて透けきっていなければ描く。柵だけのときは柵だけのモデルを描いて、旗は出さない
	void FloorCastle::Draw()
	{
		if (!isPlaced_)
		{
			return;
		}
		if (isFenceOnly_)
		{
			fenceModel_->Draw();
			if (isNearShown_)
			{
				fenceNearModel_->Draw();
			}
			return;
		}
		model_->Draw();
		if (isNearShown_)
		{
			nearModel_->Draw();
		}
		flags_.Draw();
	}
}
