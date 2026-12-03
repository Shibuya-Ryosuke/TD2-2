#pragma once
#include <RyoEngine.h>
#include "BossPose.h"

namespace App
{
	class Boss;

	//パーツに分けたボスの姿勢と足元を、ボスの動きに合わせて決める
	//待機は息、1マスは歩き、飛び越えと逃げるのはジャンプ、突進、地面パンチ、スタンプは座禅で浮いてパンチで落ち、突起とミサイルと槍は魔法を唱える
	class BossMotion
	{
	public:
		void Reset(); //待機の立ち姿から始める
		void Update(const Boss& boss, float deltaTime); //ボスの動きから今の姿勢と足元を決める
		const BossPose& GetPose() const { return pose_; } //今の姿勢
		const RyoEngine::Vector3& GetFeet() const { return feet_; } //今の足元
		float GetSquash() const { return squash_; } //縦につぶす量で、マイナスならのびる

	private:
		//今見せている動き
		enum class Mode
		{
			Idle, //立って息をする
			Walk, //1マス歩く
			Leap, //飛び越えるか逃げる跳び
			Land, //跳んだあとの着地
			Rush, //突進
			Punch, //地面パンチ
			Stamp, //スタンプ
			Cast, //魔法を唱える
		};

		Mode ChooseMode(const Boss& boss) const; //ボスの動きから今の動きを決める
		void ChangeMode(Mode mode); //動きが変わったら時間を最初からにする
		BossPose MakeRush(const Boss& boss); //突進の姿勢
		BossPose MakePunch(const Boss& boss); //地面パンチの姿勢
		BossPose MakeStamp(const Boss& boss); //スタンプの姿勢

		BossPose pose_{}; //今の姿勢
		RyoEngine::Vector3 feet_{}; //今の足元
		float squash_ = 0.0f; //縦につぶす量
		Mode mode_ = Mode::Idle; //今の動き
		float timer_ = 0.0f; //今の動きになってからの秒数
		float time_ = 0.0f; //ずっと進む秒数で、息や揺れに使う
		float announceTotal_ = 0.0f; //予告の長さで、予告の始めの残り秒数
		float afterTimer_ = -1.0f; //攻撃が当たってからの秒数で、マイナスならまだ
		RyoEngine::Vector3 lastPosition_{}; //前のフレームのボスの位置
		float fallSpeed_ = 0.0f; //ボスが下へ落ちる速さ
		bool isRushRunning_ = false; //突進で走り始めたか
	};
}
