#include "SkyDome.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/SkyConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kPi = 3.14159265f; //円周率
		constexpr float kRadToDeg = 180.0f / kPi; //ラジアンから度へ
		constexpr float kImageAspect = 2.0f; //横が縦の2倍の天球の画像の縦横比
	}

	//いちばん奥に描く光の当たらない天球を作る
	void SkyDome::Initialize()
	{
		model_ = Model::Create(SkyConfig::kSkyDomeModel);
		//深度を書かずにいちばん奥に描いて、光も影もつけない
		model_->SetBackground(true);
		model_->SetEnableLighting(false);
		model_->SetCastShadow(false);
		//カメラについてくるので画面外で省かない
		model_->SetFrustumCulling(false);
		//画面に映らない所で画像が縦にくり返して縞にならないように、上と下の色をのばす
		model_->SetShader(ShaderManager::Load(SkyConfig::kSkyDomeShader));
		scroll_ = 0.0f;
	}

	//正射影のカメラは、カメラの正面の先に中心を置いた大きい球で床と雲をつつみ、画面のはしに見える球の角度を求める
	void SkyDome::Update(const StageCamera& camera, float deltaTime)
	{
		//正射影は奥行きで見た目が変わらないので、中心がカメラの正面の線の上にあれば画面に映る空は同じ
		const float radius = SkyConfig::kSkyDomeGameRadius;
		const Vector3 center = camera.GetViewPosition() + camera.GetViewForward() * SkyConfig::kSkyDomeGameCenter;
		const float halfHeight = camera.GetOrthoSize();
		const float halfWidth = halfHeight * camera.GetAspectRatio();
		const float angleV = std::asin(std::min(halfHeight / radius, 1.0f));
		const float angleU = std::asin(std::min(halfWidth / radius, 1.0f));
		Place(camera.GetViewRotate(), center, radius, angleV, angleU, camera.GetAspectRatio(), SkyConfig::kSkyTextureFill, deltaTime);
	}

	//遠近法のカメラは、まんまるの球のまん中から見るので、画面のはしに見える角度は画角そのまま
	void SkyDome::UpdatePerspective(const Camera& camera)
	{
		const float angleV = camera.GetFovY() * 0.5f;
		const float angleU = std::atan(std::tan(angleV) * camera.GetAspectRatio());
		Place(camera.GetRotate(), camera.GetTranslate(), SkyConfig::kSkyDomeDepth, angleV, angleU, camera.GetAspectRatio(), SkyConfig::kSkyPerspectiveFill, GetDeltaTime());
	}

	//まんまるの球をカメラの向きに合わせてcenterに置き、画面の縦に画像の上から下のfillの割合が入るようにUVを合わせて、雲を流す
	void SkyDome::Place(const Vector3& rotate, const Vector3& center, float radius, float angleV, float angleU, float aspectRatio, float fill, float deltaTime)
	{
		//カメラと同じ向きにすると天球の上が画面の上、奥が画面の奥になる
		model_->SetRotate({ rotate.x * kRadToDeg, rotate.y * kRadToDeg, rotate.z * kRadToDeg });
		model_->SetTranslate(center);
		model_->SetScale({ radius, radius, radius });

		//画面の縦に見えるのは画像の縦のこの割合で、横は画面の縦横比に合わせて引き伸ばされないようにUVを広げる
		const float scaleV = fill / (angleV * 2.0f / kPi);
		const float scaleU = aspectRatio * fill * kPi / (kImageAspect * angleU);
		model_->SetUVScale({ scaleU, scaleV });

		//真ん中を画像の真ん中に合わせ、テクスチャを横にずらして雲を流す
		scroll_ = std::fmod(scroll_ + SkyConfig::kSkyScrollSpeed * deltaTime, 1.0f);
		model_->SetUVTranslate({ scroll_, 0.5f - 0.5f * scaleV });
		model_->TransferMatrix();
	}

	//ほかのものより先に描く
	void SkyDome::Draw()
	{
		model_->Draw();
	}
}
