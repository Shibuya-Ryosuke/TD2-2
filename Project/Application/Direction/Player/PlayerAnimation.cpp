#include "PlayerAnimation.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/PlayerConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//別のファイルのアニメーションを足して待機を流す
	void PlayerAnimation::Initialize(Model& body)
	{
		body_ = &body;
		//ファイルごとに名前をつけて足すと名前の後ろにglbの中のアニメーションの名前がつく
		body_->LoadAnimation(DirectionConfig::kPlayerJumpFile, "Jump");
		body_->LoadAnimation(DirectionConfig::kPlayerSwingFile, "Swing");
		body_->LoadAnimation(DirectionConfig::kPlayerPoseFile, "Pose");
		PlayIdle();
	}

	//アニメーションを最初から速さを決めて、いつもの秒数で混ぜて流す
	void PlayerAnimation::Play(const char* clip, bool isLoop, float speed, State state)
	{
		Play(clip, isLoop, speed, state, DirectionConfig::kPlayerAnimBlend);
	}

	//アニメーションを最初から速さと混ぜる秒数を決めて流す
	void PlayerAnimation::Play(const char* clip, bool isLoop, float speed, State state, float blend)
	{
		state_ = state;
		isAfterImpact_ = false;
		//見つからないときは流したことにしてすぐ終わらせる
		isClipMissing_ = !body_->HasAnimation(clip);
		if (isClipMissing_)
		{
			return;
		}
		body_->PlayAnimation(clip, isLoop, blend, true);
		body_->SetAnimationSpeed(speed);
	}

	//待機を往復で流す。最後から最初へ飛ばないように、アニメーションの秒はUpdateで決める
	void PlayerAnimation::PlayIdle()
	{
		Play(DirectionConfig::kPlayerIdleClip, false, 0.0f, State::Idle);
		idleTime_ = 0.0f;
	}

	//行ってはしで止まり、逆向きに戻ってはしで止まる往復の、アニメーションの秒
	float PlayerAnimation::GetIdleClipTime() const
	{
		using namespace DirectionConfig;
		const float duration = body_->GetAnimationDuration();
		if (duration <= 0.0f)
		{
			return 0.0f;
		}
		const float move = duration / kPlayerIdleSpeed;
		const float cycle = (move + kPlayerIdleHold) * 2.0f;
		const float t = std::fmod(idleTime_, cycle);
		//0で最初の姿勢、1で最後の姿勢
		float progress = 0.0f;
		if (t < move)
		{
			progress = t / move;
		}
		else if (t < move + kPlayerIdleHold)
		{
			progress = 1.0f;
		}
		else if (t < move * 2.0f + kPlayerIdleHold)
		{
			progress = 1.0f - (t - move - kPlayerIdleHold) / move;
		}
		//はしでゆっくり止まって、ゆっくり動き出す
		const float smooth = progress * progress * (3.0f - 2.0f * progress);
		const float eased = progress + (smooth - progress) * kPlayerIdleEase;
		return std::clamp(eased, 0.0f, 1.0f) * duration;
	}

	//まっすぐ立った待機の最初の姿勢で止めて、脚を動かすシェーダーが使いやすいようにする
	void PlayerAnimation::Freeze()
	{
		Play(DirectionConfig::kPlayerIdleClip, true, 0.0f, State::Frozen);
	}

	//1回跳ぶ
	void PlayerAnimation::PlayJump(float duration)
	{
		//ハンマーを振っている間は振るアニメーションを最後まで見せ、止めている間は止めたまま
		if (IsSwinging() || state_ == State::Frozen)
		{
			return;
		}
		//アニメーションで足が床に着くときに、ちょうどduration秒で跳び終わる速さ
		const float speed = DirectionConfig::kPlayerJumpLandTime / std::max(duration, 0.01f);
		Play(DirectionConfig::kPlayerJumpClip, false, speed, State::Jump);
	}

	//腕が動き始める所からすぐにハンマーを振り下ろして首をかしげる
	void PlayerAnimation::PlaySwing()
	{
		Play(DirectionConfig::kPlayerSwingClip, false, DirectionConfig::kPlayerSwingSpeed, State::Swing, DirectionConfig::kPlayerSwingBlend);
		if (!isClipMissing_)
		{
			body_->SetAnimationTime(DirectionConfig::kPlayerSwingStartTime);
		}
	}

	//クリアのポーズを1回する
	void PlayerAnimation::PlayPose()
	{
		Play(DirectionConfig::kPlayerPoseClip, false, 1.0f, State::Pose);
	}

	//1回だけのアニメーションが終わったら待機へ戻し、ハンマーが当たったら首かしげの速さにする
	void PlayerAnimation::Update()
	{
		//ハンマーが床に当たったら首かしげはゆっくり見せる
		isImpactNow_ = false;
		if (state_ == State::Swing && !isAfterImpact_ && body_->GetAnimationTime() >= DirectionConfig::kPlayerSwingImpactTime)
		{
			isAfterImpact_ = true;
			isImpactNow_ = true;
			body_->SetAnimationSpeed(DirectionConfig::kPlayerSwingAfterSpeed);
		}

		//待機は往復の今の秒にする
		if (state_ == State::Idle && !isClipMissing_)
		{
			idleTime_ += GetDeltaTime();
			body_->SetAnimationTime(GetIdleClipTime());
		}

		//移動と足場を壊すのは終わったら待機へ、ポーズは最後の姿勢のまま
		const bool isOnce = state_ == State::Jump || state_ == State::Swing;
		if (isOnce && (isClipMissing_ || body_->IsAnimationFinished()))
		{
			PlayIdle();
		}
	}

	//クリアのポーズが終わったか
	bool PlayerAnimation::IsPoseFinished() const
	{
		return state_ == State::Pose && (isClipMissing_ || body_->IsAnimationFinished());
	}
}
