#include "LayerFloors.h"
#include "../../Config/LayerConfig.h"
#include "../../Config/StageCastleConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//layer層目から始める
	void LayerFloors::Start(int32_t layer)
	{
		layer_ = layer;
		current_ = CreateFloor(layer_, true);
		below_.reset();
		upper_.reset();
	}

	//下の層がまだなければ作る
	void LayerFloors::EnsureBelow()
	{
		if (below_ == nullptr)
		{
			below_ = CreateFloor(layer_ + 1, false);
		}
	}

	//下の層へ進む
	void LayerFloors::AdvanceLayer()
	{
		EnsureBelow();

		//今の層を上の層にして、下の層を明るい今の層にする
		current_->ClearPreview();
		upper_ = std::move(current_);
		current_ = std::move(below_);
		current_->ShowAsCurrentFloor();

		//さらに下の層を作る
		++layer_;
		below_ = CreateFloor(layer_ + 1, false);
	}

	//上の層を消す
	void LayerFloors::ReleaseUpper()
	{
		upper_.reset();
	}

	//3つの床の見た目を確定する
	void LayerFloors::UpdateVisuals()
	{
		if (current_ != nullptr)
		{
			current_->UpdateVisuals();
		}
		if (below_ != nullptr)
		{
			below_->UpdateVisuals();
		}
		if (upper_ != nullptr)
		{
			upper_->UpdateVisuals();
		}
	}

	//ゲームの層の床にはめたお城を置く。下の層のお城は今の層の床にかからないように上を切る
	//プレイヤーかボスが手前のふちの近くにいたら手前の壁をなめらかに透かす
	void LayerFloors::UpdateCastles(const Vector3& player, const Vector3& boss, float deltaTime)
	{
		using namespace StageCastleConfig;
		if (castleCurrent_ == nullptr)
		{
			castleCurrent_ = std::make_unique<FloorCastle>();
			castleBelow_ = std::make_unique<FloorCastle>();
			castleUpper_ = std::make_unique<FloorCastle>();
			castleCurrent_->Initialize();
			castleBelow_->Initialize();
			castleUpper_->Initialize();
		}
		if (current_ == nullptr)
		{
			return;
		}
		//カメラは右手前にあるので、手前のふちと右のふちの近くを見る
		const float nearEdge = current_->GetCellCenter({ 0, 0 }).z - current_->GetTileSizeZ() * 0.5f;
		const float rightEdge = current_->GetCellCenter({ current_->GetWidth() - 1, 0 }).x + current_->GetTileSizeX() * 0.5f;
		const bool isNearFront = std::min(player.z, boss.z) < nearEdge + kNearRange;
		const bool isNearRight = std::max(player.x, boss.x) > rightEdge - kNearRange;
		const bool isNear = isNearFront || isNearRight;
		float target = 1.0f;
		if (isNear)
		{
			target = kNearAlpha;
		}
		nearAlpha_ += (target - nearAlpha_) * std::min(kNearFadeSpeed * deltaTime, 1.0f);

		const float noClip = 100000.0f;
		castleCurrent_->Hide();
		castleBelow_->Hide();
		castleUpper_->Hide();
		if (layer_ >= 0)
		{
			castleCurrent_->Place(*current_, noClip, nearAlpha_);
		}
		if (below_ != nullptr && layer_ + 1 >= 0)
		{
			castleBelow_->Place(*below_, current_->GetHeight() - kBelowClipMargin, 1.0f);
		}
		if (upper_ != nullptr && layer_ - 1 >= 0)
		{
			castleUpper_->Place(*upper_, noClip, 1.0f);
		}
	}

	//下の層、今の層、上の層の順に描いて、お城を描く
	void LayerFloors::Draw()
	{
		if (below_ != nullptr)
		{
			below_->Draw();
		}
		if (current_ != nullptr)
		{
			current_->Draw();
		}
		if (upper_ != nullptr)
		{
			upper_->Draw();
		}
		if (castleCurrent_ != nullptr)
		{
			castleBelow_->Draw();
			castleCurrent_->Draw();
			castleUpper_->Draw();
		}
	}

	//index層目の床を作る
	std::unique_ptr<Floor> LayerFloors::CreateFloor(int32_t index, bool isForeground) const
	{
		//チュートリアルの床も本編の各層も、同じ床を読み込む
		const char* path = LayerConfig::kBattleCsvPath;
		const float height = -static_cast<float>(index) * LayerConfig::kFloorSpacing;

		//床を作って読み込む
		std::unique_ptr<Floor> floor = std::make_unique<Floor>();
		floor->Initialize(path, height, isForeground);
		return floor;
	}

	//1層目のマスで決めた最初の位置をこの層のマスに直す
	Vector3 LayerFloors::GetSpawnPosition(const Floor& floor, int32_t firstLayerX, int32_t firstLayerZ)
	{
		//1層目のマスで指定した場所をこの層のマスの数に合わせる
		int32_t x = static_cast<int32_t>(std::floor((static_cast<float>(firstLayerX) + 0.5f) * static_cast<float>(floor.GetWidth()) / static_cast<float>(LayerConfig::kFirstLayerWidth)));
		int32_t z = static_cast<int32_t>(std::floor((static_cast<float>(firstLayerZ) + 0.5f) * static_cast<float>(floor.GetDepth()) / static_cast<float>(LayerConfig::kFirstLayerDepth)));

		//床の外に出ないようにする
		x = std::clamp(x, 0, floor.GetWidth() - 1);
		z = std::clamp(z, 0, floor.GetDepth() - 1);
		return floor.GetCellCenter({ x, z });
	}
}
