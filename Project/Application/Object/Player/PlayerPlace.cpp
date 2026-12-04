#include "Player.h"

using namespace RyoEngine;

namespace App
{
	//位置に置いて動きの状態を全部戻す
	void Player::Place(const Vector3& position)
	{
		position_ = position;
		facing_ = { 0, 1 };
		facingYawDeg_ = 0.0f;
		floorHeight_ = position.y;
		verticalSpeed_ = 0.0f;
		isJumping_ = false;
		knockbackTime_ = 0.0f;
		knockbackVelocity_ = { 0.0f, 0.0f, 0.0f };
		isKnockbackOverFence_ = false;
		isGrounded_ = true;
		turnAround_.Reset(facingYawDeg_);
		isDefeatPose_ = false;
		isPosing_ = false;
		pose_.Reset();
		animation_.PlayIdle();
		hammer_.Hide();
	}

	//位置に着地させて動きの状態を戻すが、向いている向きはそのままにする。落ちて尻もちをつくときに後ろを向かないように
	void Player::Land(const Vector3& position)
	{
		const Cell facing = facing_;
		const float facingYawDeg = facingYawDeg_;
		const float lookYawDeg = turnAround_.GetYawDeg();
		Place(position);
		facing_ = facing;
		facingYawDeg_ = facingYawDeg;
		turnAround_.Reset(lookYawDeg);
	}
}
