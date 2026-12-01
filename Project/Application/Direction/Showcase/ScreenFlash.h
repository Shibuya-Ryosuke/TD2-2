#pragma once
#include <cstdint>

namespace App
{
	//爆発の瞬間に画面全体をまっ白に光らせて、まん中から抜けるように消すポストエフェクト
	class ScreenFlash
	{
	public:
		ScreenFlash() = default;
		~ScreenFlash() = default;

		ScreenFlash(const ScreenFlash&) = delete;
		ScreenFlash& operator=(const ScreenFlash&) = delete;
		ScreenFlash(ScreenFlash&&) = delete;
		ScreenFlash& operator=(ScreenFlash&&) = delete;

		void Initialize(); //止めた状態でポストエフェクトを用意する
		void Play(); //パッと光らせる
		void Update(float deltaTime); //すっと消していく

	private:
		uint32_t effect_ = 0; //ポストエフェクトの番号
		float timer_ = -1.0f; //光ってからの時間でマイナスは光っていない
	};
}
