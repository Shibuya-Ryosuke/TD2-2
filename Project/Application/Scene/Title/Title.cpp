#include "Title.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Tutorial/Tutorial.h"
#include "../../Config/TitleConfig.h"
#include "../../Input/GameInput.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//ゆっくり始まってゆっくり止まる進み具合
		float Smooth(float t)
		{
			const float c = std::clamp(t, 0.0f, 1.0f);
			return c * c * (3.0f - 2.0f * c);
		}

		//aからbへtだけ近づけた位置
		Vector3 Mix(const Vector3& a, const Vector3& b, float t)
		{
			return a + (b - a) * t;
		}
	}

	//カメラと空と雲の島とお城とプレイヤーを用意する
	void Title::Initialize()
	{
		Audio::PlayBGM(SoundConfig::kGameTitle, SoundConfig::kBgmVolume);
		stage_.Initialize(TitleConfig::kEye, TitleConfig::kTarget);
		stage_.Initialize(TitleConfig::kEye, TitleConfig::kTarget, false);
		island_.Initialize(TitleConfig::kIsland, SkyConfig::kRoadShader);
		castle_.Initialize(TitleConfig::kCastle);
		drop_.Initialize();
		isTransitionStarted_ = false;
		transition_.Initialize(stage_.GetCamera());
	}

	//ACESとNearFadeを元に戻す
	void Title::Finalize()
	{
		Audio::StopBGM(SoundConfig::kGameTitle);
		stage_.Finalize();
	}

	//EnterかAで雲の道を歩き始めて、こけた所の雲の穴から落ちていくところで場面切り替えへ
	void Title::Update()
	{
		const float deltaTime = GetDeltaTime();
		drop_.Update(deltaTime);
		island_.SetHole(drop_.GetHoleCenter(), drop_.GetHoleRadius());
		island_.Update(deltaTime);
		castle_.Update(deltaTime);
		UpdateCamera();
		stage_.Update(deltaTime);

		//演出の間は操作させない
		if (transition_.Update())
		{
			return;
		}
		if (!drop_.IsStarted())
		{
			if (GameInput::IsEnterTriggered())
			{
				RyoEngine::Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
				drop_.Start();
			}
			return;
		}

		//落ちていくところで場面切り替えの積み木がふさぐ
		if (!isTransitionStarted_ && drop_.GetStartTime() >= TitleDrop::GetFallStartTime() + TitleConfig::kTransitionDelay)
		{
			isTransitionStarted_ = true;
			transition_.Start(&Tutorial::EnterFromTitle);
		}
	}

	//待つのは引き、歩き始めたら雲の道の外の横から追い、落ち始めたら同じ横から少し遅れて下りて見下ろしていく
	void Title::UpdateCamera()
	{
		Vector3 eye = TitleConfig::kEye;
		Vector3 target = TitleConfig::kTarget;
		if (drop_.IsStarted())
		{
			using namespace TitleConfig;
			const Vector3 up = { 0.0f, 1.0f, 0.0f };
			const Vector3& forward = drop_.GetWalkDirection();
			const Vector3 right = { forward.z, 0.0f, -forward.x };

			//歩く向きの右から見るので、プレイヤーは画面の右へ歩いていく
			const Vector3& feet = drop_.GetFeet();
			Vector3 ground = feet;
			ground.y = 0.0f;
			Vector3 sideEye = ground + right * kSideDistance + up * kSideUp;
			const Vector3 sideTarget = feet + forward * kSideLead + up * kSideLook;
			sideEye.y += std::min(feet.y, 0.0f) * kFallFollowRatio;
			const float side = Smooth(drop_.GetStartTime() / kSideBlendTime);
			eye = Mix(eye, sideEye, side);
			target = Mix(target, sideTarget, side);
		}
		stage_.LookAt(eye, target);
	}

	//空とお城と雲の島とプレイヤーと文字を描く
	void Title::Draw()
	{
		stage_.Draw();
		castle_.Draw();
		island_.Draw();
		drop_.Draw();

		if (!transition_.IsBusy())
		{
			const float width = static_cast<float>(DirectXCommon::GetGameWidth());
			const float height = static_cast<float>(DirectXCommon::GetGameHeight());
			PrintText("ASHIBA GA OCHIRU GAME", { width * 0.08f, height * 0.12f });
			if (!drop_.IsStarted())
			{
				PrintText("PRESS ENTER / A", { width * 0.08f, height * 0.17f });
			}
		}

		//いちばん手前に場面切り替えの積み木
		transition_.Draw();
	}
}
