#include "Clear.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Title/Title.h"
#include "../Game/Game.h"
#include "../../Config/ClearConfig.h"
#include "../../Input/GameInput.h"

using namespace RyoEngine;

namespace App
{
	//カメラと空と積み木の道と奥の雲とお城とプレイヤーとボスを用意する
	void Clear::Initialize()
	{
		Audio::PlayBGM(SoundConfig::kGameClear, SoundConfig::kBgmVolume);
		stage_.Initialize(ClearConfig::kWalkEye, ClearConfig::kWalkTarget, false);
		road_.Initialize(RoadConfig::kClearRoad);
		backClouds_.Initialize(ClearConfig::kBackClouds);
		castle_.Initialize(ClearConfig::kCastle);
		show_.Initialize(castle_);
		transition_.Initialize(stage_.GetCamera());
		menu_.Initialize(true); //ゲームクリアの絵を読み込んで、調整をParamEditorに出す
	}

	//ACESとNearFadeを元に戻す
	void Clear::Finalize()
	{
		Audio::StopBGM(SoundConfig::kGameClear);
		stage_.Finalize();
	}

	//流れを進めて、お城がはじけ終わったらタイトルかリトライを選ぶ
	void Clear::Update()
	{
		const float deltaTime = GetDeltaTime();
		backClouds_.Update(deltaTime);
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
		if (!show_.IsFinished())
		{
			return;
		}
		//タイトルかリトライを選ぶ。決定の音はメニューが鳴らす
		const GameOverMenu::Choice choice = menu_.Update();
		if (choice == GameOverMenu::Choice::Title)
		{
			transition_.Start<Title>();
		}
		else if (choice == GameOverMenu::Choice::Retry)
		{
			//やり直しはチュートリアルを飛ばしてボス戦の最初から
			Game::SetStartMode(Game::StartMode::Battle);
			transition_.Start<Game>();
		}
	}

	//空とお城と積み木の道と奥の雲とキャラと爆発と文字を描く
	void Clear::Draw()
	{
		stage_.Draw();
		castle_.Draw();
		road_.Draw();
		backClouds_.Draw();
		show_.Draw();

		//はじけ終わったら1920x1080が基準の画面の左寄りにタイトルへ戻るメニュー
		if (!transition_.IsBusy() && show_.IsFinished())
		{
			menu_.Draw();
		}

		//いちばん手前に場面切り替えの積み木
		transition_.Draw();
	}
}
