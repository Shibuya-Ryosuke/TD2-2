#pragma once
#include <RyoEngine.h>

namespace App
{
	class Player;

	//ボスが落ちたあと、チュートリアルのばねと同じように足場ごとぐっと沈んでボヨン！と高く飛び、くるくる回りながら下の層の着地点へ尻もちで着いて立ち上がる
	class PlayerSpring
	{
	public:
		//1フレームで起きたこと
		enum class Event
		{
			None, //なにも起きていない
			Launched, //ボヨン！と飛び立った
			Landed, //下の層の着地点へ尻もちで着いた
			Finished, //尻もちから立ち上がった
		};

		//fromで足場ごとぐっと沈み始めて、下の層のlandingへ飛ぶ準備をする
		void Begin(const RyoEngine::Vector3& from, const RyoEngine::Vector3& landing, Player& player);
		//1フレーム進めて、起きたことを返す
		Event Update(float deltaTime, Player& player);
		bool IsActive() const { return stage_ != Stage::Idle; } //沈んでから立ち上がるまでの間か
		bool IsFlying() const { return stage_ == Stage::Fly; } //飛んでいる間か
		const RyoEngine::Vector3& GetPosition() const { return position_; } //カメラで追うプレイヤーの今の足元
		const RyoEngine::Vector3& GetTakeoff() const { return from_; } //飛び立った足場の上

	private:
		//飛ぶ段階
		enum class Stage
		{
			Idle, //飛んでいない
			Windup, //足場と一緒にぐっと沈んでためる
			Fly, //くるくる回りながら高く飛んで、下の層へ落ちていく
			Sit, //尻もちをついている
		};

		RyoEngine::Vector3 from_{}; //飛び立つ足場の上
		RyoEngine::Vector3 landing_{}; //下の層の着地点
		RyoEngine::Vector3 position_{}; //今の足元
		float timer_ = 0.0f; //今の段階に入ってからの秒数
		Stage stage_ = Stage::Idle;
	};
}
