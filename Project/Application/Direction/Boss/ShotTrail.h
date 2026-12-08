#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//飛んでいるミサイルと槍の後ろに、キラキラと星を少しずつ置いて光の尾にする
	class ShotTrail
	{
	public:
		ShotTrail() = default;
		~ShotTrail() = default;

		//モデルを持つのでコピーとムーブを禁止する
		ShotTrail(const ShotTrail&) = delete;
		ShotTrail& operator=(const ShotTrail&) = delete;
		ShotTrail(ShotTrail&&) = delete;
		ShotTrail& operator=(ShotTrail&&) = delete;

		void Initialize(); //光の粒の板を作る
		//出ている光の粒を動かし、このフレームで新しい粒を置くかを決める
		void Advance(float deltaTime);
		//positionを飛んでいる弾の後ろに、色colorの光の粒を置く。置くフレームでなければ何もしない
		void Emit(const RyoEngine::Vector3& position, const RyoEngine::Vector4& color);
		void Clear(); //光の粒をすぐに消す
		void Draw();

	private:
		//光の粒の1つ
		struct Spark
		{
			RyoEngine::Vector3 position{}; //まん中のワールドの位置
			RyoEngine::Vector4 color{}; //色
			float age = 0.0f; //置いてからの秒数
			float size = 1.0f; //大きさ
			float spin = 0.0f; //回る向きと速さの倍率
			float shape = 2.0f; //シェーダーの形で、0が星、2がキラキラ
			bool isAlive = false; //出ているか
		};

		void PlaceSpark(size_t index); //光の粒の板を置く

		std::vector<Spark> sparks_; //光の粒
		std::vector<std::unique_ptr<RyoEngine::Model>> models_; //光の粒ごとの板
		std::mt19937 random_{ std::random_device{}() };
		float emitTimer_ = 0.0f; //次に粒を置くまでの秒数
		bool isEmitFrame_ = false; //このフレームで粒を置くか
		size_t next_ = 0; //次に使う光の粒
	};
}
