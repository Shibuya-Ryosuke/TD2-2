#include "CastlePieces.h"
#include "../../Config/RubbleConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr size_t kRoofIndex = 5; //三角の屋根のパーツの番号

		//vを、積み木を置くときと同じくX→Y→Zの順に度で回す
		Vector3 Turn(const Vector3& v, const Vector3& deg)
		{
			const float toRad = std::numbers::pi_v<float> / 180.0f;
			const float cx = std::cos(deg.x * toRad);
			const float sx = std::sin(deg.x * toRad);
			const float cy = std::cos(deg.y * toRad);
			const float sy = std::sin(deg.y * toRad);
			const float cz = std::cos(deg.z * toRad);
			const float sz = std::sin(deg.z * toRad);
			const Vector3 afterX = { v.x, v.y * cx - v.z * sx, v.y * sx + v.z * cx };
			const Vector3 afterY = { afterX.x * cy + afterX.z * sy, afterX.y, -afterX.x * sy + afterX.z * cy };
			return { afterY.x * cz - afterY.y * sz, afterY.x * sz + afterY.y * cz, afterY.z };
		}
	}

	//降らせるパーツの、積み木と屋根のモデルを作る
	void CastlePieces::Initialize()
	{
		using namespace RubbleConfig;
		pieces_.clear();
		pieces_.resize(static_cast<size_t>(kPieceCount));
		for (Piece& piece : pieces_)
		{
			CreateParts(piece);
		}
		Reset();
	}

	//パーツの積み木と屋根のモデルを作る
	void CastlePieces::CreateParts(Piece& piece)
	{
		for (size_t i = 0; i < piece.parts.size(); ++i)
		{
			Part& part = piece.parts[i];
			if (i == kRoofIndex)
			{
				part.model = Model::Create(RubbleConfig::kRoofModel);
				part.model->SetTex(RubbleConfig::kRoofTexture);
				part.isRoof = true;
			}
			else
			{
				part.model = Tsumiki::Create();
			}
			part.model->SetCastShadow(false);
		}
	}

	//出ているものを全部消す
	void CastlePieces::Reset()
	{
		for (Piece& piece : pieces_)
		{
			piece.isAlive = false;
		}
	}

	//lowからhighのばらばらな値
	float CastlePieces::Random(float low, float high)
	{
		std::uniform_real_distribution<float> range(low, high);
		return range(random_);
	}

	//降らせるパーツの種類をばらばらに選ぶ
	CastlePieces::Kind CastlePieces::PickKind()
	{
		const float roll = Random(0.0f, 3.0f);
		if (roll < 1.4f)
		{
			return Kind::Tower;
		}
		if (roll < 2.3f)
		{
			return Kind::Wall;
		}
		return Kind::Roof;
	}

	//kindの形に、1辺blockの積み木を組み立てる。パーツのまん中が回る中心になる
	void CastlePieces::Build(Piece& piece, Kind kind, float block)
	{
		using namespace RubbleConfig;
		for (Part& part : piece.parts)
		{
			part.isUsed = false;
		}
		//積み木はタイルと同じ色をばらばらに選ぶ
		const auto useBlock = [&](size_t index, const Vector3& offset, const Vector3& size)
		{
			Part& part = piece.parts[index];
			const FloorConfig::TileTexture& texture = Tsumiki::PickTileTexture(random_);
			Tsumiki::ApplyTileTexture(*part.model, texture);
			part.tint = texture.tint;
			part.offset = offset;
			part.size = size;
			part.isUsed = true;
		};
		const auto useRoof = [&](const Vector3& bottom, float width, float height)
		{
			Part& part = piece.parts[kRoofIndex];
			part.offset = bottom;
			part.size = { width * kRoofModelSize.x / kRoofModelSize.z, height, width };
			part.tint = { 1.0f, 1.0f, 1.0f, 1.0f };
			part.isUsed = true;
		};

		const Vector3 cube = { block, block, block };
		if (kind == Kind::Tower)
		{
			//積み木3段のまん中を中心にして、上に三角の屋根と旗の棒と旗
			for (size_t i = 0; i < 3; ++i)
			{
				useBlock(i, { 0.0f, (static_cast<float>(i) - 1.0f) * block, 0.0f }, cube);
			}
			const float roofBottom = block * 1.5f;
			const float roofHeight = block * kRoofHeightRate;
			useRoof({ 0.0f, roofBottom, 0.0f }, block * kRoofWidthRate, roofHeight);
			const float apex = roofBottom + roofHeight;
			const float pole = block * kPoleHeightRate;
			const float poleWidth = block * kPoleWidthRate;
			useBlock(3, { 0.0f, apex + pole * 0.5f - block * 0.1f, 0.0f }, { poleWidth, pole, poleWidth });
			const Vector3 flag = kFlagRate * block;
			useBlock(4, { (flag.x + poleWidth) * 0.5f, apex + pole - block * 0.1f - flag.y * 0.5f, 0.0f }, flag);
			return;
		}
		if (kind == Kind::Wall)
		{
			//横に3つ並べた積み木の上の両はしに凸
			for (size_t i = 0; i < 3; ++i)
			{
				useBlock(i, { (static_cast<float>(i) - 1.0f) * block, 0.0f, 0.0f }, cube);
			}
			const Vector3 crenel = cube * 0.6f;
			useBlock(3, { -block, block * 0.8f, 0.0f }, crenel);
			useBlock(4, { block, block * 0.8f, 0.0f }, crenel);
			return;
		}
		//屋根だけは大きくして、まん中を中心にする
		const float roofHeight = block * kBigRoofRate * kRoofHeightRate;
		useRoof({ 0.0f, -roofHeight * 0.5f, 0.0f }, block * kBigRoofRate * kRoofWidthRate, roofHeight);
	}

	//パーツの回転とまん中から、使う積み木と屋根を置く
	void CastlePieces::PlacePiece(Piece& piece)
	{
		using namespace RubbleConfig;
		for (Part& part : piece.parts)
		{
			if (!part.isUsed)
			{
				continue;
			}
			part.model->SetColor(part.tint);
			const Vector3 at = piece.position + Turn(part.offset, piece.rotate);
			if (!part.isRoof)
			{
				Tsumiki::Place(*part.model, at, part.size, piece.rotate);
				part.model->TransferMatrix();
				continue;
			}
			//三角の屋根のモデルは原点が底より下にあるので、底がatに来るように原点をずらす
			const Vector3 scale = { part.size.x / kRoofModelSize.x, part.size.y / kRoofModelSize.y, part.size.z / kRoofModelSize.z };
			part.model->SetScale(scale);
			part.model->SetRotate(piece.rotate);
			part.model->SetTranslate(at - Turn({ 0.0f, kRoofModelBottom * scale.y, 0.0f }, piece.rotate));
			part.model->TransferMatrix();
		}
	}

	//空いているパーツを、床の高さのpointの真上の高い所から、ゆっくり回しながら重そうに降らせる
	void CastlePieces::Drop(Kind kind, const Vector3& point, float delay, float floorHeight)
	{
		using namespace RubbleConfig;
		for (Piece& piece : pieces_)
		{
			if (piece.isAlive)
			{
				continue;
			}
			Build(piece, kind, kPieceBlock);
			piece.position = point + Vector3{ 0.0f, kDropHeight + kPieceBlock * 2.0f, 0.0f };
			piece.velocity = { 0.0f, -kPieceDropSpeed, 0.0f };
			piece.rotate = { Random(-20.0f, 20.0f), Random(0.0f, 360.0f), Random(-20.0f, 20.0f) };
			piece.spin = { Random(-kPieceSpin, kPieceSpin), Random(-kPieceSpin, kPieceSpin) * 0.5f, Random(-kPieceSpin, kPieceSpin) };
			piece.floorHeight = floorHeight;
			piece.delay = delay;
			piece.age = 0.0f;
			piece.isAlive = true;
			PlacePiece(piece);
			return;
		}
	}

	//重力で落とし、床の下まで落ちたら消す
	bool CastlePieces::UpdatePiece(Piece& piece, float deltaTime)
	{
		using namespace RubbleConfig;
		if (piece.delay > 0.0f)
		{
			piece.delay -= deltaTime;
			return true;
		}
		piece.age += deltaTime;
		piece.rotate += piece.spin * deltaTime;
		piece.velocity.y -= kPieceGravity * deltaTime;
		piece.position += piece.velocity * deltaTime;
		if (piece.age >= kRockLife || piece.position.y < piece.floorHeight - kFallBelow)
		{
			return false;
		}
		PlacePiece(piece);
		return true;
	}

	//降らせているパーツを落とす
	void CastlePieces::Update(float deltaTime)
	{
		for (Piece& piece : pieces_)
		{
			if (piece.isAlive)
			{
				piece.isAlive = UpdatePiece(piece, deltaTime);
			}
		}
	}

	//降り始めたパーツだけ描く
	void CastlePieces::Draw()
	{
		for (Piece& piece : pieces_)
		{
			if (!piece.isAlive || piece.delay > 0.0f)
			{
				continue;
			}
			for (Part& part : piece.parts)
			{
				if (part.isUsed)
				{
					part.model->Draw();
				}
			}
		}
	}
}
