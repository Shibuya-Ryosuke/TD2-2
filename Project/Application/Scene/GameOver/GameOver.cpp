#include "GameOver.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Title/Title.h"
#include "../Game/Game.h"
#include "../../Config/GameOverConfig.h"
#include "../../Config/ShowcaseConfig.h"
#include "../../Config/SkyConfig.h"
#include "../../Input/GameInput.h"

using namespace RyoEngine;

namespace App
{
	//カメラと空と足元の雲とプレイヤーと積み木を用意する
	void GameOver::Initialize()
	{
		Audio::PlayBGM(SoundConfig::kGameOver, SoundConfig::kBgmVolume);
		stage_.Initialize(GameOverConfig::kOverEye, GameOverConfig::kOverTarget);
		stage_.Initialize(GameOverConfig::kOverEye, GameOverConfig::kOverTarget, false);
		//いつもの雲を1つ大きく置き、平らな上の面にもこもこを描いて、ふちにいつもの雲を少し足す
		ground_ = Model::Create(SkyConfig::kCloudModel);
		ground_->SetShader(ShaderManager::Load(GameOverConfig::kGroundShader));
		ground_->SetCastShadow(false);
		ground_->SetScale(GameOverConfig::kGroundScale);
		ground_->SetRotate({ 0.0f, SkyConfig::kCloudFaceYawDeg, 0.0f });
		ground_->SetTranslate(GameOverConfig::kGroundPosition);
		ground_->TransferMatrix();
		edgeClouds_.Initialize(GameOverConfig::kEdgeClouds);
		bury_.Initialize();
		menuTimer_ = 0.0f;
		menu_.Initialize(false); //ゲームオーバーの絵を読み込んで、調整をParamEditorに出す
		transition_.Initialize(stage_.GetCamera());
	}

	//ACESを元に戻す
	void GameOver::Finalize()
	{
		Audio::StopBGM(SoundConfig::kGameOver);
		stage_.Finalize();
	}

	//埋もれる演出を進めて、埋もれたら選んだ方へ積み木で切り替える
	void GameOver::Update()
	{
		stage_.Update(GetDeltaTime());
		bury_.Update(GetDeltaTime());
		edgeClouds_.Update(GetDeltaTime());

		//演出の間と、埋もれてメニューが出るまでは操作させない
		if (transition_.Update())
		{
			return;
		}
		if (bury_.IsBuried())
		{
			menuTimer_ += GetDeltaTime();
		}
		if (menuTimer_ < GameOverConfig::kMenuDelay)
		{
			return;
		}
		const GameOverMenu::Choice choice = menu_.Update();
		if (choice == GameOverMenu::Choice::Retry)
		{
			//やり直しはチュートリアルを飛ばしてボス戦の最初から
			Game::SetStartMode(Game::StartMode::Battle);
			transition_.Start<Game>();
		}
		else if (choice == GameOverMenu::Choice::Title)
		{
			transition_.Start<Title>();
		}
	}

	//空と足元の雲と積み木とプレイヤーと文字を描く
	void GameOver::Draw()
	{
		stage_.Draw();
		ground_->Draw();
		edgeClouds_.Draw();
		bury_.Draw();

		//埋もれてから1920x1080が基準の画面の真ん中あたりにメニュー
		if (!transition_.IsBusy() && menuTimer_ >= GameOverConfig::kMenuDelay)
		{
			menu_.Draw();
		}

		//いちばん手前に場面切り替えの積み木
		transition_.Draw();
	}
}
