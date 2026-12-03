#pragma once
#include <RyoEngine.h>
#include <memory>
#include <random>
#include "../../Config/FloorConfig.h"

//足場のほかの積み木に使う木目のTsumikiのモデル
namespace App::Tsumiki
{
	//木目の積み木のモデルを作る
	std::unique_ptr<RyoEngine::Model> Create();
	//まん中の位置と大きさと度の回転から行列の値を決めて、原点が下にずれているモデルをまん中で回す
	void Place(RyoEngine::Model& model, const RyoEngine::Vector3& center, const RyoEngine::Vector3& size, const RyoEngine::Vector3& rotateDeg);
	//足場と同じ割合で、足場のカラフルな絵とかける色をランダムに選ぶ
	const FloorConfig::TileTexture& PickTileTexture(std::mt19937& random);
	//modelに足場のカラフルな絵と、その絵にかける色をつける
	void ApplyTileTexture(RyoEngine::Model& model, const FloorConfig::TileTexture& texture);
}
