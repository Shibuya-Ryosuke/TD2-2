#pragma once
#include <cstdint>

namespace App
{
	//ボスのHPゲージの見せ方。ふだんは本当のHPに少しずつ合わせ、形態が変わったら0まで減らしきって、少し待ってから左からぐーんと次の形態のHPを入れてぽよんとゆらす
	class BossGaugeMotion
	{
	public:
		//今の形態の番号phaseIndexと、本当のHPの割合targetRateに合わせて1フレーム進める。followSpeedはふだん追いつく速さ
		void Update(int32_t phaseIndex, float targetRate, float followSpeed, float deltaTime);
		float GetRate() const { return rate_; } //今見せているゲージの割合
		int32_t GetShownPhase() const; //今ゲージで見せている形態の番号で、0まで減らして待っている間は前の形態
		float GetPopStretch() const; //満タンになったときのぽよんで、縦にかける倍率
		//trueの間は0まで減らしきったあと満タンへ伸ばさずに待ち、形態が変わる演出のボヨン！でfalseにすると伸び始める
		void SetHold(bool isHold) { isHold_ = isHold; }
		//エディタで試すときに、phaseIndexの形態の満タンにすぐ合わせる
		void Snap(int32_t phaseIndex) { phaseIndex_ = phaseIndex; stage_ = Stage::Follow; rate_ = 1.0f; }

	private:
		//形態が変わったときの見せ方
		enum class Stage
		{
			Follow, //本当のHPに少しずつ合わせる
			Drain, //0まで減らしきる
			Wait, //0のまま少し待つ
			Refill, //左から右へぐーんと満タンまで伸ばす
		};

		Stage stage_ = Stage::Follow;
		float rate_ = 1.0f; //今見せているゲージの割合
		float timer_ = 0.0f; //今の見せ方になってからの秒数
		float popTimer_ = 100.0f; //満タンになってからの秒数
		int32_t phaseIndex_ = -1; //前のフレームの形態の番号で、まだ見ていなければ負
		bool isHold_ = false; //0のまま待たせるか
	};
}
