#pragma once
#include <cstdint>

namespace App
{
	//ボスが落ちた穴へプレイヤーが飛びこんで落ちる間、まん中だけくっきり残して外をぼかし、端から端の遠さを感じさせないポストエフェクト
	class DiveBlur
	{
	public:
		DiveBlur() = default;
		~DiveBlur() = default;

		DiveBlur(const DiveBlur&) = delete;
		DiveBlur& operator=(const DiveBlur&) = delete;

		void Initialize(); //止めた状態でポストエフェクトを用意する
		//飛びこんで落ちている間は強く、着地したら弱くしていく
		void Update(bool isDiving);

	private:
		uint32_t effect_ = 0; //ポストエフェクトの番号
		float strength_ = 0.0f; //今の強さ
	};
}
