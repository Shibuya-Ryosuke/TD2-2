#include "BlackFade.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//黒い画像を画面のまん中に置いて、画面と同じ大きさまで広げる
	void BlackFade::Initialize(const char* texturePath)
	{
		const float width = static_cast<float>(DirectXCommon::GetGameWidth());
		const float height = static_cast<float>(DirectXCommon::GetGameHeight());
		sprite_.Initialize(texturePath, { width * 0.5f, height * 0.5f }, Anchor::Center);
		sprite_.SetTransform2D({ { width, height }, 0.0f, { width * 0.5f, height * 0.5f } });
		SetAlpha(0.0f);
	}

	//濃さを色の透明度にする
	void BlackFade::SetAlpha(float alpha)
	{
		alpha_ = std::clamp(alpha, 0.0f, 1.0f);
		sprite_.SetColor({ 1.0f, 1.0f, 1.0f, alpha_ });
		sprite_.TransferMatrix();
	}

	//見えるときだけ描く
	void BlackFade::Draw()
	{
		if (alpha_ <= 0.0f)
		{
			return;
		}
		sprite_.Draw();
	}
}
