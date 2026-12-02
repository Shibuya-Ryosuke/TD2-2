#pragma once
#include <RyoEngine.h>

namespace App
{
	//カメラから見た位置でブロックを動かす空間で、平行投影のカメラでもシェーダーで遠近法と同じ見え方にする
	struct TransitionView
	{
		bool isOrthographic = false; //平行投影のカメラか
		float refDepth = 10.0f; //カメラから壁までの距離
		float halfHeight = 1.0f; //壁の所で画面の縦の半分に映る長さ
		float aspectRatio = 1.0f; //画面の横と縦の比
		float orthoWarp = 0.0f; //平行投影のとき、遠近法の画面の位置を平行投影の画面の位置にする倍率で、0なら遠近法のカメラ
		float orthoDepthScale = 0.0f; //平行投影のとき、床より手前に来るように奥行きを縮める倍率

		//壁の所で画面の横の半分に映る長さ
		float GetHalfWidth() const { return halfHeight * aspectRatio; }
	};
}
