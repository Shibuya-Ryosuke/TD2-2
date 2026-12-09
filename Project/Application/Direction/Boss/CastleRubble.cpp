#include "CastleRubble.h"
#include "../../Camera/StageCamera.h"
#include "../../Stage/Floor/Floor.h"
#include "../../Config/RubbleConfig.h"
#include "../../Config/FloorConfig.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//大きいかたまりと小さいかけらの積み木を作る
	void CastleRubble::Initialize()
	{
		using namespace RubbleConfig;
		bigs_.clear();
		bigs_.resize(static_cast<size_t>(kBigCount));
		for (Rock& big : bigs_)
		{
			big.model = Tsumiki::Create();
			big.model->SetCastShadow(false);
		}
		chips_.clear();
		chips_.resize(static_cast<size_t>(kChipCount));
		for (Rock& chip : chips_)
		{
			chip.model = Tsumiki::Create();
			chip.model->SetCastShadow(false);
		}
		pieces_.Initialize();
		Reset();
	}

	//出ているものを全部消す
	void CastleRubble::Reset()
	{
		for (Rock& big : bigs_)
		{
			big.isAlive = false;
		}
		for (Rock& chip : chips_)
		{
			chip.isAlive = false;
		}
		pieces_.Reset();
	}

	//lowからhighのばらばらな値
	float CastleRubble::Random(float low, float high)
	{
		std::uniform_real_distribution<float> range(low, high);
		return range(random_);
	}

	//床の4つのふちのうち、カメラから見て奥にあって、ふちの外のなだれる所のまん中が画面の中に映っているものを集める
	//映っている奥のふちがなければ、奥のふちを全部使う。手前のふちは使わないので、なだれはいつもステージの奥に降る
	std::vector<CastleRubble::Edge> CastleRubble::FindEdges(const StageCamera& camera, const Floor& floor) const
	{
		using namespace RubbleConfig;
		const Vector3 first = floor.GetCellCenter({ 0, 0 });
		const Vector3 last = floor.GetCellCenter({ floor.GetWidth() - 1, floor.GetDepth() - 1 });
		const float minX = first.x - floor.GetTileSizeX() * 0.5f;
		const float maxX = last.x + floor.GetTileSizeX() * 0.5f;
		const float minZ = first.z - floor.GetTileSizeZ() * 0.5f;
		const float maxZ = last.z + floor.GetTileSizeZ() * 0.5f;
		const float y = floor.GetHeight();
		const std::vector<Edge> all =
		{
			{ { minX, y, minZ }, { 0.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 0.0f }, maxZ - minZ },
			{ { maxX, y, minZ }, { 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f }, maxZ - minZ },
			{ { minX, y, minZ }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, maxX - minX },
			{ { minX, y, maxZ }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, maxX - minX },
		};

		//正しょう影のカメラなので、カメラの右と上へ測った長さがそのまま画面の位置になる
		const Vector3 eye = camera.GetViewPosition();
		const Vector3 forward = Normalize(camera.GetViewForward());
		const Vector3 right = Normalize(Cross({ 0.0f, 1.0f, 0.0f }, forward));
		const Vector3 up = Cross(forward, right);
		const float halfHeight = camera.GetOrthoSize() * kScreenMargin;
		const float halfWidth = camera.GetOrthoSize() * camera.GetAspectRatio() * kScreenMargin;
		const Vector3 flatForward = Normalize(Vector3{ forward.x, 0.0f, forward.z });
		std::vector<Edge> farEdges;
		for (const Edge& edge : all)
		{
			if (Dot(edge.outward, flatForward) > kFarEdgeDot)
			{
				farEdges.push_back(edge);
			}
		}
		if (farEdges.empty())
		{
			farEdges = all;
		}
		std::vector<Edge> edges;
		for (const Edge& edge : farEdges)
		{
			const Vector3 middle = edge.start + edge.along * (edge.length * 0.5f) + edge.outward * ((kOutMin + kOutMax) * 0.5f);
			const float side = Dot(middle - eye, right);
			const float height = Dot(middle - eye, up);
			if (std::abs(side) < halfWidth && std::abs(height) < halfHeight)
			{
				edges.push_back(edge);
			}
		}
		if (edges.empty())
		{
			return farEdges;
		}
		return edges;
	}

	//怒りの強さで積み木とお城のパーツの数を決めて、映っている奥のふちから1つをばらばらに選んでなだれを起こす
	void CastleRubble::Burst(const StageCamera& camera, const Floor& floor, float level)
	{
		using namespace RubbleConfig;
		level_ = std::clamp(level, 0.0f, 1.0f);
		floorHeight_ = floor.GetHeight();
		const auto count = [this](int32_t low, int32_t high)
		{
			return low + static_cast<int32_t>(std::round(static_cast<float>(high - low) * level_));
		};
		const std::vector<Edge> edges = FindEdges(camera, floor);
		std::uniform_int_distribution<size_t> pick(0, edges.size() - 1);
		Slide(edges[pick(random_)], count(kBigsMin, kBigsMax), count(kChipsMin, kChipsMax), count(kPiecesMin, kPiecesMax));
	}

	//ふちの片方のはしからもう片方へ流れるように、ふちに沿ってずらした時間で大きいかたまりと小さいかけらを降らせる
	void CastleRubble::Slide(const Edge& edge, int32_t bigs, int32_t chips, int32_t pieces)
	{
		using namespace RubbleConfig;
		const bool isReverse = Random(0.0f, 1.0f) < 0.5f;
		const auto delayAt = [&](float along)
		{
			float sweep = along;
			if (isReverse)
			{
				sweep = 1.0f - along;
			}
			return std::max(kSweepTime * sweep + Random(-kSweepJitter, kSweepJitter), 0.0f);
		};
		for (int32_t i = 0; i < bigs; ++i)
		{
			const float along = (static_cast<float>(i) + Random(0.2f, 0.8f)) / static_cast<float>(bigs);
			const Vector3 point = edge.start + edge.along * (edge.length * along) + edge.outward * Random(kOutMin, kOutMax);
			Drop(bigs_, point, Random(kBigSizeMin, kBigSizeMax), delayAt(along));
		}
		for (int32_t i = 0; i < chips; ++i)
		{
			const float along = Random(0.0f, 1.0f);
			const Vector3 point = edge.start + edge.along * (edge.length * along) + edge.outward * Random(kOutMin, kOutMax);
			Drop(chips_, point, Random(kChipSizeMin, kChipSizeMax), delayAt(along));
		}
		//お城のパーツも、ふちに沿ってずらして降らせる
		for (int32_t i = 0; i < pieces; ++i)
		{
			const float along = (static_cast<float>(i) + Random(0.2f, 0.8f)) / static_cast<float>(pieces);
			const Vector3 point = edge.start + edge.along * (edge.length * along) + edge.outward * Random(kOutMin, kOutMax);
			pieces_.Drop(pieces_.PickKind(), point, delayAt(along), floorHeight_);
		}
	}

	//空いている積み木を、床の高さのpointの真上の高い所から、回しながら降らせる
	void CastleRubble::Drop(std::vector<Rock>& rocks, const Vector3& point, float size, float delay)
	{
		using namespace RubbleConfig;
		for (Rock& rock : rocks)
		{
			if (rock.isAlive)
			{
				continue;
			}
			rock.position = point + Vector3{ 0.0f, kDropHeight + size * 0.5f, 0.0f };
			rock.velocity = { 0.0f, -kDropSpeed, 0.0f };
			rock.rotate = { Random(0.0f, 360.0f), Random(0.0f, 360.0f), Random(0.0f, 360.0f) };
			rock.spin = { Random(-kSpinSpeed, kSpinSpeed), Random(-kSpinSpeed, kSpinSpeed), Random(-kSpinSpeed, kSpinSpeed) };
			rock.size = size;
			rock.delay = delay;
			rock.age = 0.0f;
			rock.isAlive = true;
			Tsumiki::ApplyTileTexture(*rock.model, Tsumiki::PickTileTexture(random_));
			//まだ一度も置いていないと、モデルの元の位置のステージのまん中に描かれてしまうので、すぐ置く
			Tsumiki::Place(*rock.model, rock.position, { size, size, size }, rock.rotate);
			rock.model->TransferMatrix();
			return;
		}
	}

	//降り始める時間を待ってから重力で回しながら落とし、床の下まで落ちたら小さくして消す
	bool CastleRubble::UpdateRock(Rock& rock, float deltaTime)
	{
		using namespace RubbleConfig;
		//待ち終わったフレームは置きなおさずに描かれるので、そのまま落とし始めて置く
		if (rock.delay > 0.0f)
		{
			rock.delay -= deltaTime;
			if (rock.delay > 0.0f)
			{
				return true;
			}
		}
		rock.age += deltaTime;
		rock.velocity.y -= kGravity * deltaTime;
		rock.position += rock.velocity * deltaTime;
		rock.rotate += rock.spin * deltaTime;
		if (rock.age >= kRockLife || rock.position.y < floorHeight_ - kFallBelow)
		{
			return false;
		}
		const float shrink = std::clamp((floorHeight_ - kShrinkBelow - rock.position.y) / (kFallBelow - kShrinkBelow), 0.0f, 1.0f);
		const float size = rock.size * (1.0f - shrink);
		Tsumiki::Place(*rock.model, rock.position, { size, size, size }, rock.rotate);
		rock.model->TransferMatrix();
		return true;
	}

	//降らせている積み木を落とす
	void CastleRubble::Update(float deltaTime)
	{
		for (Rock& big : bigs_)
		{
			if (big.isAlive)
			{
				big.isAlive = UpdateRock(big, deltaTime);
			}
		}
		for (Rock& chip : chips_)
		{
			if (chip.isAlive)
			{
				chip.isAlive = UpdateRock(chip, deltaTime);
			}
		}
		pieces_.Update(deltaTime);
	}

	//降り始めた積み木だけ描く
	void CastleRubble::Draw()
	{
		for (Rock& big : bigs_)
		{
			if (big.isAlive && big.delay <= 0.0f)
			{
				big.model->Draw();
			}
		}
		for (Rock& chip : chips_)
		{
			if (chip.isAlive && chip.delay <= 0.0f)
			{
				chip.model->Draw();
			}
		}
		pieces_.Draw();
	}
}
