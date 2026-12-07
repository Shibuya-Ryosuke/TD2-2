#pragma once
#include <RyoEngine.h>

namespace App
{
	class Boss;

	//ボスの見た目の向き。スタンプ、槍の一斉射撃、中央へ跳んで槍、ミサイル、突起、待機と形態が変わる演出の間はプレイヤーの方を向き、
	//歩く間と突進と地面パンチはボスが決めた向きのまま。どちらへ変わるときもくるっと回ってつなぐ
	class BossFacing
	{
	public:
		void SetTarget(const RyoEngine::Vector3& target) { target_ = target; } //向く先のプレイヤーの足元
		void Reset(float yawDeg) { yawDeg_ = yawDeg; } //すぐにその向きにする
		//1フレーム進めて、向きたい向きへくるっと回す。isSnapなら見えていないので回さずにすぐ向ける
		void Update(const Boss& boss, float deltaTime, bool isSnap);
		float GetYawDeg() const { return yawDeg_; } //今の見た目の向きで、奥が0の度数

	private:
		bool ShouldFacePlayer(const Boss& boss) const; //今プレイヤーの方を向く場面か

		RyoEngine::Vector3 target_{}; //向く先のプレイヤーの足元
		float yawDeg_ = 0.0f; //今の見た目の向き
		bool isStarted_ = false; //はじめのフレームでボスの向きに合わせたか
	};
}
