#include "Title.h"
#include <algorithm>
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Game/Game.h"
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
		player_.Initialize();
		player_.Place(TitleConfig::kPlayer);
		castle_.Initialize(TitleConfig::kIntroCastle, CastleConfig::kGateClouds);
		gateIsland_.Initialize(TitleConfig::kIntroIsland);
		skyClouds_.Initialize(TitleConfig::kSkyClouds);
		road_.Initialize();
		intro_.Initialize();
		drop_.Initialize();
		fade_.Initialize(TitleConfig::kBlackTexture);
		skipGuide_.Initialize();

		//起動のロード画面から来たときだけ、黒から明ける
		fadeInTimer_ = -1.0f;
		if (isFadeInRequested_)
		{
			fadeInTimer_ = 0.0f;
			isFadeInRequested_ = false;
		}
		phase_ = Phase::Intro;
		isTransitionStarted_ = false;
		byeTimer_ = 0.0f;
		isQuitRequested_ = false;
		transition_.Initialize(stage_.GetCamera());
		titleUi_.Initialize(); //はじめるとやめるを読み込んで、調整をParamEditorに出す
		logo_.Initialize(); //タイトルロゴを読み込んで、位置と動きをParamEditorに出す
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
		//入城と歩いてくる間だけ「Aボタンでスキップ」を出す
		const bool canSkip = (phase_ == Phase::Intro && !intro_.IsSkipped()) || (phase_ == Phase::Road && drop_.IsWalking());
		if (canSkip)
		{
			skipGuide_.Show();
		}
		else
		{
			skipGuide_.Hide();
		}
		skipGuide_.Update(deltaTime);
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
		//歩いてくる途中にEnterかAを押したら、右で止まってぴょんと手前を向く所まで飛ばす
		bool isSkipped = false;
		if (drop_.IsWalking() && GameInput::IsEnterTriggered())
		{
			drop_.SkipEnter();
			isSkipped = true;
		}

		//待っている間だけ、はじめるとやめるを選べる。飛ばした押し方で、そのままはじめるにならないようにする
		const bool canChoose = !transition_.IsBusy() && drop_.IsWaiting() && !isSkipped;
		const TitleUi::Choice choice = titleUi_.Update(canChoose, deltaTime);
		logo_.Update(titleUi_.GetMotion(), deltaTime);
		if (choice == TitleUi::Choice::Start)
		{
			Audio::PlaySE(SoundConfig::kDecision, SoundConfig::kSeVolume);
			//ゲームと同じジャンプのアニメーションで、その場でぴょんと跳ぶ。着地してから道が崩れる
			drop_.StartJump();
			player_.PlayHopAnimation(TitleConfig::kStartJumpTime);
		}
		else if (choice == TitleUi::Choice::Quit)
		{
			//ばいばいしてから閉じる
			drop_.StartBye();
		}
		UpdateBye(deltaTime);
		drop_.Update(deltaTime);
		//着地した瞬間に、今までと同じように道が抜け始める
		if (drop_.ConsumeLanded())
		{
			drop_.Start(road_.Collapse(drop_.GetFeet()));
		}
		road_.Update(deltaTime);
		skyClouds_.Update(deltaTime);

		Vector3 feet{};
		float yaw = 0.0f;
		const RigPose pose = drop_.MakePose(feet, yaw);
		rig_.Apply(pose, feet, yaw, ShowcaseConfig::kPlayerScale);
		if (drop_.IsJumping())
		{
			//右へ1回転しながら跳んで、手前をまっすぐ向いて着地する
			player_.SetPosition(feet);
			player_.SnapPoseYaw(drop_.GetYaw());
			player_.UpdateVisuals();
		}
		Vector3 eye{};
		Vector3 target{};
		drop_.MakeCamera(eye, target);
		stage_.LookAt(eye, target);

		//落ちていくところで、チュートリアルから始まるゲームへ
		if (!isTransitionStarted_ && drop_.GetFallTime() >= TitleConfig::kTransitionDelay)
		{
			isTransitionStarted_ = true;
			Game::SetStartMode(Game::StartMode::Tutorial);
			transition_.Start<Game>();
		}
	}

	//ばいばいの最後に黒へ消えていき、消えきったらウィンドウを閉じたときと同じようにゲームを終わる
	void Title::UpdateBye(float deltaTime)
	{
		if (!drop_.IsWaving())
		{
			return;
		}
		byeTimer_ += deltaTime;
		fade_.SetAlpha((byeTimer_ - (TitleConfig::kByeTime - TitleConfig::kByeFadeTime)) / TitleConfig::kByeFadeTime);
		if (!isQuitRequested_ && byeTimer_ >= TitleConfig::kByeTime)
		{
			isQuitRequested_ = true;
			PostQuitMessage(0);
		}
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
		//跳んでいる間だけglbのプレイヤーで、ほかはパーツのプレイヤー
		if (drop_.IsJumping())
		{
			player_.Draw();
		}
		else
		{
			rig_.Draw();
		}

		//道の場面で止まってからタイトルの文字を出す
		if (phase_ == Phase::Road && !transition_.IsBusy() && (drop_.IsWaiting() || drop_.IsJumping() || drop_.IsStarted() || drop_.IsWaving()))
		{
			const float width = static_cast<float>(DirectXCommon::GetGameWidth());
			const float height = static_cast<float>(DirectXCommon::GetGameHeight());
			
			//はじめるとやめるは、出てくる動きと飛んでいく動きのときだけ自分で描く
			titleUi_.Draw();
			logo_.Draw(titleUi_.GetMotion());
		}

		//スキップの案内と暗転と、いちばん手前に場面切り替えの積み木
		//スキップの案内は、場面切り替えの積み木の上に出さない
		if (!transition_.IsBusy())
		{
			skipGuide_.Draw();
		}
		fade_.Draw();
		transition_.Draw();
	}
}
