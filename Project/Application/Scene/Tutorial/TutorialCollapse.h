#pragma once
#include <RyoEngine.h>
#include <vector>
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;
	class GameDirection;

	//足場を壊しすぎたので、床全部が赤くなってガタガタ揺れ、お城のいわなだれが起き、外から波のように抜けて、最後に足元が抜ける
	class TutorialCollapse
	{
	public:
		//floorの床全部を切り離して揺らし始め、footのマスを最後に抜く
		void Begin(Floor& floor, const Cell& foot, GameDirection& direction);
		//1フレーム進めて、足元が抜けたらtrue
		bool Update(float deltaTime, Floor& floor, GameDirection& direction);

	private:
		//抜けるマスと、揺れ始めてから抜けるまでの秒数
		struct Drop
		{
			Cell cell{};
			float time = 0.0f;
		};

		std::vector<Drop> drops_; //抜けるマス
		Cell foot_{}; //最後に抜ける足元
		float timer_ = 0.0f; //揺れ始めてからの秒数
		float shakeTimer_ = 0.0f; //次に画面を揺らし直すまでの秒数
		bool isSecondRockslide_ = false; //2回目のいわなだれを起こしたか
	};
}
