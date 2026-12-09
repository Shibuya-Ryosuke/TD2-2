#include "BossClipBody.h"
#include "../../Config/AngerConfig.h"
#include "../../Config/BossClipConfig.h"
#include "../../Object/MeshWinding.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//ボスのモデルを読みこみ、怒りのシェーダーにして、もとの色と混ぜ方を覚え、立ち姿にする
	void BossClipBody::Initialize()
	{
		model_ = Model::Create(BossClipConfig::kModel);
		//片方の手のひらの面が内向きで透けて見えるので外向きに直す
		MeshWinding::Correct(*model_);
		model_->SetShader(ShaderManager::Load(AngerConfig::kBossShader));
		colors_.clear();
		blends_.clear();
		for (size_t mesh = 0; mesh < model_->GetMeshCount(); ++mesh)
		{
			colors_.push_back(model_->GetColor(mesh));
			blends_.push_back(model_->GetBlendMode(mesh));
		}
		clip_.clear();
		cycle_ = 0;
		fade_ = 1.0f;
		SetAnger(0.0f, 0.0f);
	}

	//アニメーションが変わったら混ぜながら切りかえ、速さは0にして、秒はこちらで決める
	void BossClipBody::Apply(const char* clip, float clipTime, int32_t cycle, const Vector3& feet, float yawDeg, float squash)
	{
		if (!model_)
		{
			return;
		}
		if (clip != nullptr && (clip_ != clip || cycle_ != cycle))
		{
			clip_ = clip;
			cycle_ = cycle;
			model_->PlayAnimation(clip_, false, BossClipConfig::kBlendTime, true);
		}
		model_->SetAnimationSpeed(0.0f);
		model_->SetAnimationTime(std::max(clipTime, 0.0f));

		//縦につぶした分だけ横にふくらませ、マイナスなら縦にのびて細くなる
		const float scale = BossClipConfig::kScale;
		const float height = std::max(1.0f - squash, 0.2f);
		const float widen = 1.0f / std::sqrt(height);
		model_->SetScale({ scale * widen, scale * height, scale * widen });
		model_->SetRotate({ 0.0f, yawDeg, 0.0f });
		model_->SetTranslate(feet);
		model_->TransferMatrix();
	}

	//怒りの強さとプンプンを、怒りのシェーダーに渡す
	void BossClipBody::SetAnger(float level, float puff)
	{
		if (!model_)
		{
			return;
		}
		model_->SetShaderParam(0, level);
		model_->SetShaderParam(1, puff);
	}

	//形態が変わるときの白さと、形態ごとのふちの光の強さと色を怒りのシェーダーに渡す
	void BossClipBody::SetGlow(float flash, float rim, const Vector3& rimColor)
	{
		if (!model_)
		{
			return;
		}
		model_->SetShaderParam(2, flash);
		model_->SetShaderParam(3, rim);
		//8番目はコーティングに使うので、色の3つだけ渡す
		model_->SetShaderParam(4, rimColor.x);
		model_->SetShaderParam(5, rimColor.y);
		model_->SetShaderParam(6, rimColor.z);
	}

	//つやつやのコーティングの値を、怒りのシェーダーの8番目に渡す
	void BossClipBody::SetCoat(float packed)
	{
		if (!model_)
		{
			return;
		}
		model_->SetShaderParam(7, packed);
	}

	//もとの色の濃さにalphaを掛け、透けている間は半透明で描いて影を落とさない
	void BossClipBody::SetFade(float alpha)
	{
		fade_ = std::clamp(alpha, 0.0f, 1.0f);
		if (!model_)
		{
			return;
		}
		const bool isOpaque = fade_ >= 1.0f;
		for (size_t mesh = 0; mesh < colors_.size(); ++mesh)
		{
			Vector4 color = colors_[mesh];
			color.w *= fade_;
			BlendMode blend = blends_[mesh];
			if (!isOpaque)
			{
				blend = BlendMode::Normal;
			}
			model_->SetColor(color, static_cast<int32_t>(mesh));
			model_->SetBlendMode(blend, static_cast<int32_t>(mesh));
		}
		model_->SetCastShadow(isOpaque);
	}

	//透けきっていなければ描く
	void BossClipBody::Draw()
	{
		if (!model_ || fade_ <= 0.0f)
		{
			return;
		}
		model_->Draw();
	}
}
