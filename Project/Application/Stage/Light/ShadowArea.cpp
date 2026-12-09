#include "ShadowArea.h"

using namespace RyoEngine;

namespace App
{
	//範囲の広さをParamEditorに出す
	void ShadowArea::Initialize(const char* group, float halfSize)
	{
		halfSize_ = halfSize;
		ParamEditor::BeginGroup(group);
		ParamEditor::RegisterValue("影の範囲の1辺の半分", &halfSize_, 0.1f, 2.0f, 60.0f);
		ParamEditor::RegisterValue("影の範囲の中心のずれ", &centerOffset_, 0.1f, -50.0f, 50.0f);
		ParamEditor::RegisterValue("カメラの前の中心までの距離", &fallbackDistance_, 0.1f, 0.0f, 100.0f);
		ParamEditor::EndGroup();
	}

	//カメラに付いていくのをやめて、centerのまわりだけに影を落とす
	void ShadowArea::Apply(const Vector3& center)
	{
		ShadowMap::SetFollowCamera(false);
		ShadowMap::SetTargetPosition(center + centerOffset_);
		ShadowMap::SetOrthoHalfSize(halfSize_);
	}

	//カメラの正面の向きをのばして、高さgroundYの面に当たる所を中心にする
	void ShadowArea::ApplyFromCamera(const Camera& camera, float groundY)
	{
		const Vector3 position = camera.GetWorldPosition();
		const Vector3 forward = camera.GetForward();
		Vector3 center = position + forward * fallbackDistance_;
		//下を向いているときだけ面に当たる
		if (forward.y < -0.01f)
		{
			const float distance = (groundY - position.y) / forward.y;
			if (distance > 0.0f)
			{
				center = position + forward * distance;
			}
		}
		Apply(center);
	}

	//エンジンの最初の設定に戻す
	void ShadowArea::Restore()
	{
		const float engineHalfSize = 50.0f; //エンジンの最初の範囲の1辺の半分
		ShadowMap::SetFollowCamera(true);
		ShadowMap::SetOrthoHalfSize(engineHalfSize);
	}
}
