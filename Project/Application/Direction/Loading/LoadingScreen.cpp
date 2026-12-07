#include "LoadingScreen.h"
#include "../../Config/LoadingConfig.h"

using namespace RyoEngine;

namespace App
{
	//白を画面いっぱいに広げ、文字とドットを右下、アニメーションをまん中に置く
	void LoadingScreen::Initialize()
	{
		using namespace LoadingConfig;
		const float width = static_cast<float>(DirectXCommon::GetGameWidth());
		const float height = static_cast<float>(DirectXCommon::GetGameHeight());
		const Vector2 screenScale = { width / kDesignSize.x, height / kDesignSize.y };
		const Vector2 center = { width * 0.5f, height * 0.5f };

		background_.Initialize(TextureManager::GetWhiteTex(), center, Anchor::Center);
		background_.SetTransform2D({ { width, height }, 0.0f, center });
		background_.TransferMatrix();
		fadeOut_.Initialize(kBlackTexture);

		text_.Initialize(kTextTexture, center, Anchor::Center);
		text_.SetTransform2D({ screenScale, 0.0f, center });
		text_.TransferMatrix();

		for (size_t i = 0; i < dots_.size(); ++i)
		{
			const Vector2 design = kDotCenters[i] - kDotImageOffset;
			const Vector2 position = { design.x * screenScale.x, design.y * screenScale.y };
			dots_[i].Initialize(kDotTexture, position, Anchor::Center);
			dots_[i].SetTransform2D({ screenScale, 0.0f, position });
			dots_[i].TransferMatrix();
		}

		for (size_t i = 0; i < animationFrames_.size(); ++i)
		{
			Sprite& frame = animationFrames_[i];
			frame.Initialize(kAnimationTextures[i], center, Anchor::Center);
			//2枚で同じ範囲を使い、透明な余白を除いたキャラを中央にそろえる
			frame.SetTextureRect(40, 24, 153, 131);
			frame.SetTransform2D({ { screenScale.y, screenScale.y }, 0.0f, center });
			frame.TransferMatrix();
		}
		timer_ = 0.0f;
		fadeTimer_ = 0.0f;
	}

	//見せる秒数がたって読み込みも終わったら手前の黒を濃くしていく
	void LoadingScreen::Update(float deltaTime, bool isLoaded)
	{
		using namespace LoadingConfig;
		timer_ += deltaTime;
		if (timer_ >= kLoadTime && isLoaded)
		{
			fadeTimer_ += deltaTime;
		}
		fadeOut_.SetAlpha(fadeTimer_ / kFadeOutTime);
	}

	//ドットは秒数で0個から3個まで1つずつ増やし、3個のあと全部消えてくり返す
	void LoadingScreen::Draw()
	{
		using namespace LoadingConfig;
		background_.Draw();
		text_.Draw();
		const int32_t steps = static_cast<int32_t>(dots_.size()) + 1;
		const int32_t shown = static_cast<int32_t>(timer_ / kDotStepTime) % steps;
		for (int32_t i = 0; i < shown; ++i)
		{
			dots_[static_cast<size_t>(i)].Draw();
		}
		const size_t frameIndex = static_cast<size_t>(timer_ / kAnimationFrameTime) % animationFrames_.size();
		animationFrames_[frameIndex].Draw();
		fadeOut_.Draw();
	}

	//黒へ消えきったか
	bool LoadingScreen::IsFinished() const
	{
		return fadeTimer_ >= LoadingConfig::kFadeOutTime;
	}
}
