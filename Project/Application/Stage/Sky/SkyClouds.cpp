#include "SkyClouds.h"
#include "../../Camera/StageCamera.h"
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kRadToDeg = 180.0f / std::numbers::pi_v<float>; //ラジアンから度へ
	}

	//雲のモデルを作って雲のシェーダーと段ごとのなじみ方を入れ、親につないで、一度も行列を確定していないモデルを描かないように大きさ0で確定しておく
	void SkyClouds::Initialize()
	{
		const uint32_t shader = ShaderManager::Load(SkyConfig::kCloudShader);
		for (size_t i = 0; i < kCount; ++i)
		{
			const SkyConfig::CloudSpot& spot = SkyConfig::kCloudSpots[i];
			models_[i] = Model::Create(SkyConfig::kCloudModel);
			models_[i]->SetShader(shader);
			models_[i]->SetShaderParam(0, SkyConfig::kCloudLayers[static_cast<size_t>(spot.layer)].haze);
			models_[i]->SetCastShadow(false);
			models_[i]->SetParent(&anchors_[i]);
			anchors_[i].SetLocal({ { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } });
			anchors_[i].UpdateMatrix();
			models_[i]->TransferMatrix();
		}
		time_ = 0.0f;
	}

	//親はカメラと同じ向きにして画面の同じ所に置き、映す広さに合わせて大きさも変えて、画面の上の大きさを変えない
	void SkyClouds::Update(const StageCamera& camera, float deltaTime)
	{
		using namespace SkyConfig;
		time_ += deltaTime;
		const Vector3 forward = camera.GetViewForward();
		const Vector3 right = Normalize(Cross({ 0.0f, 1.0f, 0.0f }, forward));
		const Vector3 up = Cross(forward, right);
		const Vector3 rotate = camera.GetViewRotate();
		const Vector3 rotateDeg = { rotate.x * kRadToDeg, rotate.y * kRadToDeg, rotate.z * kRadToDeg };
		const float halfHeight = camera.GetOrthoSize();
		const float halfWidth = halfHeight * camera.GetAspectRatio();

		for (size_t i = 0; i < kCount; ++i)
		{
			const CloudSpot& spot = kCloudSpots[i];
			const CloudLayer& layer = kCloudLayers[static_cast<size_t>(spot.layer)];
			const float x = spot.screenX + kCloudSwayWidth * std::sin(time_ * kCloudSwaySpeed + spot.phase);
			const float y = spot.screenY + kCloudBobHeight * std::sin(time_ * kCloudBobSpeed + spot.phase);
			const float scale = spot.size * halfHeight;
			const Vector3 position = camera.GetViewPosition() + forward * (layer.depth + spot.depth) + right * (x * halfWidth) + up * (y * halfHeight);
			anchors_[i].SetLocal({ { scale, scale, scale }, rotateDeg, position });
			anchors_[i].UpdateMatrix();

			//雲は親の中で横に長い面をカメラへ向けて、少しだけ向きをゆらす
			const float turn = kCloudTurnDeg * std::sin(time_ * kCloudTurnSpeed + spot.phase);
			models_[i]->SetRotate({ 0.0f, kCloudFaceYawDeg + turn, 0.0f });
			models_[i]->TransferMatrix();
		}
	}

	//雲を描く
	void SkyClouds::Draw()
	{
		for (std::unique_ptr<Model>& model : models_)
		{
			model->Draw();
		}
	}
}
