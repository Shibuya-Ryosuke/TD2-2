#pragma once
#include <cstdint>

namespace App
{
	//ボスのつやつやのコーティングの状態。ついているか、ひびがどれだけ走ったか、カキーンやキラーンのピカッの強さを、怒りのシェーダーの1つの値にまとめて渡す
	class BossCoat
	{
	public:
		void Reset(); //つやつやのコーティングをつけ直して、ひびとピカッを消す
		void Shine(float power); //カキーンやキラーンで、powerの強さでピカッと光らせる
		void SetCrack(float crack); //剥がれる前に走るひびの割合で、0から1
		void Break(); //パリーンと剥がして、もちもちのマットにする
		void Update(float deltaTime); //ピカッを消していく
		bool IsCoated() const { return coat_ > 0.0f; } //コーティングがついているか
		//怒りのシェーダーの8番目の値。つや、ひび、ピカッを0から99にして、つや×10000、ひび×100、ピカッの順に足す
		float GetPacked() const;

	private:
		float coat_ = 1.0f; //つやの強さで、剥がれたら0
		float crack_ = 0.0f; //ひびの割合
		float shine_ = 0.0f; //ピカッの強さ
	};
}
