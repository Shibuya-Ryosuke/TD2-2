#pragma once
#include <RyoEngine.h>
#include <numbers>
#include "../../Config/ModelConfig.h"

//カメラの方を向けた薄い箱の前の面に絵を描く演出で使う
namespace App::Billboard
{
	//今のカメラの回転を度で
	inline RyoEngine::Vector3 CameraRotateDeg()
	{
		const RyoEngine::Vector3 rotate = RyoEngine::CameraManager::GetGameCamera().GetRotate();
		const float radToDeg = 180.0f / std::numbers::pi_v<float>;
		return { rotate.x * radToDeg, rotate.y * radToDeg, rotate.z * radToDeg };
	}

	//1辺sizeの板にしてcenterに置き、前の面をカメラへ向けて行列を確定する
	inline void Place(RyoEngine::Model& model, const RyoEngine::Vector3& center, float size)
	{
		const float scale = size / ModelConfig::kCubeModelSize;
		model.SetScale({ scale, scale, scale * 0.02f });
		model.SetRotate(CameraRotateDeg());
		model.SetTranslate(center);
		model.TransferMatrix();
	}
}
