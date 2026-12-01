#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include <random>
#include "../../Config/ShowcaseFxConfig.h"

namespace App
{
	//ボスがお城に当たって爆発したときに、カラフルな積み木がドカッと外へ飛び散って落ちていく
	class CastleDebris
	{
	public:
		CastleDebris() = default;
		~CastleDebris() = default;

		//モデルを持つのでコピーを禁止する
		CastleDebris(const CastleDebris&) = delete;
		CastleDebris& operator=(const CastleDebris&) = delete;
		CastleDebris(CastleDebris&&) = delete;
		CastleDebris& operator=(CastleDebris&&) = delete;

		void Initialize(); //積み木のモデルを作ってカラフルな画像をつける
		//お城のまん中と高さから積み木を飛び散らせる
		void Burst(const RyoEngine::Vector3& center, float height);
		void Update(float deltaTime); //飛ばして回して落とす
		void Draw();

	private:
		//積み木1つ
		struct Block
		{
			//モデルを持つのでコピーを禁止する
			Block() = default;
			~Block() = default;
			Block(const Block&) = delete;
			Block& operator=(const Block&) = delete;
			Block(Block&&) = delete;
			Block& operator=(Block&&) = delete;

			std::unique_ptr<RyoEngine::Model> model;
			RyoEngine::Vector3 position{};
			RyoEngine::Vector3 velocity{};
			RyoEngine::Vector3 rotate{}; //度
			RyoEngine::Vector3 spin{}; //1秒に回る度
			float size = 1.0f; //1辺
		};

		std::array<Block, ShowcaseFxConfig::kDebrisCount> blocks_;
		std::mt19937 random_{ 11u };
		float timer_ = -1.0f; //飛び散ってからの秒数で、マイナスは出ていない
	};
}
