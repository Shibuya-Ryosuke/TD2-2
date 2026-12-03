#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <vector>

namespace App
{
	class Player;

	//ボスを追いかけて、着地点の真上までマスをつないだ道を1マスずつぴょこぴょこ進み、着いたらぐっとためる
	class PlayerEdgeHop
	{
	public:
		//fromから、pathのマスのまん中を順に跳び始める。pathが空ならためるだけ
		void Begin(const RyoEngine::Vector3& from, const std::vector<RyoEngine::Vector3>& path, Player& player);
		//1フレーム進めて、ためきったフレームだけtrueを返す
		bool Update(float deltaTime, Player& player);
		//跳び終わってためているか
		bool IsCrouching() const { return isActive_ && isCrouching_; }

	private:
		std::vector<RyoEngine::Vector3> points_; //跳び始める足元と、跳んでいくマスのまん中
		float hopTime_ = 0.0f; //1マス跳ぶ秒数
		float timer_ = 0.0f; //跳び始めてからの秒数
		size_t lastHop_ = 0; //跳ぶアニメーションを流した最後のマス
		bool isActive_ = false; //跳んでいる途中か
		bool isCrouching_ = false; //跳び終わってためているか
	};
}
