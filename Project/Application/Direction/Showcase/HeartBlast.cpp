#include "HeartBlast.h"
#include "Billboard.h"
#include "../../Config/ShowcaseFxConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//爆発の板を作る
	void HeartBlast::Initialize()
	{
		board_ = Model::Create(ModelConfig::kPlaneModel);
		board_->SetShader(ShaderManager::Load(ShowcaseFxConfig::kBlastShader));
		board_->SetBlendMode(BlendMode::Normal);
		board_->SetCastShadow(false);
		board_->SetShaderParam(1, ShowcaseFxConfig::kBlastIntensity);
		board_->SetShaderParam(2, 0.37f);
		timer_ = -1.0f;
	}

	//centerで1辺sizeの爆発を始める
	void HeartBlast::Start(const Vector3& center, float size)
	{
		center_ = center;
		size_ = size;
		timer_ = 0.0f;
	}

	//ドンと大きくなりすぎてから少し戻り、燃えつきながら上へのぼる
	void HeartBlast::Update(float deltaTime)
	{
		using namespace ShowcaseFxConfig;
		if (!IsActive())
		{
			return;
		}
		timer_ += deltaTime;
		if (timer_ >= kBlastTime)
		{
			timer_ = -1.0f;
			return;
		}

		const float grow = std::min(timer_ / kBlastGrowTime, 1.0f);
		const float easeOut = 1.0f - (1.0f - grow) * (1.0f - grow) * (1.0f - grow);
		const float overshoot = 1.0f + 0.12f * std::sin(grow * 3.14159265f);
		const float scale = kBlastStartScale + (1.0f - kBlastStartScale) * easeOut;
		const float progress = timer_ / kBlastTime;
		const Vector3 center = center_ + Vector3{ 0.0f, size_ * kBlastRise * 0.1f * progress * progress, 0.0f };
		board_->SetShaderParam(0, progress);
		Billboard::Place(*board_, center, size_ * scale * overshoot);
	}

	//出ているときだけ描く
	void HeartBlast::Draw()
	{
		if (IsActive())
		{
			board_->Draw();
		}
	}
}
