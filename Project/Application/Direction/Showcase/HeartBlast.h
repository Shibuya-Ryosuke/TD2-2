#pragma once
#include <RyoEngine.h>
#include <memory>

namespace App
{
	//お城の所でドンと広がって、ごうごう燃えさかってから燃えつきて消える炎のハートの大爆発
	class HeartBlast
	{
	public:
		HeartBlast() = default;
		~HeartBlast() = default;

		//モデルを持つのでコピーを禁止する
		HeartBlast(const HeartBlast&) = delete;
		HeartBlast& operator=(const HeartBlast&) = delete;
		HeartBlast(HeartBlast&&) = delete;
		HeartBlast& operator=(HeartBlast&&) = delete;

		void Initialize(); //爆発の板を作る
		//centerで1辺sizeの爆発を始める
		void Start(const RyoEngine::Vector3& center, float size);
		void Update(float deltaTime); //広げて燃やして消す
		void Draw();

		//まだ見えているか
		bool IsActive() const { return timer_ >= 0.0f; }

	private:
		std::unique_ptr<RyoEngine::Model> board_{}; //カメラを向けた爆発の板
		RyoEngine::Vector3 center_{};
		float size_ = 0.0f; //いちばん大きいときの1辺
		float timer_ = -1.0f; //始まってからの秒数で、マイナスは出ていない
	};
}
