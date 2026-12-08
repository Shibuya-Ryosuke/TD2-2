#include "CastleFlags.h"
#include "../../Config/StageCastleConfig.h"
#include "../../Object/ModelColor.h"
#include <algorithm>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//modelを棒の根もとpoleが原点に来るようにずらしてscaleの大きさにし、parentの棒につなぐ
		std::unique_ptr<Model> CreateFlag(const char* path, const Vector3& pole, float scale, WorldTransform& parent)
		{
			std::unique_ptr<Model> flag = Model::Create(path);
			//顔の色は画像ではなくmtlの色で書いてあるので、メッシュごとに塗る
			ModelColor::Apply(*flag, path);
			flag->SetCastShadow(false);
			flag->SetParent(&parent);
			flag->SetScale({ scale, scale, scale });
			flag->SetTranslate(pole * -scale);
			return flag;
		}
	}

	//お城の中の旗の材質のメッシュを透明にして、何も描かないシェーダーを付けて隠し、ボスとプレイヤーの旗をもとの旗の棒の所につなぐ
	//お城のシェーダーによっては透明にしただけでは消えないので、シェーダーでも描かないようにする
	void CastleFlags::Initialize(Model& castle, WorldTransform* parent, const std::array<Vector3, 2>& poles)
	{
		using namespace StageCastleConfig;
		polePositions_ = poles;
		if (parent != nullptr)
		{
			castle_.SetParent(parent);
		}
		for (size_t i = 0; i < castle.GetMeshCount(); ++i)
		{
			if (castle.GetMaterialName(i).find(kFlagMaterialMark) != std::string::npos)
			{
				Vector4 color = castle.GetColor(i);
				color.w = 0.0f;
				castle.SetColor(color, static_cast<int32_t>(i));
				castle.SetShader(ShaderManager::Load(kHiddenShader), static_cast<int32_t>(i));
			}
		}
		for (size_t i = 0; i < kFlagCount; ++i)
		{
			poles_[i].SetParent(&castle_);
			bossFlags_[i] = CreateFlag(kBossFlagModel, kBossFlagPole, 1.0f, poles_[i]);
			playerFlags_[i] = CreateFlag(kPlayerFlagModel, kPlayerFlagPole, kPlayerFlagScale, poles_[i]);
		}
		isPlayer_ = false;
		spinDeg_ = 0.0f;
		scale_ = 1.0f;
	}

	//プレイヤーの旗にするか。spinDeg度だけ棒のまわりに回して、scaleの大きさにする
	void CastleFlags::Set(bool isPlayer, float spinDeg, float scale)
	{
		isPlayer_ = isPlayer;
		spinDeg_ = spinDeg;
		scale_ = scale;
	}

	//お城と同じ置き方にして、それぞれの棒の所で回して大きさを変える
	void CastleFlags::Place(const Model& castle)
	{
		castle_.SetLocal({ castle.GetScale(), castle.GetRotate(), castle.GetTranslate() });
		castle_.UpdateMatrix();
		for (size_t i = 0; i < kFlagCount; ++i)
		{
			poles_[i].SetLocal({ { scale_, scale_, scale_ }, { 0.0f, spinDeg_, 0.0f }, polePositions_[i] });
			poles_[i].UpdateMatrix();
			bossFlags_[i]->TransferMatrix();
			playerFlags_[i]->TransferMatrix();
		}
	}

	//index本目の旗の布のまん中のワールドの位置
	Vector3 CastleFlags::GetClothPosition(const Model& castle, size_t index) const
	{
		const Vector3 local = polePositions_[std::min(index, kFlagCount - 1)] + StageCastleConfig::kFlagClothOffset;
		return TransformPoint(local, castle.GetWorldMatrix());
	}

	//index本目の旗の顔がついている面が向いている水平のワールドの向き。顔は表と裏の両方にある
	Vector3 CastleFlags::GetClothFace(const Model& castle, size_t index) const
	{
		const Vector3 pole = polePositions_[std::min(index, kFlagCount - 1)];
		const Vector3 side = TransformPoint(pole + StageCastleConfig::kFlagFaceSide, castle.GetWorldMatrix()) - TransformPoint(pole, castle.GetWorldMatrix());
		const Vector3 flat = { side.x, 0.0f, side.z };
		if (Length(flat) < 0.0001f)
		{
			return { 1.0f, 0.0f, 0.0f };
		}
		return Normalize(flat);
	}

	//ボスかプレイヤーの旗を描く
	void CastleFlags::Draw()
	{
		if (scale_ <= 0.0f)
		{
			return;
		}
		for (size_t i = 0; i < kFlagCount; ++i)
		{
			if (isPlayer_)
			{
				playerFlags_[i]->Draw();
			}
			else
			{
				bossFlags_[i]->Draw();
			}
		}
	}
}
