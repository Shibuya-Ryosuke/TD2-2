#pragma once
#include <RyoEngine.h>
#include <memory>
#include <random>
#include <vector>
#include "CastlePieces.h"

namespace App
{
	class StageCamera;
	class Floor;

	//足場を壊す＝ボスの積み木のお城を壊していることを見せるために、床のふちから少しはなれた外へいわなだれを起こす
	//大きい積み木のかたまりと小さいかけらと、塔や城壁や屋根のお城のパーツが、回りながら上から下へ落ちていく
	//なだれはいつもカメラから見てステージの奥のふちの外に起こす。怒りが強いほど積み木とパーツが増える
	class CastleRubble
	{
	public:
		CastleRubble() = default;
		~CastleRubble() = default;

		//モデルを持つのでコピーとムーブを禁止する
		CastleRubble(const CastleRubble&) = delete;
		CastleRubble& operator=(const CastleRubble&) = delete;
		CastleRubble(CastleRubble&&) = delete;
		CastleRubble& operator=(CastleRubble&&) = delete;

		void Initialize(); //積み木を作る
		void Reset(); //出ているものを全部消す
		//cameraに映っているfloorの奥のふちの外へ、怒りの強さlevelに合わせたなだれを起こす
		void Burst(const StageCamera& camera, const Floor& floor, float level);
		void Update(float deltaTime); //落とす
		void Draw(); //床より奥に降るものを描く

	private:
		//降ってくる積み木1つ
		struct Rock
		{
			std::unique_ptr<RyoEngine::Model> model; //積み木
			RyoEngine::Vector3 position{}; //まん中の位置
			RyoEngine::Vector3 velocity{}; //1秒に動く量
			RyoEngine::Vector3 rotate{}; //度の回転
			RyoEngine::Vector3 spin{}; //1秒に回る度
			float size = 1.0f; //1辺
			float delay = 0.0f; //降り始めるまでの秒数
			float age = 0.0f; //降り始めてからの秒数
			bool isAlive = false; //出ているか
		};

		//なだれが起きる床のふちの1つ
		struct Edge
		{
			RyoEngine::Vector3 start{}; //ふちの片方のはし
			RyoEngine::Vector3 along{}; //ふちに沿った向き
			RyoEngine::Vector3 outward{}; //床から外への向き
			float length = 0.0f; //ふちの長さ
		};

		//今の画面に、床のふちの外が映っている奥のふちを集める
		std::vector<Edge> FindEdges(const StageCamera& camera, const Floor& floor) const;
		void Slide(const Edge& edge, int32_t bigs, int32_t chips, int32_t pieces); //1つのふちに沿ってなだれを起こす
		//空いている積み木を、床の高さのpointの真上からdelay秒あとに降らせる
		void Drop(std::vector<Rock>& rocks, const RyoEngine::Vector3& point, float size, float delay);
		bool UpdateRock(Rock& rock, float deltaTime); //積み木を1つ動かして、消えたらfalse
		float Random(float low, float high); //lowからhighのばらばらな値

		std::vector<Rock> bigs_; //大きいかたまり
		std::vector<Rock> chips_; //小さいかけら
		CastlePieces pieces_; //お城のパーツ
		std::mt19937 random_{ std::random_device{}() };
		float floorHeight_ = 0.0f; //なだれを起こした床の高さ
		float level_ = 0.0f; //今のなだれの怒りの強さ
	};
}
