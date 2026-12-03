#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include "PlayerLaunch.h"
#include "TutorialCollapse.h"
#include "../Game/PauseMenu.h"
#include "../Game/PlayerAction.h"
#include "../../Stage/Floor/LayerFloors.h"
#include "../../Stage/Sky/SkyClouds.h"
#include "../../Stage/Sky/SkyDome.h"
#include "../../Object/Player/PlayerHealth.h"
#include "../../Camera/NearFadeSwitch.h"
#include "../../Direction/Screen/CloudCover.h"
#include "../../Direction/Screen/ToneMapSwitch.h"
#include "../../Direction/Transition/BlockTransition.h"
#include "../../Direction/GameDirection.h"
#include "../../UI/GameUi.h"

namespace App
{
	class Player;
	class Boss;
	class StageCamera;

	//タイトルのあと、プレイヤーが空から降ってきて足場を壊し、壊しすぎて床が全部抜けて雲の下へ落ちていくシーン
	//雲で画面が白くおおわれた瞬間に、場面切り替えの演出なしでゲームシーンへ切り替える
	class Tutorial : public RyoEngine::BaseScene
	{
	public:
		Tutorial(); //PlayerとBossを作る
		~Tutorial() override;

		Tutorial(const Tutorial&) = delete;
		Tutorial& operator=(const Tutorial&) = delete;

		void Initialize() override; //カメラとチュートリアルの床とプレイヤーを用意して、空から降らせる
		void Update() override; //ポーズとチュートリアルを進めて、落ちきったらゲームシーンへ
		void Draw() override; //床とキャラといわなだれと操作方法を描く
		void Finalize() override; //シーンを出るときにエンジンの設定を戻す

	private:
		//今の場面
		enum class Phase
		{
			Intro, //空から降ってきて尻もち
			Play, //動いて足場を壊す
			Rescue, //穴に落ちたので下からはね返されて戻る
			Rumble, //壊しすぎて床全部が揺れ、外から抜けていく
			Fall, //足元が抜けて雲の下へ落ちていく
		};

		void UpdateIntro(float deltaTime); //空からじたばた降ってきて尻もちをつき、カメラを戻す
		void ApplyIntroCamera(float pullBack); //降ってくるプレイヤーを近くで追い、pullBackの割合でいつもの映し方へ戻す
		void UpdatePlay(float deltaTime); //動いて足場を壊し、決まった数を壊したら床が揺れ始める
		void UpdateRumble(float deltaTime); //立って壊した足場が落ちきるのを待ってから床全部を揺らして抜き、足元が抜けたら落ちる
		bool IsSettled() const; //プレイヤーが足場の上に立ってハンマーをしまい、崩れる予定の足場が残っていないか
		void UpdateFall(float deltaTime); //雲の下へ落ちていき、白くおおわれたらゲームシーンへ
		void UpdatePause(); //ポーズメニューで選んだものに合わせて戻るかシーンを変える
		void UpdateVisuals(); //見た目を確定する
		RyoEngine::Vector3 FindRescueTarget() const; //穴に落ちたときに戻す、降ってきた所にいちばん近い床

		LayerFloors floors_; //チュートリアルの床
		std::unique_ptr<Player> player_{};
		std::unique_ptr<Boss> boss_{}; //出さないが、画面の演出とUIに渡す
		StageCamera* camera_ = nullptr; //持ち主はCameraManager
		SkyDome sky_; //背景の天球
		SkyClouds clouds_; //背景に浮かぶ雲
		PlayerAction action_; //プレイヤーの向きと正面の1マスを崩すと移動
		PlayerHealth health_; //画面の演出に渡すだけでチュートリアルでは減らない
		PlayerLaunch launch_; //穴に落ちたときに下からはね返して戻す
		TutorialCollapse collapse_; //床全部が揺れて抜ける

		Phase phase_ = Phase::Intro;
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		int32_t breakCount_ = 0; //壊した足場の数
		bool isCollapsing_ = false; //床全部が揺れて抜け始めたか
		RyoEngine::Vector3 start_{}; //降ってくる所
		float fallSpeed_ = 0.0f; //雲の下へ落ちる速さ
		float spin_ = 0.0f; //じたばた落ちながら回った度
		bool isHandedOver_ = false; //ゲームシーンへ切り替えたか

		PauseMenu pauseMenu_; //TABかメニューボタンで開くポーズメニュー
		NearFadeSwitch nearFade_; //チュートリアル中だけNearFadeを切る
		ToneMapSwitch toneMap_; //チュートリアル中だけACESを切り替える
		BlockTransition transition_; //場面切り替えの積み木
		GameDirection direction_; //画面の演出と揺れといわなだれ
		CloudCover cover_; //雲を抜けるときの白
		GameUi gameUi_; //チュートリアルでは操作方法だけ出す
		PlayerCommand uiCommand_{}; //このフレームのプレイヤーの入力。操作方法のラベルに使う
	};
}
