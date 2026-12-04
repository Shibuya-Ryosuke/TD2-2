#include "TsumikiRoad.h"
#include "../../Config/TitleConfig.h"
#include "../../Config/FloorConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "Tsumiki.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//積み木の番号から乱数を作って、選ばれやすさに合わせて色の画像を選ぶ
	const FloorConfig::TileTexture& TsumikiRoad::PickTexture(size_t index)
	{
		uint32_t hash = static_cast<uint32_t>(index) * 2654435761u;
		hash ^= hash >> 13;
		hash *= 0x5bd1e995u;
		hash ^= hash >> 15;
		uint32_t total = 0;
		for (const FloorConfig::TileTexture& texture : FloorConfig::kTileTextures)
		{
			total += texture.weight;
		}
		uint32_t pick = hash % total;
		for (const FloorConfig::TileTexture& texture : FloorConfig::kTileTextures)
		{
			if (pick < texture.weight)
			{
				return texture;
			}
			pick -= texture.weight;
		}
		return FloorConfig::kTileTextures[0];
	}

	//左のはしから右のはしまで、道の幅の数だけ積み木を並べる
	void TsumikiRoad::Initialize(const RoadConfig::RoadLayout& layout)
	{
		using namespace RoadConfig;
		blocks_.clear();
		const float tileSize = kTileSize * (1.0f - kTileGap);
		const int32_t columns = static_cast<int32_t>(std::ceil((layout.endX - layout.startX) / kTileSize));
		for (int32_t column = 0; column < columns; ++column)
		{
			for (int32_t row = 0; row < layout.rows; ++row)
			{
				Block block;
				block.model = Tsumiki::Create();
				Tsumiki::ApplyTileTexture(*block.model, PickTexture(blocks_.size()));
				block.center = { layout.endX - kTileSize * (static_cast<float>(column) + 0.5f), -kTileThickness * 0.5f, layout.z + kTileSize * (static_cast<float>(row) - static_cast<float>(layout.rows - 1) * 0.5f) };
				block.size = { tileSize, kTileThickness, tileSize };
				Tsumiki::Place(*block.model, block.center, block.size, block.rotate);
				block.model->TransferMatrix();
				blocks_.push_back(std::move(block));
			}
		}
		collapseTimer_ = 0.0f;
		isCollapsing_ = false;
	}

	//feetからの横のマスの数で、遠い積み木ほど先に抜けるように抜ける秒数を決め、傾き方を積み木ごとに変える
	float TsumikiRoad::Collapse(const Vector3& feet)
	{
		using namespace TitleConfig;
		float feetDelay = 0.0f;
		float best = 1.0e9f;
		for (size_t i = 0; i < blocks_.size(); ++i)
		{
			Block& block = blocks_[i];
			const float side = std::abs(block.center.x - feet.x) / RoadConfig::kTileSize;
			const float row = std::abs(block.center.z - feet.z) / RoadConfig::kTileSize;
			const float reach = std::max(kCollapseReach - side - row * kCollapseRowLag, 0.0f);
			block.delay = reach / kCollapseSpeed;
			block.velocity = 0.0f;

			//番号から作った-1から1の値で、傾く向きを積み木ごとにばらばらにする
			const float randomX = std::sin(static_cast<float>(i) * 12.9898f);
			const float randomZ = std::sin(static_cast<float>(i) * 78.233f);
			block.tumble = { kTileTumble * randomX, 0.0f, kTileTumble * randomZ };

			const float distance = std::hypot(block.center.x - feet.x, block.center.z - feet.z);
			if (distance < best)
			{
				best = distance;
				feetDelay = block.delay;
			}
		}
		collapseTimer_ = 0.0f;
		isCollapsing_ = true;
		RyoEngine::Audio::PlaySE(SoundConfig::kTileFall, SoundConfig::kSeVolume);
		return feetDelay;
	}

	//抜ける時間になった積み木から、重力で下へ落としながら傾ける
	void TsumikiRoad::Update(float deltaTime)
	{
		using namespace TitleConfig;
		if (!isCollapsing_)
		{
			return;
		}
		collapseTimer_ += deltaTime;
		for (Block& block : blocks_)
		{
			if (collapseTimer_ < block.delay || block.center.y < kTileHideDepth)
			{
				continue;
			}
			block.velocity = std::min(block.velocity + kTileGravity * deltaTime, kTileMaxFallSpeed);
			block.center.y -= block.velocity * deltaTime;
			block.rotate += block.tumble * deltaTime;
			Tsumiki::Place(*block.model, block.center, block.size, block.rotate);
			block.model->TransferMatrix();
		}
	}

	//画面の下へ抜けきっていない積み木を描く
	void TsumikiRoad::Draw()
	{
		for (Block& block : blocks_)
		{
			if (block.center.y >= TitleConfig::kTileHideDepth)
			{
				block.model->Draw();
			}
		}
	}
}
