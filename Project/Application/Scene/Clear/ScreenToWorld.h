#pragma once
#include <RyoEngine.h>
#include <cmath>

//クリアシーンで、画面の絵と重なるように3Dの粒を置くための変換
namespace App::ScreenToWorld
{
	//1920x1080の画面の位置screenに重なる、カメラの前で1ピクセルがpixelの長さに見える遠さの3Dの位置
	inline RyoEngine::Vector3 Convert(const RyoEngine::Camera& camera, const RyoEngine::Vector2& screen, float pixel)
	{
		constexpr float kScreenWidth = 1920.0f;
		constexpr float kScreenHeight = 1080.0f;
		const RyoEngine::Vector3& rotate = camera.GetRotate();
		const RyoEngine::Vector3 forward = { std::sin(rotate.y) * std::cos(rotate.x), -std::sin(rotate.x), std::cos(rotate.y) * std::cos(rotate.x) };
		const RyoEngine::Vector3 right = { std::cos(rotate.y), 0.0f, -std::sin(rotate.y) };
		const RyoEngine::Vector3 up = {
			forward.y * right.z - forward.z * right.y,
			forward.z * right.x - forward.x * right.z,
			forward.x * right.y - forward.y * right.x };
		const float halfTan = std::tan(camera.GetFovY() * 0.5f);
		const float halfHeight = kScreenHeight * 0.5f * pixel;
		const float distance = halfHeight / halfTan;
		const float ndcX = screen.x / (kScreenWidth * 0.5f) - 1.0f;
		const float ndcY = 1.0f - screen.y / (kScreenHeight * 0.5f);
		return camera.GetTranslate() + forward * distance +
			right * (ndcX * halfHeight * camera.GetAspectRatio()) + up * (ndcY * halfHeight);
	}
}
