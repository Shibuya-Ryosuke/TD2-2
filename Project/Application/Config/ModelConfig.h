#pragma once
#include <RyoEngine.h>
#include <cstdint>

//仮のモデルと積み木のモデル
namespace App::ModelConfig
{
	//仮のモデル
	inline constexpr const char* kPlaneModel = "Model/plane.obj"; //シェーダーで絵を描く板で、前の面は-Zを向く
	inline constexpr float kPlaneModelSize = 2.0f; //plane.objの1辺の長さ

	//足場のほかの積み木
	inline constexpr const char* kTsumikiModel = "Model/Tsumiki/Tsumiki.obj"; //木目の積み木
	inline constexpr float kTsumikiModelSize = 2.0f; //Tsumiki.objの1辺の長さ
	inline constexpr float kTsumikiCenterY = 0.92f; //原点から積み木のまん中までの高さで、回すときはまん中を中心にする
}
