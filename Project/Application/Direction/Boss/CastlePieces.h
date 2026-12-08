#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

namespace App
{
	//ボスの積み木のお城がばらばらに壊れたと、ひと目でわかるパーツを降らせる
	//塔のかけら、城壁のかけら、屋根をひとかたまりのまま回しながら、ステージの奥の床の外へ降らせる
	class CastlePieces
	{
	public:
		//パーツの種類
		enum class Kind
		{
			Tower, //積み木3段に三角の屋根と旗
			Wall, //横に3つ並べた積み木の上に凸が2つ
			Roof, //大きい三角の屋根だけ
		};

		CastlePieces() = default;
		~CastlePieces() = default;

		//モデルを持つのでコピーとムーブを禁止する
		CastlePieces(const CastlePieces&) = delete;
		CastlePieces& operator=(const CastlePieces&) = delete;
		CastlePieces(CastlePieces&&) = delete;
		CastlePieces& operator=(CastlePieces&&) = delete;

		void Initialize(); //パーツのモデルを作る
		void Reset(); //出ているものを全部消す
		Kind PickKind(); //降らせるパーツの種類をばらばらに選ぶ
		//高さfloorHeightの床のpointの真上から、delay秒あとにkindのパーツを降らせる
		void Drop(Kind kind, const RyoEngine::Vector3& point, float delay, float floorHeight);
		void Update(float deltaTime); //降らせる
		void Draw();

	private:
		//パーツを組み立てる積み木か屋根の1つ
		struct Part
		{
			std::unique_ptr<RyoEngine::Model> model; //積み木か三角の屋根
			RyoEngine::Vector3 offset{}; //パーツのまん中から見た、回す前のまん中の位置
			RyoEngine::Vector3 size{}; //大きさ
			RyoEngine::Vector4 tint{ 1.0f, 1.0f, 1.0f, 1.0f }; //色
			bool isRoof = false; //三角の屋根か
			bool isUsed = false; //このパーツで使うか
		};

		//降ってくるパーツ1つ
		struct Piece
		{
			std::array<Part, 6> parts; //はじめの5つが積み木で、最後が三角の屋根
			RyoEngine::Vector3 position{}; //まん中の位置
			RyoEngine::Vector3 velocity{}; //1秒に動く量
			RyoEngine::Vector3 rotate{}; //度の回転
			RyoEngine::Vector3 spin{}; //1秒に回る度
			float floorHeight = 0.0f; //降らせた床の高さ
			float delay = 0.0f; //降り始めるまでの秒数
			float age = 0.0f; //降り始めてからの秒数
			bool isAlive = false; //出ているか
		};

		void CreateParts(Piece& piece); //パーツの積み木と屋根のモデルを作る
		void Build(Piece& piece, Kind kind, float block); //kindの形に、1辺blockの積み木を組み立てる
		void PlacePiece(Piece& piece); //パーツの回転とまん中から、積み木と屋根を置く
		bool UpdatePiece(Piece& piece, float deltaTime); //1つ動かして、消えたらfalse
		float Random(float low, float high); //lowからhighのばらばらな値

		std::vector<Piece> pieces_; //降らせるパーツ
		std::mt19937 random_{ std::random_device{}() };
	};
}
