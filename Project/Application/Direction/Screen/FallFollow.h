#pragma once
#include <RyoEngine.h>
#include <algorithm>
#include "../../Camera/StageCamera.h"
#include "../../Config/FallInConfig.h"

//雲を抜けて落ちるプレイヤーを、チュートリアルとゲームシーンで同じ映し方で追う
namespace App::FallFollow
{
	//カメラの高さを足元に合わせて、足元の少し上を画面のまん中にし、寄せる
	inline void Apply(StageCamera& camera, const RyoEngine::Vector3& feet)
	{
		camera.SetFloorHeight(feet.y);
		camera.SetPitchOffset(0.0f);
		camera.SetOrthoSize(FallInConfig::kOrthoSize);
		camera.SetFocusOffset(camera.GetCenteringOffset(feet + RyoEngine::Vector3{ 0.0f, FallInConfig::kFocusHeight, 0.0f }));
	}

	//落ちる速さを重力で上げて、いちばん速い速さで止める
	inline float Accelerate(float speed, float deltaTime)
	{
		return std::min(speed + FallInConfig::kGravity * deltaTime, FallInConfig::kMaxFallSpeed);
	}
}
