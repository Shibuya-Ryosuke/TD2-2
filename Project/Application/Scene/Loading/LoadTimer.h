#pragma once
#include <RyoEngine.h>
#include <chrono>

namespace App
{
	//読み込みにかかった時間を調べてログに出す。どこが重いかを見分けるための一時的なもの
	//Logを呼ぶたびに、前に呼んでからの時間を出して数え直す
	class LoadTimer
	{
	public:
		LoadTimer() : last_(std::chrono::steady_clock::now()) {}

		//前に呼んでからの時間をミリ秒でログに出して、数え直す
		void Log(const char* label)
		{
			const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
			const double milliseconds = std::chrono::duration<double, std::milli>(now - last_).count();
			RyoEngine::Logger::Log("[LoadTimer] {} : {:.1f}ms\n", label, milliseconds);
			last_ = now;
		}

	private:
		std::chrono::steady_clock::time_point last_; //前に数え始めた時刻
	};
}
