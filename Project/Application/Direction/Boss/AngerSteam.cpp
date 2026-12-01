#include "AngerSteam.h"
#include "../Showcase/Billboard.h"
#include "../../Config/AngerConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//湯気の板を作る
	void AngerSteam::Initialize()
	{
		boards_.clear();
		const uint32_t shader = ShaderManager::Load(AngerConfig::kSteamShader);
		for (int32_t i = 0; i < AngerConfig::kSteamCount; ++i)
		{
			std::unique_ptr<Model> board = Model::Create(ModelConfig::kCubeModel);
			board->SetShader(shader);
			board->SetBlendMode(BlendMode::Normal);
			board->SetCastShadow(false);
			board->SetShaderParam(1, static_cast<float>(i) * 1.37f);
			boards_.push_back(std::move(board));
		}
		Reset();
	}

	//すぐに怒っていない見た目へ戻す
	void AngerSteam::Reset()
	{
		level_ = 0.0f;
		puffTimer_ = 0.0f;
		isVisible_ = false;
	}

	//プンプンの残りを1から0の強さにする
	float AngerSteam::GetPuff() const
	{
		return std::clamp(puffTimer_ / AngerConfig::kPuffTime, 0.0f, 1.0f);
	}

	//怒りの強さを近づけ、頭の上に湯気の板を並べる
	void AngerSteam::Update(float target, bool isRisen, const Vector3& feet, bool isVisible, float deltaTime)
	{
		const float ease = std::min(AngerConfig::kLevelEaseSpeed * deltaTime, 1.0f);
		level_ += (target - level_) * ease;
		if (isRisen)
		{
			puffTimer_ = AngerConfig::kPuffTime;
		}
		puffTimer_ = std::max(puffTimer_ - deltaTime, 0.0f);

		//怒っていないかボスが見えていないときは湯気を出さない
		const float puff = GetPuff();
		isVisible_ = isVisible && (level_ > 0.01f || puff > 0.0f);
		if (!isVisible_)
		{
			return;
		}

		//板を頭の上に画面の横へ並べ、強い怒りほど大きく、プンプンでふくらませる
		const Matrix4x4 cameraRotate = MakeRotateMatrix(CameraManager::GetGameCamera().GetRotate());
		const Vector3 right = TransformVector3({ 1.0f, 0.0f, 0.0f }, cameraRotate);
		const Vector3 up = TransformVector3({ 0.0f, 1.0f, 0.0f }, cameraRotate);
		const Vector3 head = feet + Vector3{ 0.0f, AngerConfig::kSteamHeadHeight, 0.0f };
		const float size = (AngerConfig::kSteamMinSize + (AngerConfig::kSteamMaxSize - AngerConfig::kSteamMinSize) * level_) * (1.0f + puff * AngerConfig::kPuffGrow);
		const float middle = static_cast<float>(boards_.size() - 1) * 0.5f;
		for (size_t i = 0; i < boards_.size(); ++i)
		{
			const float offset = (static_cast<float>(i) - middle) * AngerConfig::kSteamSpread;
			//板の下のはしが頭のてっぺんに来るように、画面の上へ半分ずらす
			const Vector3 center = head + right * offset + up * (size * 0.5f);
			boards_[i]->SetShaderParam(0, level_);
			boards_[i]->SetShaderParam(2, puff);
			Billboard::Place(*boards_[i], center, size);
		}
	}

	//出ている間だけ描く
	void AngerSteam::Draw()
	{
		if (!isVisible_)
		{
			return;
		}
		for (std::unique_ptr<Model>& board : boards_)
		{
			board->Draw();
		}
	}
}
