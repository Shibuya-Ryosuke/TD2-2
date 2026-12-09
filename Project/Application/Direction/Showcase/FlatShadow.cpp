#include "FlatShadow.h"
#include "../../Config/ShowcaseConfig.h"
#include <vector>

using namespace RyoEngine;

namespace App
{
	//影だけを落とすシェーダーを読む
	void FlatShadow::Initialize()
	{
		shader_ = ShaderManager::Load(ShowcaseConfig::kFlatShadowShader);
	}

	//メッシュごとのシェーダーと最初の5つの値を覚えてから、影だけ落とすシェーダーで描き、元に戻す
	void FlatShadow::Cast(Model& model) const
	{
		const size_t meshCount = model.GetMeshCount();
		std::vector<uint32_t> shaders(meshCount);
		for (size_t i = 0; i < meshCount; ++i)
		{
			shaders[i] = model.GetShader(i);
		}
		float params[5] = {};
		for (uint32_t i = 0; i < 5; ++i)
		{
			params[i] = model.GetShaderParam(i);
		}

		//影の絵を作るときと同じ光の向きでつぶす
		const Vector3 travel = Normalize(LightManager::GetDirection());
		model.SetShader(shader_);
		model.SetShaderParam(0, travel.x);
		model.SetShaderParam(1, travel.y);
		model.SetShaderParam(2, travel.z);
		model.SetShaderParam(3, floorHeight_ + ShowcaseConfig::kFlatShadowLift);
		model.SetShaderParam(4, ShowcaseConfig::kFlatShadowSquash);
		model.SetCastShadow(true);
		model.Draw();

		//見た目の方は、次のフレームから影を落とさない
		model.SetCastShadow(false);
		for (size_t i = 0; i < meshCount; ++i)
		{
			model.SetShader(shaders[i], static_cast<int32_t>(i));
		}
		for (uint32_t i = 0; i < 5; ++i)
		{
			model.SetShaderParam(i, params[i]);
		}
	}
}
