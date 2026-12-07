#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//つやつやのコーティングのかけらと火花。カキーンとパリーンで、白いうすい積み木と光る小さな積み木をはじけさせる
	class CoatChips
	{
	public:
		CoatChips() = default;
		~CoatChips() = default;

		//積み木のモデルを持つのでコピーとムーブを禁止する
		CoatChips(const CoatChips&) = delete;
		CoatChips& operator=(const CoatChips&) = delete;
		CoatChips(CoatChips&&) = delete;
		CoatChips& operator=(CoatChips&&) = delete;

		void Initialize(); //かけらと火花の積み木を用意して、何も飛んでいない状態にする
		//centerから、chips個のかけらとsparks個の火花を、かけらがspeedの速さで飛ぶようにはじけさせる
		void Burst(const RyoEngine::Vector3& center, int32_t chips, int32_t sparks, float speed);
		void Update(float deltaTime); //飛ばして落とし、消えたら片づけて行列を確定する
		void Draw(); //飛んでいるものだけ描く
		void Clear(); //飛んでいるものをすべて消す

	private:
		//飛んでいる1つ
		struct Piece
		{
			RyoEngine::Vector3 position{}; //今の位置
			RyoEngine::Vector3 velocity{}; //速さ
			RyoEngine::Vector3 rotate{}; //今の回転の度
			RyoEngine::Vector3 spin{}; //1秒に回る度
			float age = 0.0f; //出てからの秒数
			float life = 1.0f; //消えるまでの秒数
			bool isSpark = false; //火花か
			bool isAlive = false; //飛んでいるか
		};

		void Spawn(const RyoEngine::Vector3& center, float speed, bool isSpark); //1つ飛ばす
		void ApplyLook(RyoEngine::Model& model, const Piece& piece) const; //かけらか火花の見た目と行列にする

		std::vector<Piece> pieces_{}; //飛ばすものの入れ物
		std::vector<std::unique_ptr<RyoEngine::Model>> models_{}; //1つずつの積み木
		std::mt19937 random_{ 2024u }; //飛ぶ向きを散らす乱数
	};
}
