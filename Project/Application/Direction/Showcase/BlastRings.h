#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>

namespace App
{
	//カキーンの金の輪と、爆発の虹の輪を外へ広げて消す
	class BlastRings
	{
	public:
		BlastRings() = default;
		~BlastRings() = default;

		//モデルを持つのでコピーを禁止する
		BlastRings(const BlastRings&) = delete;
		BlastRings& operator=(const BlastRings&) = delete;
		BlastRings(BlastRings&&) = delete;
		BlastRings& operator=(BlastRings&&) = delete;

		void Initialize(); //使い回す輪の板を作る
		//centerから1辺sizeまで広がる虹の輪を出す
		void SpawnRainbow(const RyoEngine::Vector3& center, float size);
		//centerから1辺sizeまで広がるカキーンの金の輪を出す
		void SpawnGold(const RyoEngine::Vector3& center, float size);
		void Update(float deltaTime); //広げて薄くする
		void Draw();

	private:
		//輪1つ
		struct Ring
		{
			//モデルを持つのでコピーを禁止して、並べるためにムーブだけ許す
			Ring() = default;
			~Ring() = default;
			Ring(const Ring&) = delete;
			Ring& operator=(const Ring&) = delete;
			Ring(Ring&&) = default;
			Ring& operator=(Ring&&) = default;

			std::unique_ptr<RyoEngine::Model> board;
			RyoEngine::Vector3 center{};
			float size = 0.0f; //板の1辺
			float time = 0.0f; //広がりきるまでの秒数
			float thickness = 0.0f; //輪の太さ
			float age = -1.0f; //出てからの秒数で、マイナスは使っていない
		};

		//空いている輪を使って出す
		void Spawn(const RyoEngine::Vector3& center, float size, float time, float thickness, float gold);

		std::vector<Ring> rings_;
		size_t next_ = 0; //次に使う輪
	};
}
