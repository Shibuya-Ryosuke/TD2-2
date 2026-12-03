#include "TransitionPiece.h"
#include "TransitionView.h"
#include "../../Config/DirectionConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"

using namespace RyoEngine;

namespace App
{
	//カメラを親にして、Tsumikiのモデルを作る
	void TransitionPiece::Initialize(WorldTransform* frame, uint32_t shader)
	{
		model_ = Tsumiki::Create();
		model_->SetParent(frame);
		model_->SetShader(shader);
		model_->SetCastShadow(false);
		model_->SetEnableLighting(false);
	}

	//行列を確定する
	void TransitionPiece::Apply(const TransitionView& view)
	{
		//カメラに近すぎるブロックは描かない
		if (position.z < DirectionConfig::kTransitionNearHide)
		{
			isVisible = false;
		}
		if (!isVisible)
		{
			return;
		}

		//積み木のモデルに大きさを合わせる
		Tsumiki::Place(*model_, position, size, rotate);

		//持ち主が決めたシェーダーの値に、平行投影でも遠近法に見せるための値を足して渡す
		Vector4 params0 = shaderParams0;
		Vector4 params1 = shaderParams1;
		params0.y = view.orthoDepthScale;
		params1.w = view.orthoWarp;
		model_->SetShaderParams(0, params0);
		model_->SetShaderParams(1, params1);
		model_->TransferMatrix();
	}

	//モデルの色
	void TransitionPiece::SetColor(const Vector4& color)
	{
		model_->SetColor(color);
	}

	//見えているときだけ描く
	void TransitionPiece::Draw()
	{
		if (isVisible)
		{
			model_->Draw();
		}
	}

	//モデルの絵
	void TransitionPiece::SetTex(const char* texture)
	{
		model_->SetTex(texture);
	}
}
