#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>
#include "../../Config/FloorConfig.h"
#include "../../Config/RoadConfig.h"

namespace App
{
	//左から右へ続くカラフルな積み木の道。タイトルではスタートで外側からプレイヤーの方へ順に下へ抜けていく
	class TsumikiRoad
	{
	public:
		TsumikiRoad() = default;
		~TsumikiRoad() = default;

		//モデルを持つのでコピーとムーブを禁止する
		TsumikiRoad(const TsumikiRoad&) = delete;
		TsumikiRoad& operator=(const TsumikiRoad&) = delete;
		TsumikiRoad(TsumikiRoad&&) = delete;
		TsumikiRoad& operator=(TsumikiRoad&&) = delete;

		void Initialize(const RoadConfig::RoadLayout& layout = RoadConfig::kTitleRoad); //layoutの並べ方で道の積み木を作って並べる
		//feetに向かって外側から順に抜け始め、feetの下の積み木が抜けるまでの秒数を返す
		float Collapse(const RyoEngine::Vector3& feet);
		void Update(float deltaTime); //抜ける時間になった積み木を落とす
		void Draw();

	private:
		//積み木の1つ
		struct Block
		{
			//モデルを持つのでコピーを禁止する
			Block() = default;
			~Block() = default;
			Block(const Block&) = delete;
			Block& operator=(const Block&) = delete;
			Block(Block&&) = default;
			Block& operator=(Block&&) = default;

			std::unique_ptr<RyoEngine::Model> model;
			RyoEngine::Vector3 center{}; //まん中の位置
			RyoEngine::Vector3 size{}; //大きさ
			RyoEngine::Vector3 rotate{}; //度の回転
			RyoEngine::Vector3 tumble{}; //抜けてから1秒に傾く度
			float delay = 0.0f; //抜け始めてからこの積み木が抜けるまでの秒数
			float velocity = 0.0f; //下へ落ちる速さ
		};

		static const FloorConfig::TileTexture& PickTexture(size_t index); //積み木の番号で選ぶ色の画像とかける色

		std::vector<Block> blocks_; //道の積み木
		float collapseTimer_ = 0.0f; //抜け始めてからの秒数
		bool isCollapsing_ = false; //抜け始めたか
	};
}
