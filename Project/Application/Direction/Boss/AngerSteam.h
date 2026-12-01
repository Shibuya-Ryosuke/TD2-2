#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>

namespace App
{
	//ボスの怒りの見た目の強さをなめらかに変えて、頭の上から白い湯気を立ちのぼらせ、段階が上がったらプンプンと吹き出す
	class AngerSteam
	{
	public:
		AngerSteam() = default;
		~AngerSteam() = default;

		//モデルを持つのでコピーとムーブを禁止する
		AngerSteam(const AngerSteam&) = delete;
		AngerSteam& operator=(const AngerSteam&) = delete;
		AngerSteam(AngerSteam&&) = delete;
		AngerSteam& operator=(AngerSteam&&) = delete;

		void Initialize(); //湯気の板を作る
		//すぐに怒っていない見た目へ戻す
		void Reset();
		//なりたい怒りの強さtargetへ近づけ、isRisenならプンプンを始め、feetの頭の上に湯気を置いて、isVisibleでないときは湯気を出さない
		void Update(float target, bool isRisen, const RyoEngine::Vector3& feet, bool isVisible, float deltaTime);
		void Draw();

		float GetLevel() const { return level_; } //今の見た目の怒りの強さ
		float GetPuff() const; //プンプンの強さで、上がった瞬間に1で0へ減る

	private:
		std::vector<std::unique_ptr<RyoEngine::Model>> boards_; //湯気の板
		float level_ = 0.0f; //今の見た目の怒りの強さ
		float puffTimer_ = 0.0f; //プンプンの残りの秒数
		bool isVisible_ = false; //湯気を描くか
	};
}
