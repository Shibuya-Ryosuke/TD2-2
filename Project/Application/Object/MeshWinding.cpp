#include "MeshWinding.h"
#include <Graphics/3D/ModelManager.h>
#include <array>
#include <deque>
#include <map>
#include <utility>
#include <vector>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//同じ位置の頂点を1つの番号にまとめるためのキー
		using PositionKey = std::array<float, 3>;

		//辺の両はしの頂点の番号を小さい順にしたキー
		using EdgeKey = std::pair<uint32_t, uint32_t>;

		//三角形の並びの頂点位置から、ひっくり返す面に印をつける
		std::vector<bool> FindFlippedFaces(const std::vector<Vector3>& positions)
		{
			const size_t faceCount = positions.size() / 3;

			//UVの切れ目で分かれた頂点も同じ位置なら同じ番号にする
			std::map<PositionKey, uint32_t> ids;
			std::vector<uint32_t> welded(positions.size());
			for (size_t i = 0; i < positions.size(); ++i)
			{
				const PositionKey key = { positions[i].x, positions[i].y, positions[i].z };
				const auto inserted = ids.emplace(key, static_cast<uint32_t>(ids.size()));
				welded[i] = inserted.first->second;
			}

			//辺ごとに、その辺を持つ面の角の番号を集める
			std::map<EdgeKey, std::vector<size_t>> edges;
			const auto edgeKey = [](uint32_t a, uint32_t b)
			{
				if (a < b)
				{
					return EdgeKey{ a, b };
				}
				return EdgeKey{ b, a };
			};
			for (size_t corner = 0; corner < faceCount * 3; ++corner)
			{
				const size_t next = corner - corner % 3 + (corner % 3 + 1) % 3;
				edges[edgeKey(welded[corner], welded[next])].push_back(corner);
			}

			std::vector<bool> flipped(faceCount, false);
			std::vector<bool> visited(faceCount, false);
			for (size_t seed = 0; seed < faceCount; ++seed)
			{
				if (visited[seed])
				{
					continue;
				}

				//2枚だけで共有する辺をたどって、となりの面を同じ回り方にそろえる
				visited[seed] = true;
				std::vector<size_t> component = { seed };
				std::deque<size_t> queue = { seed };
				while (!queue.empty())
				{
					const size_t face = queue.front();
					queue.pop_front();
					for (size_t k = 0; k < 3; ++k)
					{
						uint32_t from = welded[face * 3 + k];
						uint32_t to = welded[face * 3 + (k + 1) % 3];
						if (flipped[face])
						{
							std::swap(from, to);
						}
						const std::vector<size_t>& corners = edges[edgeKey(from, to)];
						if (corners.size() != 2)
						{
							continue;
						}
						for (const size_t corner : corners)
						{
							const size_t other = corner / 3;
							if (visited[other])
							{
								continue;
							}
							//となりも同じ向きに辺を通っていたら回り方が逆なのでひっくり返す
							const size_t next = other * 3 + (corner % 3 + 1) % 3;
							flipped[other] = welded[corner] == from && welded[next] == to;
							visited[other] = true;
							component.push_back(other);
							queue.push_back(other);
						}
					}
				}

				//そろえた面が囲む符号付き体積がマイナスなら内向きなので全部ひっくり返す
				Vector3 center{};
				for (const size_t face : component)
				{
					for (size_t k = 0; k < 3; ++k)
					{
						center = center + positions[face * 3 + k];
					}
				}
				center = center * (1.0f / static_cast<float>(component.size() * 3));
				float volume = 0.0f;
				for (const size_t face : component)
				{
					const Vector3 a = positions[face * 3] - center;
					Vector3 b = positions[face * 3 + 1] - center;
					Vector3 c = positions[face * 3 + 2] - center;
					if (flipped[face])
					{
						std::swap(b, c);
					}
					volume += Dot(a, Cross(b, c));
				}
				if (volume < -0.00001f)
				{
					for (const size_t face : component)
					{
						flipped[face] = !flipped[face];
					}
				}
			}
			return flipped;
		}

		//1つのメッシュの頂点バッファで、印のついた面の回り方と法線を反転する
		template <typename Vertex>
		void FlipFaces(Vertex* vertices, const std::vector<bool>& flipped)
		{
			for (size_t face = 0; face < flipped.size(); ++face)
			{
				if (!flipped[face])
				{
					continue;
				}
				std::swap(vertices[face * 3 + 1], vertices[face * 3 + 2]);
				for (size_t k = 0; k < 3; ++k)
				{
					vertices[face * 3 + k].normal = vertices[face * 3 + k].normal * -1.0f;
				}
			}
		}

		//アップロードヒープのバッファを開く
		template <typename Vertex>
		Vertex* MapVertices(ID3D12Resource* resource, uint32_t vertexCount)
		{
			const D3D12_RANGE readRange = { 0, static_cast<SIZE_T>(vertexCount) * sizeof(Vertex) };
			void* mapped = nullptr;
			if (FAILED(resource->Map(0, &readRange, &mapped)))
			{
				return nullptr;
			}
			return static_cast<Vertex*>(mapped);
		}

		//書いたときだけ書いた範囲を伝えて閉じる
		template <typename Vertex>
		void UnmapVertices(ID3D12Resource* resource, uint32_t vertexCount, bool isWritten)
		{
			D3D12_RANGE writtenRange{};
			if (isWritten)
			{
				writtenRange = { 0, static_cast<SIZE_T>(vertexCount) * sizeof(Vertex) };
			}
			resource->Unmap(0, &writtenRange);
		}

		//1つのメッシュを調べて、内向きの面があれば描く頂点とスキニングの元の頂点の両方を直す
		void CorrectMesh(const ModelManager::MeshAsset& mesh)
		{
			if (!mesh.vertexResource || mesh.vertexCount == 0 || mesh.vertexCount % 3 != 0
				|| mesh.vertexBufferView.StrideInBytes != sizeof(VertexData))
			{
				return;
			}
			VertexData* vertices = MapVertices<VertexData>(mesh.vertexResource.Get(), mesh.vertexCount);
			if (vertices == nullptr)
			{
				Logger::LogWarning("[MeshWinding] 頂点バッファを開けなかったので面の向きは直しません\n");
				return;
			}
			SkinVertexData* skinVertices = nullptr;
			if (mesh.isSkinned && mesh.skinVertexResource)
			{
				skinVertices = MapVertices<SkinVertexData>(mesh.skinVertexResource.Get(), mesh.vertexCount);
				if (skinVertices == nullptr)
				{
					Logger::LogWarning("[MeshWinding] スキニングの頂点バッファを開けなかったので面の向きは直しません\n");
					UnmapVertices<VertexData>(mesh.vertexResource.Get(), mesh.vertexCount, false);
					return;
				}
			}

			//ボーンつきのメッシュは、スキニング前のファイルのままの位置で同じ頂点を見分ける
			std::vector<Vector3> positions(mesh.vertexCount);
			for (uint32_t i = 0; i < mesh.vertexCount; ++i)
			{
				Vector4 position = vertices[i].position;
				if (skinVertices != nullptr)
				{
					position = skinVertices[i].position;
				}
				positions[i] = { position.x, position.y, position.z };
			}
			const std::vector<bool> flipped = FindFlippedFaces(positions);

			bool isWritten = false;
			for (const bool flip : flipped)
			{
				isWritten = isWritten || flip;
			}
			if (isWritten)
			{
				FlipFaces(vertices, flipped);
				if (skinVertices != nullptr)
				{
					FlipFaces(skinVertices, flipped);
				}
			}
			if (skinVertices != nullptr)
			{
				UnmapVertices<SkinVertexData>(mesh.skinVertexResource.Get(), mesh.vertexCount, isWritten);
			}
			UnmapVertices<VertexData>(mesh.vertexResource.Get(), mesh.vertexCount, isWritten);
		}
	}

	//プレイヤーの腕と袖とボスの手は面が内向き、髪の下のふたは一部だけ内向きなので、裏の面だけが描かれて透けて見えていた
	void MeshWinding::Correct(const Model& model)
	{
		const ModelManager::ModelAsset* asset = ModelManager::GetAsset(model.GetModelIndex());
		if (asset == nullptr)
		{
			return;
		}
		for (const ModelManager::MeshAsset& mesh : asset->meshes)
		{
			CorrectMesh(mesh);
		}
	}
}
