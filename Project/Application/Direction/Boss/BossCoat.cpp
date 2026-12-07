#include "BossCoat.h"
#include "../../Config/BossCoatConfig.h"
#include <algorithm>
#include <cmath>

namespace App
{
	namespace
	{
		//0から1を0から99のきざみにする
		float ToStep(float value)
		{
			return std::round(std::clamp(value, 0.0f, 1.0f) * 99.0f);
		}
	}

	//つやつやのコーティングをつけ直して、ひびとピカッを消す
	void BossCoat::Reset()
	{
		coat_ = 1.0f;
		crack_ = 0.0f;
		shine_ = 0.0f;
	}

	//強い方のピカッにする
	void BossCoat::Shine(float power)
	{
		shine_ = std::max(shine_, std::clamp(power, 0.0f, 1.0f));
	}

	//剥がれる前に走るひびの割合
	void BossCoat::SetCrack(float crack)
	{
		crack_ = std::clamp(crack, 0.0f, 1.0f);
	}

	//つやもひびもなくして、もちもちのマットにする
	void BossCoat::Break()
	{
		coat_ = 0.0f;
		crack_ = 0.0f;
		shine_ = 0.0f;
	}

	//ピカッを消していく
	void BossCoat::Update(float deltaTime)
	{
		shine_ = std::max(shine_ - deltaTime / BossCoatConfig::kShineFade, 0.0f);
	}

	//つや×10000、ひび×100、ピカッを足して1つの値にする。シェーダーで同じ順に取り出す
	float BossCoat::GetPacked() const
	{
		return ToStep(coat_) * 10000.0f + ToStep(crack_) * 100.0f + ToStep(shine_);
	}
}
