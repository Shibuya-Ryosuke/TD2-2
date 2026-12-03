#include "Tutorial.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Game/Game.h"
#include "../Title/Title.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/TutorialConfig.h"
#include "../../Input/GameInput.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Light/SunLight.h"
#include "../Loading/LoadTimer.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//ヘッダーで前方宣言だけしているのでここで作って消す
	Tutorial::Tutorial() = default;
	Tutorial::~Tutorial() = default;

	//カメラとチュートリアルの床とプレイヤーを用意して、空から降らせる
	void Tutorial::Initialize()
	{
		//どこが重いかを見分けるため、区切りごとにかかった時間をログに出す
		LoadTimer timer;
		Audio::PlayBGM(SoundConfig::kGameScene, SoundConfig::kBgmVolume);
		timer.Log("Tutorial BGM");
		//最初に作ったカメラが自動でアクティブになる
		const uint32_t cameraIndex = CameraManager::CreateCamera<StageCamera>("Stage");
		camera_ = CameraManager::GetCamera<StageCamera>(cameraIndex);

		//ゲームシーンと同じ見た目にする
		nearFade_.Disable();
		toneMap_.Apply();
		SunLight::Apply();

		player_ = std::make_unique<Player>();
		player_->Initialize();
		timer.Log("Tutorial Player");
		boss_ = std::make_unique<Boss>();
		boss_->Initialize();
		boss_->SetActive(false);
		timer.Log("Tutorial Boss");
		direction_.Initialize(camera_);
		sky_.Initialize();
		clouds_.Initialize(); //背景に浮かぶ雲を用意する
		cover_.Initialize(0.0f);
		health_.Reset();
		pauseMenu_.Initialize(); //ポーズの絵を読み込んで、調整をParamEditorに出す
		//チュートリアルではHP類は出さず、操作方法だけ出す
		gameUi_.Initialize();
		gameUi_.SetShowStatus(false);
		gameUi_.SetShowControls(false);
		gameUi_.FinishFade();
		timer.Log("Tutorial 演出と空とUI");

		//1層目の上のチュートリアルの床のまん中へ、空から降ってくる
		floors_.StartTutorial();
		timer.Log("Tutorial 床");
		Floor& floor = floors_.GetCurrent();
		camera_->SetFloorHeight(floor.GetHeight());
		camera_->ResetShot();
		start_ = floor.GetCellCenter({ TutorialConfig::kStartX, TutorialConfig::kStartZ });
		player_->Place(start_);
		player_->SetPosition(start_ + Vector3{ 0.0f, TutorialConfig::kIntroHeight, 0.0f });
		player_->SetPose(PlayerPose::Kind::Flail);
		player_->SetVisible(false);
		phase_ = Phase::Intro;
		timer_ = 0.0f;
		breakCount_ = 0;
		isHandedOver_ = false;
		ApplyIntroCamera(0.0f);
		UpdateVisuals();
		//タイトルから来たら画面を覆っていた積み木を落とす
		transition_.Initialize(camera_);
		timer.Log("Tutorial 残り");
	}

	//シーンを出るとき。ゲームシーンへ落ちていくときは音楽をそのまま続ける
	void Tutorial::Finalize()
	{
		if (!isHandedOver_)
		{
			Audio::StopBGM(SoundConfig::kGameScene);
		}
		//ほかのシーンのために元に戻す
		camera_->ResetShot();
		nearFade_.Restore();
		toneMap_.Restore();
	}

	//場面ごとに進める。ポーズできるのは動ける間だけ
	void Tutorial::Update()
	{
		//入力を読まなかったフレームは、操作方法のラベルを押していないことにする
		uiCommand_ = {};
		//場面切り替えの間は操作も止める
		if (transition_.Update() || isHandedOver_)
		{
			UpdateVisuals();
			return;
		}
		const float deltaTime = std::min(GetDeltaTime(), 0.1f);
		const bool canPause = phase_ == Phase::Play || phase_ == Phase::Rescue;
		if (canPause && pauseMenu_.IsOpen())
		{
			UpdatePause();
			UpdateVisuals();
			return;
		}
		if (canPause && GameInput::IsPauseTriggered())
		{
			pauseMenu_.Open();
			Audio::SetBGMVolume(SoundConfig::kGameScene, SoundConfig::kPausedBgmVolume);
			UpdateVisuals();
			return;
		}

		timer_ += deltaTime;
		if (phase_ == Phase::Intro)
		{
			UpdateIntro(deltaTime);
		}
		else if (phase_ == Phase::Play)
		{
			UpdatePlay(deltaTime);
		}
		else if (phase_ == Phase::Rescue)
		{
			floors_.GetCurrent().Tick(deltaTime);
			//戻ったら、決まった数を壊していれば床が揺れるのを待つ所から
			if (launch_.Update(deltaTime, *player_, floors_.GetCurrent(), direction_))
			{
				phase_ = Phase::Play;
				if (breakCount_ >= TutorialConfig::kBreakCount)
				{
					phase_ = Phase::Rumble;
					timer_ = 0.0f;
					isCollapsing_ = false;
				}
			}
		}
		else if (phase_ == Phase::Rumble)
		{
			UpdateRumble(deltaTime);
		}
		else
		{
			UpdateFall(deltaTime);
		}
		cover_.Update(deltaTime);
		UpdateVisuals();
	}

	//ポーズメニューで選んだものに合わせて戻るかシーンを変える
	void Tutorial::UpdatePause()
	{
		PauseMenu::Choice choice = pauseMenu_.Update();
		//TABかメニューボタンでもチュートリアルにもどる
		if (GameInput::IsPauseTriggered())
		{
			Audio::PlaySE(SoundConfig::kCancel, SoundConfig::kSeVolume);
			choice = PauseMenu::Choice::Resume;
		}
		if (choice == PauseMenu::Choice::None)
		{
			return;
		}
		pauseMenu_.Close();
		Audio::SetBGMVolume(SoundConfig::kGameScene, SoundConfig::kBgmVolume);
		if (choice == PauseMenu::Choice::Title)
		{
			transition_.Start<Title>();
		}
		else if (choice == PauseMenu::Choice::Retry)
		{
			transition_.Start<Tutorial>();
		}
	}

	//見た目を確定する
	void Tutorial::UpdateVisuals()
	{
		//雲の下へ落ちる間は落ちる線を出し、揺れはカメラに渡す
		direction_.Update(health_, phase_ == Phase::Fall, *player_, *boss_, floors_.GetCurrent());
		camera_->SetShakeOffset(direction_.GetShakeOffset());
		action_.UpdatePreview(floors_.GetCurrent(), *player_, phase_ == Phase::Play);
		//操作方法は動ける間だけ出して、決まった数を壊すまで「おとす」を光らせる
		gameUi_.SetShowControls(phase_ == Phase::Play || phase_ == Phase::Rescue);
		gameUi_.SetBreakHint(breakCount_ < TutorialConfig::kBreakCount);
		gameUi_.SetInput(uiCommand_);
		gameUi_.Update(health_, *boss_, GetDeltaTime());
		floors_.UpdateVisuals();
		player_->UpdateVisuals();
		sky_.Update(*camera_);
		clouds_.Update(*camera_);
	}

	//床とキャラといわなだれと操作方法を描く
	void Tutorial::Draw()
	{
		sky_.Draw();
		clouds_.Draw();
		direction_.DrawBackground();
		floors_.Draw();
		player_->Draw();
		//いちばん手前に場面切り替えの積み木
		transition_.Draw();
		//雲を抜ける白と操作方法とポーズ
		cover_.Draw();
		gameUi_.Draw();
		if (!transition_.IsBusy())
		{
			pauseMenu_.Draw();
		}
	}
}
