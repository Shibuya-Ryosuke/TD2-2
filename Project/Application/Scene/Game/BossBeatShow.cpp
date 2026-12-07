#include "BossBeatShow.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/BossCoatConfig.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float clamped = std::clamp(t, 0.0f, 1.0f);
			return clamped * clamped * (3.0f - 2.0f * clamped);
		}
	}

	//白いフラッシュと画面のふちのキラキラを用意する
	void BossBeatShow::Initialize()
	{
		flash_.Initialize();
		edge_.Initialize();
		mode_ = Mode::None;
		hitCount_ = 0;
	}

	//白いフラッシュと画面のふちのキラキラを消していく
	void BossBeatShow::UpdateFlash(float deltaTime)
	{
		flash_.Update(deltaTime);
		edge_.Update(deltaTime);
	}

	//1発叩いて回数を数え、回数が進むほど強く画面のふちを光らせる
	void BossBeatShow::CountHit(bool isFinish)
	{
		using namespace BossBeatConfig;
		++hitCount_;
		if (isFinish)
		{
			edge_.Play(-1.0f, 1.0f, kEdgeFinishTime);
			return;
		}
		const float power = kEdgeBase + kEdgeGrow * static_cast<float>(hitCount_ - 1);
		edge_.Play(GetHitHue(), power, kEdgeTime);
	}

	//1発ごとに色相を進める
	float BossBeatShow::GetHitHue() const
	{
		const float hue = BossBeatConfig::kHueStep * static_cast<float>(std::max(hitCount_ - 1, 0));
		return hue - std::floor(hue);
	}

	//1発ごとに粒を増やす
	float BossBeatShow::GetHitRate() const
	{
		return 1.0f + BossBeatConfig::kHitEscalate * static_cast<float>(std::max(hitCount_ - 1, 0));
	}

	//1発ごとに揺れを強くする
	float BossBeatShow::GetHitShake() const
	{
		using namespace BossBeatConfig;
		return kHitShake + kHitShakeGrow * static_cast<float>(std::max(hitCount_ - 1, 0));
	}

	//いつもの映し方から、focusを画面のまん中にしてzoomの広さで寄る割合をrateにする
	void BossBeatShow::Zoom(StageCamera& camera, float zoom, float rate) const
	{
		const float smooth = Smooth(rate);
		const float base = camera.GetBaseOrthoSize();
		camera.SetFocusOffset(camera.GetCenteringOffset(focus_) * smooth);
		camera.SetOrthoSize(base + (base * zoom - base) * smooth);
	}

	//focusのボスへ寄って、コーティングが剥がれる演出を始める
	void BossBeatShow::BeginBreak(const Vector3& focus)
	{
		mode_ = Mode::Break;
		focus_ = focus;
		timer_ = 0.0f;
		pokeTimer_ = 0.0f;
		isBroken_ = false;
	}

	//寄って、ひびを走らせてピキッとさせ、一瞬止めてパリーン、ぷるぷるさせてから戻る
	BossBeatShow::BreakStep BossBeatShow::UpdateBreak(float deltaTime, StageCamera& camera)
	{
		using namespace BossCoatConfig;
		BreakStep step;
		if (mode_ != Mode::Break)
		{
			step.isDone = true;
			return step;
		}
		timer_ += deltaTime;

		//寄って、戻りの時間になったら戻す
		float zoomRate = timer_ / kBreakZoomTime;
		if (timer_ >= kBreakReturnStart)
		{
			zoomRate = 1.0f - (timer_ - kBreakReturnStart) / (kBreakEnd - kBreakReturnStart);
		}
		Zoom(camera, kBreakZoom, zoomRate);

		//ひびがだんだん全身に走り、ときどきピキッとなる
		if (!isBroken_)
		{
			step.crack = std::clamp((timer_ - kBreakCrackStart) / (kBreakCrackEnd - kBreakCrackStart), 0.0f, 1.0f);
			pokeTimer_ -= deltaTime;
			if (timer_ >= kBreakCrackStart && timer_ < kBreakCrackEnd && pokeTimer_ <= 0.0f)
			{
				pokeTimer_ = kCrackPokeInterval;
				step.isPoke = true;
			}
			if (timer_ >= kBreakTime)
			{
				isBroken_ = true;
				pokeTimer_ = 0.0f;
				step.isBreakNow = true;
				flash_.Play();
			}
			return step;
		}

		//割れたあとは「え…」とぷるぷる
		pokeTimer_ -= deltaTime;
		if (timer_ < kBreakReturnStart && pokeTimer_ <= 0.0f)
		{
			pokeTimer_ = kTrembleInterval;
			step.isTremble = true;
		}
		if (timer_ >= kBreakEnd)
		{
			camera.ResetShot();
			mode_ = Mode::None;
			step.isDone = true;
		}
		return step;
	}

	//最後の1発で、白く光ってスローにし、focusへ寄り始める
	void BossBeatShow::BeginFinish(const Vector3& focus)
	{
		mode_ = Mode::Finish;
		focus_ = focus;
		timer_ = 0.0f;
		flash_.Play();
	}

	//スローのままぐーっと寄って、決めた時間たったらtrue
	bool BossBeatShow::UpdateFinish(float deltaTime, StageCamera& camera)
	{
		using namespace BossBeatConfig;
		if (mode_ != Mode::Finish)
		{
			return true;
		}
		timer_ += deltaTime;
		Zoom(camera, kFinishZoom, timer_ / kFinishZoomTime);
		if (timer_ < kFinishTime)
		{
			return false;
		}
		camera.ResetShot();
		mode_ = Mode::None;
		return true;
	}

	//フィニッシュの間はスローの時の速さ
	float BossBeatShow::GetTimeRate() const
	{
		if (mode_ == Mode::Finish)
		{
			return BossBeatConfig::kFinishSlow;
		}
		return 1.0f;
	}
}
