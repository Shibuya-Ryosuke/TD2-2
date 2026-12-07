#pragma once
#include <cstdint>

namespace App
{
	//叩いたときに、画面のふちをパステルの虹色に光らせてキラキラをまたたかせるポストエフェクト
	class EdgeSparkle
	{
	public:
		EdgeSparkle() = default;
		~EdgeSparkle() = default;

		EdgeSparkle(const EdgeSparkle&) = delete;
		EdgeSparkle& operator=(const EdgeSparkle&) = delete;
		EdgeSparkle(EdgeSparkle&&) = delete;
		EdgeSparkle& operator=(EdgeSparkle&&) = delete;

		void Initialize(); //止めた状態でポストエフェクトを用意する
		//色相hueで、盛り上がりpowerの強さで光らせ、time秒で消す。hueがマイナスなら一周の虹色
		void Play(float hue, float power, float time);
		void Update(float deltaTime); //ふわっと消していく

	private:
		uint32_t effect_ = 0; //ポストエフェクトの番号
		float timer_ = -1.0f; //光ってからの秒数で、マイナスなら光っていない
		float time_ = 1.0f; //消えきるまでの秒数
	};
}
