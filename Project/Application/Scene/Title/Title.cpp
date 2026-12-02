#include "Title.h"
#include <algorithm>
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Game/Game.h"
#include "../Tutorial/Tutorial.h"
#include "../../Config/TitleConfig.h"
#include "../../Config/ShowcaseConfig.h"
#include "../../Input/GameInput.h"

using namespace RyoEngine;

namespace App
{
	//カメラと空とお城と雲の道と積み木の道とプレイヤーと暗転を用意して、入城から始める
	void Title::Initialize()
	{
		Audio::PlayBGM(SoundConfig::kGameTitle, SoundConfig::kBgmVolume);
		stage_.Initialize(TitleConfig::kEye, TitleConfig::kTarget, false);
		rig_.Initialize();
		castle_.Initialize(TitleConfig::kIntroCastle, CastleConfig::kGateClouds);
		gateIsland_.Initialize(TitleConfig::kIntroIsland);
		skyClouds_.Initialize(TitleConfig::kSkyClouds);
		road_.Initialize();
		intro_.Initialize();
		drop_.Initialize();
		fade_.Initialize(TitleConfig::kBlackTexture);

		//起動のロード画面から来たときだけ、黒から明ける
		fadeInTimer_ = -1.0f;
		if (isFadeInRequested_)
		{
			fadeInTimer_ = 0.0f;
			isFadeInRequested_ = false;
		}
		phase_ = Phase::Intro;
		isTransitionStarted_ = false;
		transition_.Initialize(stage_.GetCamera());
		titleUi_.Initialize(); //はじめるとやめるを読み込んで、調整をParamEditorに出す
		UpdateIntro(0.0f);
	}

	//ACESとNearFadeを元に戻す
	void Title::Finalize()
	{
		Audio::StopBGM(SoundConfig::kGameTitle);
		stage_.Finalize();
	}

	//入城と暗転、道を歩いてきて待つ、スタートで落ちてボス戦へ
	void Title::Update()
	{
		//重い読み込みのあとの長い1フレームで入城が先へ飛ばないように、進む秒数を抑える
		const float deltaTime = std::min(GetDeltaTime(), TitleConfig::kMaxDeltaTime);
		if (phase_ == Phase::Intro)
		{
			UpdateIntro(deltaTime);
		}
		else
		{
			UpdateRoad(deltaTime);
		}
		stage_.Update(deltaTime);
		transition_.Update();
	}

	//入城を進めてEnterかAで飛ばし、真っ黒のまま待ち終わったら、黒を一瞬で消して道の場面へ切り替える
	void Title::UpdateIntro(float deltaTime)
	{
		if (GameInput::IsEnterTriggered())
		{
			intro_.Skip();
		}
		intro_.Update(deltaTime);
		castle_.Update(deltaTime);
		gateIsland_.Update(deltaTime);

		Vector3 feet{};
		float yaw = 0.0f;
		const RigPose pose = intro_.MakePose(feet, yaw);
		rig_.Apply(pose, feet, yaw, ShowcaseConfig::kPlayerScale);
		Vector3 eye{};
		Vector3 target{};
		intro_.MakeCamera(eye, target);
		stage_.LookAt(eye, target);
		//黒から明けるのと、門で暗くなるのの濃い方にする
		float fadeIn = 0.0f;
		if (fadeInTimer_ >= 0.0f)
		{
			fadeInTimer_ += deltaTime;
			fadeIn = 1.0f - fadeInTimer_ / TitleConfig::kLoadFadeInTime;
		}
		fade_.SetAlpha(std::max(intro_.GetFadeAlpha(), fadeIn));

		if (intro_.IsFinished())
		{
			phase_ = Phase::Road;
			fade_.SetAlpha(0.0f);
			UpdateRoad(0.0f);
		}
	}

	//道を歩いてきて待ち、EnterかAで足元がガタガタして壊れ、落ちていくところで場面切り替えの積み木がふさぐ
	void Title::UpdateRoad(float deltaTime)
	{
		//待っている間だけ、はじめるとやめるを選べる
		const bool canChoose = !transition_.IsBusy() && drop_.IsWaiting();
		const TitleUi::Choice choice = titleUi_.Update(canChoose, deltaTime);
		if (choice == TitleUi::Choice::Start)
		{
			Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
			drop_.Start(road_.Collapse(drop_.GetFeet()));
		}
		else if (choice == TitleUi::Choice::Quit)
		{
			//ウィンドウを閉じたときと同じようにゲームを終わる
			PostQuitMessage(0);
		}
		drop_.Update(deltaTime);
		road_.Update(deltaTime);
		skyClouds_.Update(deltaTime);

		Vector3 feet{};
		float yaw = 0.0f;
		const RigPose pose = drop_.MakePose(feet, yaw);
		rig_.Apply(pose, feet, yaw, ShowcaseConfig::kPlayerScale);
		Vector3 eye{};
		Vector3 target{};
		drop_.MakeCamera(eye, target);
		stage_.LookAt(eye, target);

		//チュートリアルはいったんお休みなので、ボス戦の最初へ
		if (!isTransitionStarted_ && drop_.GetFallTime() >= TitleConfig::kTransitionDelay)
		{
			isTransitionStarted_ = true;
			Game::SetStartMode(Game::StartMode::Battle);
			transition_.Start<Game>();
		}

		////落ちていくところで、チュートリアルへ。タイトルから来たことを伝えて落下の導入から始める
		//if (!isTransitionStarted_ && drop_.GetFallTime() >= TitleConfig::kTransitionDelay)
		//{
		//	isTransitionStarted_ = true;
		//	Tutorial::EnterFromTitle();
		//	transition_.Start<Tutorial>();
		//}
	}

	//今の場面のものとプレイヤーと文字と暗転を描く
	void Title::Draw()
	{
		stage_.Draw();
		if (phase_ == Phase::Intro)
		{
			castle_.Draw();
			gateIsland_.Draw();
		}
		else
		{
			skyClouds_.Draw();
			road_.Draw();
		}
		rig_.Draw();

		//道の場面で止まってからタイトルの文字を出す
		if (phase_ == Phase::Road && !transition_.IsBusy() && (drop_.IsWaiting() || drop_.IsStarted()))
		{
			const float width = static_cast<float>(DirectXCommon::GetGameWidth());
			const float height = static_cast<float>(DirectXCommon::GetGameHeight());
			PrintText("ASHIBA GA OCHIRU GAME", { width * 0.08f, height * 0.12f });
			//待っている間ははじめるとやめるを出す
			if (drop_.IsWaiting())
			{
				titleUi_.Draw();
			}
		}

		//暗転と、いちばん手前に場面切り替えの積み木
		fade_.Draw();
		transition_.Draw();
	}
}
