#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "../Boss/BossPose.h"

namespace App
{
	class Floor;
	class GameDirection;

	//合体したボスの威嚇
	//両腕を広げて胸をそらしてほえ、足踏みでドスンドスンと床を揺らし、最後にプレイヤーの方をぐいっと指さす
	class EntranceThreat
	{
	public:
		//今している威嚇
		enum class Step
		{
			Roar, //ほえる
			Stomp, //足踏み
			Point, //指さす
			Done, //し終わった
		};

		void Begin(); //ほえるところから始める
		//1フレーム進めて、feetの所で足踏みしたら床と画面を揺らす
		void Update(float deltaTime, Floor& floor, GameDirection& direction, const RyoEngine::Vector3& feet);
		BossPose MakePose() const; //今の威嚇の姿勢
		Step GetStep() const { return step_; }
		float GetStepTime() const { return timer_; } //今の威嚇に入ってからの秒数

	private:
		BossPose MakeRoarPose() const; //両腕を広げて胸をそらし、上を向いてほえる
		BossPose MakeStompPose() const; //片足ずつ上げて、ドスンと下ろす
		BossPose MakePointPose() const; //右腕をプレイヤーへぐいっと突き出す
		float GetStompLift(float stepTime) const; //1歩の中で足を上げている割合
		void SetStep(Step step); //威嚇を変える

		Step step_ = Step::Done;
		float timer_ = 0.0f; //今の威嚇に入ってからの秒数
		float rumbleTimer_ = 0.0f; //ほえている間に次に揺らし直すまでの秒数
		int32_t stompCount_ = 0; //ドスンと下ろした回数
	};
}
