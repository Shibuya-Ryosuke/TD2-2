#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//叩いたときにはじける、パステルの星とハートとキラキラ。カメラの方を向いた板に、シェーダーで形を描く
	class PopBurst
	{
	public:
		//粒の形で、シェーダーにも同じ番号で渡す
		enum class Shape
		{
			Star, //5つのとがりの星
			Heart, //ハート
			Sparkle, //4つのとがりのキラキラ
		};

		PopBurst() = default;
		~PopBurst() = default;

		//板のモデルを持つのでコピーとムーブを禁止する
		PopBurst(const PopBurst&) = delete;
		PopBurst& operator=(const PopBurst&) = delete;
		PopBurst(PopBurst&&) = delete;
		PopBurst& operator=(PopBurst&&) = delete;

		void Initialize(); //板を用意して、何も出ていない状態にする
		//centerから、星をstars個、ハートをhearts個、キラキラをsparkles個、色相hueのあたりのパステルではじけさせる。hueがマイナスなら虹色全部から選ぶ
		void Burst(const RyoEngine::Vector3& center, int32_t stars, int32_t hearts, int32_t sparkles, float hue);
		void Update(float deltaTime); //飛ばしてゆっくりにし、消えたら片づけて行列を確定する
		void Draw(); //出ているものだけ描く
		void Clear(); //出ているものをすべて消す

	private:
		//はじけている1つ
		struct Pop
		{
			RyoEngine::Vector3 position{}; //今の位置
			RyoEngine::Vector3 velocity{}; //速さ
			RyoEngine::Vector4 color{}; //色
			Shape shape = Shape::Star; //形
			float size = 1.0f; //いちばん大きいときの大きさ
			float spin = 0.0f; //1秒に回る度
			float age = 0.0f; //出てからの秒数
			bool isAlive = false; //出ているか
		};

		void Spawn(const RyoEngine::Vector3& center, Shape shape, float hue); //1つはじけさせる
		RyoEngine::Vector4 PickColor(float hue); //色相hueのあたりのパステルで、hueがマイナスなら虹色全部から選ぶ

		std::vector<Pop> pops_{}; //粒の入れ物
		std::vector<std::unique_ptr<RyoEngine::Model>> models_{}; //1つずつの板
		std::mt19937 random_{ 77u }; //飛ぶ向きと色を散らす乱数
	};
}
