#include "WarningMark.h"
#include "../../Config/ModelConfig.h"
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//調整する値をParamEditorに登録する
	void WarningMark::RegisterParams()
	{
		ParamEditor::BeginGroup("警告のビックリマーク");
		ParamEditor::RegisterValue("床のマークの床からの高さ", &floorHeight_, 0.005f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("床のマークの1マスに対する大きさ", &floorSizeRate_, 0.01f, 0.01f, 2.0f);
		ParamEditor::RegisterValue("床のマークの向きの度数", &floorYawDeg_, 1.0f, -360.0f, 360.0f);
		ParamEditor::RegisterValue("槍の上のマークの高さ", &height_, 0.01f, 0.0f, 20.0f);
		ParamEditor::RegisterValue("槍の上のマークの大きさ", &size_, 0.01f, 0.01f, 20.0f);
		ParamEditor::RegisterValue("直前の警告で1秒に点滅する回数", &blinkSpeed_, 0.1f, 0.0f, 30.0f);
		ParamEditor::RegisterColor("色", &color_);
		ParamEditor::EndGroup();
	}

	//このフレームのマークを空にして、点滅の時間を進める
	void WarningMark::Begin(float deltaTime)
	{
		count_ = 0;
		elapsed_ += deltaTime;
	}

	//マークを1枚使えるようにして返す。足りなければ作る
	Model& WarningMark::Next()
	{
		if (count_ >= marks_.size())
		{
			std::unique_ptr<Model> mark = Model::Create(ModelConfig::kPlaneModel);
			mark->SetTex("Resources/ApplicationResources/UI/InGame/emergency.png");
			mark->SetBlendMode(BlendMode::Normal);
			mark->SetCastShadow(false);
			//光の当たり方で暗くならないようにする
			mark->SetEnableLighting(false);
			marks_.push_back(std::move(mark));
		}
		Model& mark = *marks_[count_];
		++count_;
		return mark;
	}

	//直前の警告で、今は消えている時間か。点滅の後ろ半分は消す
	bool WarningMark::IsBlinkHidden(bool isFinal) const
	{
		return isFinal && std::fmod(elapsed_ * blinkSpeed_, 1.0f) >= 0.5f;
	}

	//centersのマスそれぞれに、床に寝かせたマークを重ねる
	void WarningMark::Add(const std::vector<Vector3>& centers, const Vector2& tileSize, bool isFinal)
	{
		if (IsBlinkHidden(isFinal))
		{
			return;
		}
		const float scale = 1.0f / ModelConfig::kPlaneModelSize;
		for (const Vector3& center : centers)
		{
			Model& mark = Next();
			mark.SetColor(color_);
			//警告の板と同じように、Xで90度倒して前の面を上へ向ける
			mark.SetScale({ tileSize.x * floorSizeRate_ * scale, tileSize.y * floorSizeRate_ * scale, 1.0f });
			mark.SetRotate({ 90.0f, floorYawDeg_, 0.0f });
			mark.SetTranslate(center + Vector3{ 0.0f, floorHeight_, 0.0f });
			mark.TransferMatrix();
		}
	}

	//positionの上に、カメラの方を向いたマークを浮かべる
	void WarningMark::AddAt(const Vector3& position, bool isFinal)
	{
		if (IsBlinkHidden(isFinal))
		{
			return;
		}
		//カメラの見ている向きと同じ向きに回すと、板の前の面がカメラの方を向く
		const Vector3 forward = CameraManager::GetGameCamera().GetForward();
		const float radToDeg = 180.0f / std::numbers::pi_v<float>;
		const float yawDeg = std::atan2(forward.x, forward.z) * radToDeg;
		const float pitchDeg = -std::asin(std::fmax(-1.0f, std::fmin(1.0f, forward.y))) * radToDeg;

		Model& mark = Next();
		mark.SetColor(color_);
		const float scale = size_ / ModelConfig::kPlaneModelSize;
		mark.SetScale({ scale, scale, 1.0f });
		mark.SetRotate({ pitchDeg, yawDeg, 0.0f });
		mark.SetTranslate(position + Vector3{ 0.0f, height_, 0.0f });
		mark.TransferMatrix();
	}

	//このフレームで使った板だけ描く
	void WarningMark::Draw()
	{
		for (size_t i = 0; i < count_; ++i)
		{
			marks_[i]->Draw();
		}
	}
}
