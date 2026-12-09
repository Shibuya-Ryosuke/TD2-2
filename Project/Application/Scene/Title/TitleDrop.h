#pragma once
#include <RyoEngine.h>
#include "../../Object/Player/Rig/RigPose.h"
#include "../../Direction/Player/PlayerPose.h"

namespace App
{
	//タイトル画面で、プレイヤーが積み木の道を左からスキップで歩いてきて右寄りで待ち、はじめるでその場でぴょんと跳んで着地し
	//着地したら道が抜けていく間は呼吸して、足元が抜けたら横にくるっと1回転しながらじたばた落ちる流れ
	class TitleDrop
	{
	public:
		void Initialize(); //左の画面の外から歩き始める

		//待っている間にはじめるを選んだら、ゲームと同じ高さで、それよりゆっくりその場でぴょんと跳ぶ
		void StartJump();
		//着地したフレームならtrueを返して忘れる
		bool ConsumeLanded();
		//待っている間か着地したフレームにスタートしたら、fallDelay秒後に足元が抜けて落ち始める
		void Start(float fallDelay);
		void SkipEnter(); //歩いてくる途中なら、右で止まってぴょんと手前を向く所まで飛ばす
		void StartBye(); //待っている間だけ、手前を向いて右手をふるばいばいを始める
		//歩く、待つ、落ちるを1フレーム進める
		void Update(float deltaTime);

		//今の姿勢と足元と向きを入れる
		RigPose MakePose(RyoEngine::Vector3& feet, float& yaw) const;
		//待っている所のカメラから、落ちるプレイヤーを追いながら寄るカメラの位置と見る所
		void MakeCamera(RyoEngine::Vector3& eye, RyoEngine::Vector3& target) const;

		bool IsWaiting() const; //止まってスタートを待っているか
		bool IsStarted() const { return isStarted_; }
		bool IsJumping() const { return isJumping_; } //はじめるでぴょんと跳んでいる途中か
		float GetYaw() const; //今向いている度で、跳んでいる間は右へ1回転しながら手前へ向いていく
		bool IsWaving() const { return isWaving_; } //ばいばいしているか
		bool IsWalking() const; //左から歩いてきている途中か
		float GetFallTime() const; //落ち始めてからの秒数で、まだならマイナス
		const RyoEngine::Vector3& GetFeet() const { return feet_; }

	private:
		float timer_ = 0.0f; //歩き始めてからの秒数
		float startTimer_ = 0.0f; //スタートしてからの秒数
		float velocityY_ = 0.0f; //落ちる速さ
		float fallDelay_ = 0.0f; //スタートしてから足元が抜けるまでの秒数
		PlayerPose flail_; //ゲームで落ちるときと同じじたばた
		RyoEngine::Vector3 feet_{}; //今の足元
		bool isStarted_ = false;
		bool isFalling_ = false; //足元が抜けて落ちているか
		bool isWaving_ = false; //ばいばいしているか
		bool isJumping_ = false; //はじめるでぴょんと跳んでいるか
		bool isLanded_ = false; //跳んで着地したのをまだ伝えていないか
		float jumpTimer_ = 0.0f; //跳び始めてからの秒数
		float standYaw_ = 0.0f; //止まっているときに向く度で、跳んで着地したら手前をまっすぐ向く
		float byeTimer_ = 0.0f; //ばいばいを始めてからの秒数
	};
}
