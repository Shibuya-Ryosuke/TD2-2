#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include <random>
#include <vector>
#include "../../Config/BossDamageConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	class StageCamera;

	//ボスが落ちてドスンとダメージを受けた瞬間に、頭の上にダメージの数字をポンと出し、星と積み木のかけらをはじけさせる
	class BossDamageShow
	{
	public:
		BossDamageShow() = default;
		~BossDamageShow() = default;

		//積み木のかけらのモデルを持つのでコピーとムーブを禁止する
		BossDamageShow(const BossDamageShow&) = delete;
		BossDamageShow& operator=(const BossDamageShow&) = delete;
		BossDamageShow(BossDamageShow&&) = delete;
		BossDamageShow& operator=(BossDamageShow&&) = delete;

		void Initialize(); //数字の絵とかけらのモデルと星を用意する
		//feetの所でdamageのダメージを受けた
		void Play(const RyoEngine::Vector3& feet, int32_t damage);
		//1フレーム進めて、数字をcameraで見たボスの頭の上に置く
		void Update(float deltaTime, const StageCamera& camera);
		void Draw();
		void Clear(); //数字とかけらと星をすぐに消す

	private:
		//はじけ飛ぶ積み木のかけら1つ
		struct Chip
		{
			std::unique_ptr<RyoEngine::Model> model;
			RyoEngine::Vector3 position{};
			RyoEngine::Vector3 velocity{};
			RyoEngine::Vector3 rotate{}; //度
			RyoEngine::Vector3 spin{}; //1秒に回る度
			float size = 0.3f;
			float age = 0.0f; //出てからの秒数
		};

		void UpdateChips(float deltaTime); //かけらを重力で落としながら回す
		void UpdateNumber(const StageCamera& camera); //数字を飛び出させて上げ、消す
		float Random(float min, float max); //minからmaxの乱数

		std::array<UiSprite, BossDamageConfig::kMaxDigits> digits_; //数字
		std::array<UiSprite, BossDamageConfig::kMaxDigits> shadows_; //数字のうしろの影
		std::vector<Chip> chips_; //積み木のかけら
		std::mt19937 random_{ 7u }; //かけらの飛び方の乱数
		RyoEngine::Vector3 feet_{}; //ダメージを受けたボスの足元
		int32_t digitCount_ = 0; //出している桁の数
		float timer_ = -1.0f; //出してからの秒数で、マイナスなら出していない
		float digitSpacing_ = BossDamageConfig::kDigitSpacing; //数字と数字の間のピクセルで、ParamEditorで変えられる
		float digitScale_ = BossDamageConfig::kDigitScale; //数字の絵の大きさの倍率で、ParamEditorで変えられる
	};
}
