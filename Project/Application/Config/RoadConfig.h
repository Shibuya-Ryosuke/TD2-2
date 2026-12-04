#pragma once
#include <cstdint>

//タイトルとゲームオーバーとゲームクリアの足元の、左右の画面の外まで続くカラフルな積み木の道
namespace App::RoadConfig
{
	//道の並べ方
	struct RoadLayout
	{
		int32_t rows; //道の幅のマスの数
		float startX; //道の左のはしで、画面の外
		float endX; //道の右のはしで、画面の外
		float z; //道のまん中のZ
	};

	inline constexpr float kTileSize = 1.0f; //道の積み木の1辺
	inline constexpr float kTileGap = 0.06f; //道の積み木のすき間の割合
	inline constexpr float kTileThickness = 0.45f; //道の積み木の厚さ

	inline constexpr RoadLayout kTitleRoad = { 3, -16.0f, 18.0f, 0.0f }; //タイトルの道
	inline constexpr RoadLayout kGameOverRoad = { 5, -16.0f, 16.0f, 0.0f }; //ゲームオーバーの道で、積み木が積もる所より少し広い
	inline constexpr RoadLayout kClearRoad = { 5, -20.0f, 20.0f, 0.0f }; //ゲームクリアの道で、スキップで来る所と倒れたボスがのる
}
