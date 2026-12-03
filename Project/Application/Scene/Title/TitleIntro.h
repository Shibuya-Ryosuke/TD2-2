#pragma once
#include <RyoEngine.h>
#include "../../Object/Player/Rig/RigPose.h"

namespace App
{
	//起動したら、雲の道の先の大きいお城の門へプレイヤーがスキップで入っていき、門をくぐったら真っ黒になるまでの流れ
	class TitleIntro
	{
	public:
		void Initialize(); //最初から始める
		void Update(float deltaTime); //スキップと暗転を1フレーム進める
		//まだ暗くなっていなければ、すぐ真っ黒へ向かう
		void Skip();

		//今の姿勢と足元と向きを入れる
		RigPose MakePose(RyoEngine::Vector3& feet, float& yaw) const;
		//後ろの少し上からプレイヤーの背中とお城を見上げるカメラの位置と見る所
		void MakeCamera(RyoEngine::Vector3& eye, RyoEngine::Vector3& target) const;
		float GetFadeAlpha() const; //暗転の濃さ
		bool IsFinished() const; //真っ黒のまま待ち終わったか
		bool IsSkipped() const { return fadeStart_ >= 0.0f; } //もう暗くなり始めていて、飛ばせないか

	private:
		RyoEngine::Vector3 GetFeet() const; //今の足元
		float timer_ = 0.0f; //始まってからの秒数
		float fadeStart_ = -1.0f; //暗くなり始めた秒数で、マイナスはまだ
		float fadeTime_ = 1.0f; //真っ黒になるまでの秒数
	};
}
