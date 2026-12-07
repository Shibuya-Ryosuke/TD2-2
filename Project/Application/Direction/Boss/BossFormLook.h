#pragma once
#include <RyoEngine.h>

namespace App
{
	//形態が変わる演出で、ボスの体に足す見た目
	struct BossFormLook
	{
		float squash = 0.0f; //縦につぶす量で、マイナスは縦にのびる
		RyoEngine::Vector3 offset{}; //ぷるぷる震えて足元からずれる分
		float flash = 0.0f; //白く光る強さで、0から1
		float rim = 0.0f; //体のふちが光る強さ
		RyoEngine::Vector3 rimColor{}; //体のふちが光る色
	};
}
