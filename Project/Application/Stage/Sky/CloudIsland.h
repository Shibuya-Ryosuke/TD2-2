#pragma once
#include <RyoEngine.h>
#include <memory>
#include <span>
#include <vector>
#include "../../Config/SkyConfig.h"

namespace App
{
	//タイトルとクリアで足元に並べる、ふわふわの雲の島
	class CloudIsland
	{
	public:
		CloudIsland() = default;
		~CloudIsland() = default;

		//モデルを持つのでコピーを禁止する
		CloudIsland(const CloudIsland&) = delete;
		CloudIsland& operator=(const CloudIsland&) = delete;
		CloudIsland(CloudIsland&&) = delete;
		CloudIsland& operator=(CloudIsland&&) = delete;

		//雲のいちばん上の面を置き方の位置に合わせて、shaderで並べる
		void Initialize(std::span<const SkyConfig::IslandCloud> clouds, const char* shader = SkyConfig::kCloudShader);
		//centerのまわりの半径radiusの雲をけずって穴をあけ、0で穴をふさぐ
		void SetHole(const RyoEngine::Vector3& center, float radius);
		//雲を1つずつずらしてふわふわさせる
		void Update(float deltaTime);
		void Draw();

	private:
		//雲1つ
		struct Cloud
		{
			//モデルを持つのでコピーを禁止して、並べるためにムーブだけ許す
			Cloud() = default;
			~Cloud() = default;
			Cloud(const Cloud&) = delete;
			Cloud& operator=(const Cloud&) = delete;
			Cloud(Cloud&&) = default;
			Cloud& operator=(Cloud&&) = default;

			std::unique_ptr<RyoEngine::Model> model;
			SkyConfig::IslandCloud spot{};
		};

		void Place(Cloud& cloud) const; //今のふわふわで行列を確定する

		std::vector<Cloud> clouds_;
		float time_ = 0.0f; //ふわふわの時間
	};
}
