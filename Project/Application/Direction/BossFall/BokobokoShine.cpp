#include "BokobokoShine.h"
#include "../Showcase/Billboard.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return clamped * clamped * (3.0f - 2.0f * clamped);
		}
	}

	//両目のキランの板を作って、置き場所と寄り方をParamEditorに出す
	void BokobokoShine::Initialize()
	{
		using namespace BossBeatConfig;
		const uint32_t shader = ShaderManager::Load(kGlintShader);
		for (std::unique_ptr<Model>& glint : glints_)
		{
			glint = Model::Create(ModelConfig::kPlaneModel);
			glint->SetShader(shader);
			glint->SetBlendMode(BlendMode::Normal);
			glint->SetCastShadow(false);
			glint->SetEnableLighting(false);
		}
		centerSide_ = kGlintCenterSide;
		eyeGap_ = kGlintEyeGap;
		glintHeight_ = kGlintHeight;
		glintSize_ = kGlintSize;
		faceZoomRate_ = kFaceZoomRate;
		faceFocusHeight_ = kFaceFocusHeight;
		Clear();

		ParamEditor::BeginGroup("ぼこぼこたーいむの演出 2");
		ParamEditor::RegisterValue("両目のまん中の画面の右への長さ", &centerSide_, 0.01f, -3.0f, 3.0f);
		ParamEditor::RegisterValue("左目と右目の間の長さ", &eyeGap_, 0.01f, 0.0f, 3.0f);
		ParamEditor::RegisterValue("キランの高さ", &glintHeight_, 0.01f, 0.0f, 6.0f);
		ParamEditor::RegisterValue("キランの大きさ", &glintSize_, 0.01f, 0.05f, 5.0f);
		ParamEditor::RegisterValue("顔へ寄ったときの映す広さの倍率", &faceZoomRate_, 0.01f, 0.1f, 1.0f);
		ParamEditor::RegisterValue("顔へ寄ったときのまん中の高さ", &faceFocusHeight_, 0.01f, 0.0f, 6.0f);
		ParamEditor::EndGroup();
	}

	//セリフが出たので、顔へ寄り始めてキランと光らせる
	void BokobokoShine::Start()
	{
		timer_ = 0.0f;
		stopTimer_ = -1.0f;
	}

	//セリフがはじけたので、顔へ寄るのをやめていく
	void BokobokoShine::Stop()
	{
		if (timer_ >= 0.0f && stopTimer_ < 0.0f)
		{
			stopTimer_ = 0.0f;
		}
	}

	//すぐにやめる
	void BokobokoShine::Clear()
	{
		timer_ = -1.0f;
		stopTimer_ = -1.0f;
	}

	//顔へ寄っている割合で、寄るときはすっと速く、やめるときはなめらかに戻す
	float BokobokoShine::GetFaceZoom() const
	{
		using namespace BossBeatConfig;
		if (timer_ < 0.0f)
		{
			return 0.0f;
		}
		const float in = std::clamp(timer_ / kFaceZoomInTime, 0.0f, 1.0f);
		float zoom = 1.0f - (1.0f - in) * (1.0f - in);
		if (stopTimer_ >= 0.0f)
		{
			zoom *= 1.0f - Smooth(stopTimer_ / kFaceZoomOutTime);
		}
		return zoom;
	}

	//両目の少し手前にキランを置く。右目は少し遅れて光る
	void BokobokoShine::Update(float deltaTime, const Vector3& feet, const StageCamera& camera)
	{
		using namespace BossBeatConfig;
		if (timer_ < 0.0f)
		{
			return;
		}
		timer_ += deltaTime;
		if (stopTimer_ >= 0.0f)
		{
			stopTimer_ += deltaTime;
			const bool isGlintDone = timer_ >= kGlintDelay + kGlintSecondDelay + kGlintTime;
			if (stopTimer_ >= kFaceZoomOutTime && isGlintDone)
			{
				Clear();
				return;
			}
		}

		const Vector3 forward = camera.GetViewForward();
		const float flat = std::sqrt(forward.x * forward.x + forward.z * forward.z);
		Vector3 right = { 1.0f, 0.0f, 0.0f };
		if (flat > 0.001f)
		{
			right = { forward.z / flat, 0.0f, -forward.x / flat };
		}
		const Vector3 center = feet + right * centerSide_ + Vector3{ 0.0f, glintHeight_, 0.0f } - forward * kGlintForward;
		const std::array<float, 2> sides = { -0.5f, 0.5f };
		for (size_t i = 0; i < glints_.size(); ++i)
		{
			const float delay = kGlintDelay + kGlintSecondDelay * static_cast<float>(i);
			const float glint = std::clamp((timer_ - delay) / kGlintTime, 0.0f, 1.0f);
			glints_[i]->SetShaderParam(0, glint);
			Billboard::Place(*glints_[i], center + right * (eyeGap_ * sides[i]), glintSize_);
		}
	}

	//光っている間のキランだけ描く
	void BokobokoShine::Draw()
	{
		using namespace BossBeatConfig;
		if (timer_ < 0.0f)
		{
			return;
		}
		for (size_t i = 0; i < glints_.size(); ++i)
		{
			const float delay = kGlintDelay + kGlintSecondDelay * static_cast<float>(i);
			const float glint = (timer_ - delay) / kGlintTime;
			if (glint > 0.0f && glint < 1.0f)
			{
				glints_[i]->Draw();
			}
		}
	}
}
