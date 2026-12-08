#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include <memory>
#include <random>

namespace App
{
	//ハンマーが足場に当たった瞬間に、ほんとに小さい木のかけらをパキッと飛ばし、床でコツンとはねさせて小さくして消す
	class HammerChips
	{
	public:
		HammerChips() = default;
		~HammerChips() = default;

		//モデルを持つのでコピーとムーブを禁止する
		HammerChips(const HammerChips&) = delete;
		HammerChips& operator=(const HammerChips&) = delete;
		HammerChips(HammerChips&&) = delete;
		HammerChips& operator=(HammerChips&&) = delete;

		void Initialize(); //かけらの積み木を作る
		//足場の上の面のまん中topから、fromの立っている所から遠ざかる向きを中心に飛ばす
		void Burst(const RyoEngine::Vector3& top, const RyoEngine::Vector3& from);
		void Update(float deltaTime); //飛ばして回し、床ではねさせて小さくして消す
		void Draw();

	private:
		static constexpr size_t kPoolSize = 28; //使い回すかけらの数

		//かけらの1つ
		struct Chip
		{
			std::unique_ptr<RyoEngine::Model> model; //積み木
			RyoEngine::Vector3 position{}; //まん中の位置
			RyoEngine::Vector3 velocity{}; //1秒に進む量
			RyoEngine::Vector3 rotate{}; //回す度
			RyoEngine::Vector3 spin{}; //1秒に回る度
			RyoEngine::Vector3 size{}; //縦横高さの長さ
			float floorY = 0.0f; //はねる床の高さ
			float age = 0.0f; //飛んでからの秒数
			bool isBounced = false; //床で1回はねたか
			bool isAlive = false; //出ているか
		};

		void Place(Chip& chip) const; //かけらを今の大きさで置く

		std::array<Chip, kPoolSize> chips_; //かけら
		std::mt19937 random_{ std::random_device{}() };
		size_t next_ = 0; //次に使うかけら
	};
}
