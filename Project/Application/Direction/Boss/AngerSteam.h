#pragma once
#include <RyoEngine.h>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//ボスの怒りの見た目の強さをなめらかに変えて、体のまわりのいろんな所から湯気を湧かせて上へのぼらせ、段階が上がったらプンプンといっせいに吹き出す
	class AngerSteam
	{
	public:
		AngerSteam() = default;
		~AngerSteam() = default;

		//モデルを持つのでコピーとムーブを禁止する
		AngerSteam(const AngerSteam&) = delete;
		AngerSteam& operator=(const AngerSteam&) = delete;
		AngerSteam(AngerSteam&&) = delete;
		AngerSteam& operator=(AngerSteam&&) = delete;

		void Initialize(); //湯気の板を作る
		//すぐに怒っていない見た目へ戻して、湯気も消す
		void Reset();
		//なりたい怒りの強さtargetへ近づけ、isRisenならプンプンを始め、feetのボスのまわりに湯気を湧かせて、isVisibleでないときは新しく湧かせない
		void Update(float target, bool isRisen, const RyoEngine::Vector3& feet, bool isVisible, float deltaTime);
		void Draw();

		float GetLevel() const { return level_; } //今の見た目の怒りの強さ
		float GetPuff() const; //プンプンの強さで、上がった瞬間に1で0へ減る

	private:
		//湯気の1つ
		struct Puff
		{
			//モデルを持つのでコピーを禁止する
			Puff() = default;
			~Puff() = default;
			Puff(const Puff&) = delete;
			Puff& operator=(const Puff&) = delete;
			Puff(Puff&&) = default;
			Puff& operator=(Puff&&) = default;

			std::unique_ptr<RyoEngine::Model> board; //カメラの方を向く板
			RyoEngine::Vector3 position{}; //まん中のワールドの位置
			RyoEngine::Vector3 velocity{}; //1秒に動く量
			float age = 0.0f; //湧いてからの秒数
			float life = 1.0f; //消えるまでの秒数
			float size = 1.0f; //大きさの倍率
			bool isAlive = false; //出ているか
		};

		void Spawn(const RyoEngine::Vector3& feet, float speedScale); //空いている湯気を1つ湧かせる
		void Advance(float deltaTime); //出ている湯気を動かして板を置く

		std::vector<Puff> puffs_; //湯気
		std::mt19937 random_{ std::random_device{}() };
		float level_ = 0.0f; //今の見た目の怒りの強さ
		float puffTimer_ = 0.0f; //プンプンの残りの秒数
		float spawnTimer_ = 0.0f; //次の湯気が湧くまでの数
		size_t nextPuff_ = 0; //次に使う湯気
	};
}
