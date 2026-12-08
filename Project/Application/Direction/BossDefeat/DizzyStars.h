#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>

namespace App
{
	//くらくらしているボスの頭の上を、ぐるぐる回るパステルの星。カメラの方を向いた板に、シェーダーで星を描く
	class DizzyStars
	{
	public:
		DizzyStars() = default;
		~DizzyStars() = default;

		//板のモデルを持つのでコピーとムーブを禁止する
		DizzyStars(const DizzyStars&) = delete;
		DizzyStars& operator=(const DizzyStars&) = delete;
		DizzyStars(DizzyStars&&) = delete;
		DizzyStars& operator=(DizzyStars&&) = delete;

		void Initialize(); //星の板を用意して、消えた状態にする
		void Reset(); //すぐに消す
		//首の位置neckの上で星を回し、isShownなら出てきて、そうでなければ消えていく
		void Update(float deltaTime, const RyoEngine::Vector3& neck, bool isShown);
		void Draw(); //見えているときだけ描く

	private:
		std::vector<std::unique_ptr<RyoEngine::Model>> models_{}; //1つずつの星の板
		float time_ = 0.0f; //回り始めてからの秒数
		float fade_ = 0.0f; //見えている割合
	};
}
