#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//へとへとのボスの頭から、汗のしずくをぽたぽた横へ飛ばして、放物線で落としながら消す
	class SweatDrops
	{
	public:
		SweatDrops() = default;
		~SweatDrops() = default;

		//モデルを持つのでコピーとムーブを禁止する
		SweatDrops(const SweatDrops&) = delete;
		SweatDrops& operator=(const SweatDrops&) = delete;
		SweatDrops(SweatDrops&&) = delete;
		SweatDrops& operator=(SweatDrops&&) = delete;

		void Initialize(); //しずくの板を作る
		void Burst(const RyoEngine::Vector3& head, int32_t count); //headからcount個のしずくをばらばらの横向きへ飛ばす
		void Update(float deltaTime); //しずくを重力で落として、進む向きへ向ける
		void Draw();
		void Clear(); //しずくをすぐに消す

	private:
		//しずくの1つ
		struct Drop
		{
			RyoEngine::Vector3 position{}; //まん中のワールドの位置
			RyoEngine::Vector3 velocity{}; //1秒に進む量
			float size = 0.0f; //板の大きさ
			float age = 0.0f; //飛び出してからの秒数
			bool isAlive = false; //出ているか
		};

		void PlaceDrop(size_t index); //しずくの板を、画面の上で進む向きへ丸い方を向けて置く

		std::vector<Drop> drops_; //しずく
		std::vector<std::unique_ptr<RyoEngine::Model>> models_; //しずくごとの板
		std::mt19937 random_{ std::random_device{}() };
		size_t next_ = 0; //次に使うしずく
	};
}
