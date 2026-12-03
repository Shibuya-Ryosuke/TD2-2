#pragma once
#include <RyoEngine.h>
#include <vector>
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;

	//ボスが落ちたあと、上の層でプレイヤーが下の層の着地点の真上まで跳んでいく道を決める
	struct ChasePath
	{
		std::vector<RyoEngine::Vector3> path; //跳んでいくマスのまん中で、最初の足元は入らない
		RyoEngine::Vector3 hole{}; //最後に落ちる穴の上で、真上のマスか、ハンマーで壊すマス
		Cell smashCell{}; //ハンマーで壊すマス
		bool isSmash = false; //真上に穴がなくて、着いたマスをハンマーで壊して落ちるか
		bool isFound = false; //道が見つかったか

		//floorの上をfromからtargetの真上まで、床があるマスだけを通る道を探す
		//真上が穴ならそのとなりまで行って飛びこみ、床ならその上まで行ってハンマーで壊す
		//たどり着けなければ、行けるマスのうちtargetにいちばん近い所まで行ってハンマーで壊す
		static ChasePath Find(const Floor& floor, const RyoEngine::Vector3& from, const RyoEngine::Vector3& target);
	};
}
