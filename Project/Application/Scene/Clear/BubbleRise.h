#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//リザルトで2位か3位に入ったときに、画面の下から虹色のシャボン玉をふわ～っとのぼらせ、ゆらゆらゆれながら、ところどころでぱちんと割る
	//動きは画面のピクセルで計算して、カメラの前のランキングの粒と同じ遠さに板を置く
	class BubbleRise
	{
	public:
		BubbleRise() = default;
		~BubbleRise() = default;

		//板のモデルを持つのでコピーとムーブを禁止する
		BubbleRise(const BubbleRise&) = delete;
		BubbleRise& operator=(const BubbleRise&) = delete;
		BubbleRise(BubbleRise&&) = delete;
		BubbleRise& operator=(BubbleRise&&) = delete;

		void Initialize(); //シャボン玉の板を作って、何も出ていない状態にする
		void Start(); //のぼらせ始める
		//出すのを進めてシャボン玉を動かし、カメラcameraの前に置く
		void Update(float deltaTime, const RyoEngine::Camera& camera);
		void Draw(); //出ているシャボン玉を描く

	private:
		//シャボン玉の1つ
		struct Bubble
		{
			RyoEngine::Vector2 position{}; //ゆれる前の画面の位置
			float rise = 0.0f; //1秒にのぼる画面のピクセル
			float size = 0.0f; //大きさのピクセル
			float swaySpeed = 0.0f; //左右にゆれる速さ
			float phase = 0.0f; //ゆれと虹色のずれ
			float life = 0.0f; //割れ始めるまでの秒数
			float age = 0.0f; //出てからの秒数
			float popAge = -1.0f; //割れ始めてからの秒数で、マイナスならまだ
			bool isAlive = false; //出ているか
		};

		void Spawn(); //空いている所に1つ、画面の下のどこかから出す

		std::vector<Bubble> bubbles_; //シャボン玉
		std::vector<std::unique_ptr<RyoEngine::Model>> models_; //シャボン玉ごとの板
		std::mt19937 random_{ std::random_device{}() };
		float timer_ = -1.0f; //出し始めてからの秒数で、マイナスならまだ
		float spawnCarry_ = 0.0f; //まだ出していない、たまったシャボン玉の数
		size_t next_ = 0; //次に使うシャボン玉
	};
}
