#include "Clear.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Title/Title.h"
#include "../Game/Game.h"
#include "../../Config/ClearConfig.h"
#include "../../Input/GameInput.h"
#include "RankingTable.h"

using namespace RyoEngine;

namespace App
{
	//カメラと空と積み木の道と奥の雲とお城とプレイヤーとボスを用意する
	void Clear::Initialize()
	{
		hasPlayedBlastSound_ = false;
		hasStartedBgm_ = false;
		stage_.Initialize(ClearConfig::kWalkEye, ClearConfig::kWalkTarget, false);
		road_.Initialize(RoadConfig::kClearRoad);
		backClouds_.Initialize(ClearConfig::kBackClouds);
		castle_.Initialize(ClearConfig::kCastle);
		//ボスをやっつけたあとなので、お城の旗をプレイヤーの顔にする
		castle_.SetPlayerFlag(true);
		show_.Initialize(castle_);
		transition_.Initialize(stage_.GetCamera());
		menu_.Initialize(true); //ゲームクリアの絵を読み込んで、調整をParamEditorに出す

		//ゲームで測ったクリアタイムを1回だけランキングに入れて保存する。測っていなければ自分のタイムは出さない
		int32_t myTime = -1;
		int32_t rank = RankingTable::kNoRank;
		RankingTable::Load();
		if (RankingTable::HasLastTime())
		{
			myTime = RankingTable::GetLastTime();
			rank = RankingTable::Add(myTime);
			RankingTable::ForgetLastTime();
		}
		ranking_.Initialize(RankingTable::GetTimes(), myTime, rank);
	}

	//ACESとNearFadeを元に戻す
	void Clear::Finalize()
	{
		if (hasPlayedBlastSound_)
		{
			Audio::StopBGM(SoundConfig::kClearBlast);
		}
		if (hasStartedBgm_)
		{
			Audio::StopBGM(SoundConfig::kGameClear);
		}
		stage_.Finalize();
	}

	//流れを進めて、お城がはじけ終わったらタイトルかリトライを選ぶ
	void Clear::Update()
	{
		const float deltaTime = GetDeltaTime();
		backClouds_.Update(deltaTime);
		castle_.Update(deltaTime);
		show_.Update(deltaTime);
		//遠くのお城の爆発音を半分の音量で鳴らし、再生が終わってからクリアBGMを流す
		if (show_.HasBlasted() && !hasPlayedBlastSound_)
		{
			Audio::PlayBGM(SoundConfig::kClearBlast, SoundConfig::kSeVolume * 0.5f, false);
			hasPlayedBlastSound_ = true;
		}
		else if (hasPlayedBlastSound_ && !hasStartedBgm_ && !menu_.IsDecided() && !Audio::IsBGMPlaying(SoundConfig::kClearBlast))
		{
			Audio::PlayBGM(SoundConfig::kGameClear, SoundConfig::kBgmVolume);
			hasStartedBgm_ = true;
		}
		Vector3 eye{};
		Vector3 target{};
		show_.GetShot(eye, target);
		stage_.LookAt(eye, target);
		stage_.Update(deltaTime);
		//はじけ終わったらランキングもメニューと一緒に出し、メニューを選んだらメニューと一緒に飛んでいく
		if (show_.IsFinished())
		{
			ranking_.Appear();
		}
		if (menu_.IsDecided())
		{
			ranking_.Leave();
		}
		ranking_.Update(deltaTime, *stage_.GetCamera());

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
		ranking_.DrawPops();

		//はじけ終わったら1920x1080が基準の画面の左寄りにタイトルへ戻るメニュー、右寄りにランキング
		if (!transition_.IsBusy() && show_.IsFinished())
		{
			menu_.Draw();
			ranking_.Draw();
		}

		//いちばん手前に場面切り替えの積み木
		transition_.Draw();
	}
}
