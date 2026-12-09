#pragma once
#include <RyoEngine.h>

namespace App
{
	//モデルのメッシュの中で内向きになっている面を見つけて外向きに直す
	namespace MeshWinding
	{
		//つながった面ごとに向きをそろえて、囲む体積がマイナスなら全部ひっくり返す。直したあとは何回呼んでも変わらない
		void Correct(const RyoEngine::Model& model);
	}
}
