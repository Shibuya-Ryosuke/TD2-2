#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//リザルトで1位を更新したときに、画面の下からたくさんのハートをぶわーっと噴き上げ、ふわふわゆれながら画面の下まで落としきって消す
	//動きは画面のピクセルで計算して、カメラの前のランキングの粒と同じ遠さに板を置く
	class HeartFountain
	{
	public:
		HeartFountain() = default;
		~HeartFountain() = default;

		//板のモデルを持つのでコピーとムーブを禁止する
		HeartFountain(const HeartFountain&) = delete;
		HeartFountain& operator=(const HeartFountain&) = delete;
		HeartFountain(HeartFountain&&) = delete;
		HeartFountain& operator=(HeartFountain&&) = delete;

		void Initialize(); //ハートの板を作って、何も出ていない状態にする
		void Start(); //噴き上げ始める
		//噴き上げを進めてハートを動かし、カメラcameraの前に置く
		void Update(float deltaTime, const RyoEngine::Camera& camera);
		void Draw(); //出ているハートを描く

	private:
		//ハートの1つ
		struct Heart
		{
			RyoEngine::Vector2 position{}; //画面の位置
			RyoEngine::Vector2 velocity{}; //1秒に動く画面のピクセル
			RyoEngine::Vector4 color{}; //色
			float size = 0.0f; //大きさのピクセル
			float swayPhase = 0.0f; //左右にゆれるずれ
			float age = 0.0f; //出てからの秒数
			bool isAlive = false; //出ているか
		};

		void Spawn(); //空いている所に1つ、画面の下のどこかから上へ飛ばす

		std::vector<Heart> hearts_; //ハート
		std::vector<std::unique_ptr<RyoEngine::Model>> models_; //ハートごとの板
		std::mt19937 random_{ std::random_device{}() };
		float timer_ = -1.0f; //噴き上げ始めてからの秒数で、マイナスならまだ
		float spawnCarry_ = 0.0f; //まだ出していない、たまったハートの数
		size_t next_ = 0; //次に使うハート
	};
}
