#include "LoadingScreen.h"
#include "../../Config/LoadingConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr float kFullTurn = 2.0f * std::numbers::pi_v<float>; //1周のラジアン

		//ゆっくり始まってゆっくり止まる0から1
		float Smooth(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return clamped * clamped * (3.0f - 2.0f * clamped);
		}
	}

	//黒を画面いっぱいに広げ、文字とドットは作った画面の大きさから今の画面に合わせ、アイコンはまん中に置く
	void LoadingScreen::Initialize()
	{
		using namespace LoadingConfig;
		const float width = static_cast<float>(DirectXCommon::GetGameWidth());
		const float height = static_cast<float>(DirectXCommon::GetGameHeight());
		screenScale_ = { width / kDesignSize.x, height / kDesignSize.y };

		background_.Initialize(kBlackTexture);
		background_.SetAlpha(1.0f);
		fadeOut_.Initialize(kBlackTexture);

		const Vector2 center = { width * 0.5f, height * 0.5f };
		text_.Initialize(kTextTexture, center, Anchor::Center);
		text_.SetTransform2D({ screenScale_, 0.0f, center });
		text_.TransferMatrix();

		for (size_t i = 0; i < dots_.size(); ++i)
		{
			const Vector2 design = kDotCenters[i] - kDotImageOffset;
			const Vector2 position = { design.x * screenScale_.x, design.y * screenScale_.y };
			dots_[i].Initialize(kDotTexture, position, Anchor::Center);
			dots_[i].SetTransform2D({ screenScale_, 0.0f, position });
			dots_[i].TransferMatrix();
		}

		icon_.Initialize(kIconTexture, center, Anchor::Center);
		timer_ = 0.0f;
		fadeTimer_ = 0.0f;
		PlaceIcon();
	}

	//くるっと1周して少し止まるのをくり返す
	void LoadingScreen::PlaceIcon()
	{
		using namespace LoadingConfig;
		const float cycle = std::fmod(timer_, kIconSpinTime + kIconRestTime);
		const float turn = Smooth(cycle / kIconSpinTime) * kFullTurn;
		const float width = static_cast<float>(DirectXCommon::GetGameWidth());
		const float height = static_cast<float>(DirectXCommon::GetGameHeight());
		const float scale = kIconScale * screenScale_.y;
		icon_.SetTransform2D({ { scale, scale }, turn, { width * 0.5f, height * 0.5f } });
		icon_.TransferMatrix();
	}

	//アイコンを回し、見せる秒数がたって読み込みも終わったら手前の黒を濃くしていく
	void LoadingScreen::Update(float deltaTime, bool isLoaded)
	{
		using namespace LoadingConfig;
		timer_ += deltaTime;
		PlaceIcon();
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
		icon_.Draw();
		fadeOut_.Draw();
	}

	//黒へ消えきったか
	bool LoadingScreen::IsFinished() const
	{
		return fadeTimer_ >= LoadingConfig::kFadeOutTime;
	}
}
