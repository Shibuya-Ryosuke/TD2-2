#include "GameDirection.h"
#include "../Object/Player/PlayerHealth.h"
#include "../Object/Player/Player.h"
#include "../Object/Boss/Boss.h"
#include "../Stage/Floor/Floor.h"
#include "../Config/DirectionConfig.h"
#include "../Config/RubbleConfig.h"
#include "../Camera/StageCamera.h"
#include <algorithm>

namespace App
{
	//ポストエフェクトとお城のがれきを用意して、がれきを降らせる画面のカメラを覚える
	void GameDirection::Initialize(const StageCamera* camera)
	{
		camera_ = camera;
		rubble_.Initialize();
		rubbleTimer_ = -1.0f;
		lastBrokenLevel_ = 0.0f;
		diveBlur_.Initialize();
		fallLines_.Initialize();
		damage_.Initialize();
		footDust_.Initialize();
		isDiving_ = false;
		lastHearts_ = -1;
		wasBossJumping_ = false;
	}

	//HPと落ちているかと着地を見て演出を進める
	void GameDirection::Update(const PlayerHealth& health, bool isFalling, const Player& player, const Boss& boss, Floor& floor)
	{
		//HPが減ったら画面のふちを赤く光らせて揺らす
		const int32_t hearts = health.GetHearts();
		if (lastHearts_ >= 0 && hearts < lastHearts_)
		{
			damage_.Play();
			shake_.Play(DirectionConfig::kDamageShakePower);
		}
		lastHearts_ = hearts;
		damage_.Update();

		//怒りが上がったハンマーが当たるころに、今の床のふちの外へお城のいわなだれを起こして揺らす
		const float deltaTime = RyoEngine::GetDeltaTime();
		if (rubbleTimer_ >= 0.0f)
		{
			rubbleTimer_ -= deltaTime;
			if (rubbleTimer_ < 0.0f && camera_ != nullptr)
			{
				rubble_.Burst(*camera_, floor, rubbleLevel_);
				shake_.Play(RubbleConfig::kShakeMin + (RubbleConfig::kShakeMax - RubbleConfig::kShakeMin) * rubbleLevel_);
			}
		}
		rubble_.Update(deltaTime);
		shakeOffset_ = shake_.Update(deltaTime);

		//層を降りている間だけ落ちる線を出し、ボスが落ちた穴へ飛びこんで落ちる間は外をぼかす
		diveBlur_.Update(isDiving_);
		fallLines_.Update(isFalling);

		//床の上を歩いたら、足もとから小さなほこりを立てる
		footDust_.Update(player.GetPosition(), player.IsGrounded() && !player.IsJumping(), RyoEngine::GetScaleTime());

		//プレイヤーが着地した足元のマスをぷるるんと揺らす
		const float playerLanding = player.GetLandingPower();
		if (playerLanding > 0.0f)
		{
			floor.Jiggle(floor.GetCellAt(player.GetPosition()), std::min(playerLanding, DirectionConfig::kJigglePlayerMax));
		}

		//ボスが跳び終わったら足元のマスを大きめに揺らす
		const bool isBossJumping = boss.IsJumping();
		if (wasBossJumping_ && !isBossJumping && boss.IsActive())
		{
			floor.Jiggle(floor.GetCellAt(boss.GetPosition()), DirectionConfig::kJiggleBossPower);
		}
		wasBossJumping_ = isBossJumping;
	}

	//床を壊して怒りの段階が上がったときだけ、ハンマーが当たるころにお城のがれきを降らせる
	void GameDirection::OnFloorBroken(float level)
	{
		if (level > lastBrokenLevel_)
		{
			rubbleTimer_ = DirectionConfig::kSwingImpactDelay;
			rubbleLevel_ = level;
		}
		lastBrokenLevel_ = level;
	}

	//床のふちの外をなだれ落ちるがれきを描く
	void GameDirection::DrawBackground()
	{
		rubble_.Draw();
	}

	//キャラより後に、歩いた足もとのほこりを描く
	void GameDirection::DrawFront()
	{
		footDust_.Draw();
	}
}
