#include "Clear.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Title/Title.h"
#include "../../Config/ClearConfig.h"
#include "../../Input/GameInput.h"

using namespace RyoEngine;

namespace App
{
	//カメラと空と雲の島とお城とプレイヤーとボスを用意する
	void Clear::Initialize()
	{
		Audio::PlayBGM(SoundConfig::kGameClear, SoundConfig::kBgmVolume);
		stage_.Initialize(ClearConfig::kWideEye, ClearConfig::kWideTarget);
		show_.Initialize();
		stage_.Initialize(ClearConfig::kWalkEye, ClearConfig::kWalkTarget, false);
		island_.Initialize(ClearConfig::kIsland);
		castle_.Initialize(ClearConfig::kCastle);
		show_.Initialize(castle_);
		transition_.Initialize(stage_.GetCamera());
	}

	//ACESとNearFadeを元に戻す
	void Clear::Finalize()
	{
		Audio::StopBGM(SoundConfig::kGameClear);
		stage_.Finalize();
	}

	//流れを進めて、お城がはじけ終わったらEnterかAでタイトルへ
	void Clear::Update()
	{
		const float deltaTime = GetDeltaTime();
		island_.Update(deltaTime);
		castle_.Update(deltaTime);
		show_.Update(deltaTime);
		Vector3 eye{};
		Vector3 target{};
		show_.GetShot(eye, target);
		stage_.LookAt(eye, target);
		stage_.Update(deltaTime);

		//演出の間と、お城がはじけ終わるまでは操作させない
		if (transition_.Update())
		{
			return;
		}
		if (show_.IsFinished() && GameInput::IsEnterTriggered())
		{
			RyoEngine::Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
			transition_.Start<Title>();
		}
	}

	//空とお城と雲の島とキャラと爆発と文字を描く
	void Clear::Draw()
	{
		stage_.Draw();
		castle_.Draw();
		island_.Draw();
		show_.Draw();

		//はじけ終わったら1920x1080が基準の画面の左寄りにタイトルへ戻るメニュー
		if (!transition_.IsBusy() && show_.IsFinished())
		{
			const float width = static_cast<float>(DirectXCommon::GetGameWidth());
			const float height = static_cast<float>(DirectXCommon::GetGameHeight());
			PrintText("GAME CLEAR", { width * 0.12f, height * 0.38f });
			PrintText("> BACK TO TITLE   ENTER / A", { width * 0.12f, height * 0.44f });
		}

		//いちばん手前に場面切り替えの積み木
		transition_.Draw();
	}
}
