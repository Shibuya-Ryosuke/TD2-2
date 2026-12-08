#pragma once
#include <RyoEngine.h>
#include "TitleIntro.h"
#include "TitleDrop.h"
#include "../../Object/Tsumiki/TsumikiRoad.h"
#include "../Showcase/ShowcaseStage.h"
#include "../../Object/Player/Rig/PlayerRig.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Sky/CloudIsland.h"
#include "../../Stage/Sky/FloatingCastle.h"
#include "../../Direction/Screen/BlackFade.h"
#include "../../Direction/Screen/SkipGuide.h"
#include "../../Direction/Transition/BlockTransition.h"
#include "../../UI/TitleUi.h"
#include "../../UI/TitleLogo.h"

namespace App
{
	//起動したらプレイヤーが大きいお城の門へ入っていって暗転し、積み木の道を左から歩いてきて待ち、スタートで足元が壊れて落ちていくところで場面切り替えにつながるタイトルシーン
	class Title : public RyoEngine::BaseScene
	{
	public:
		Title() = default;
		~Title() override = default;

		Title(const Title&) = delete;
		Title& operator=(const Title&) = delete;

		void Initialize() override; //カメラと空とお城と雲の道と積み木の道とプレイヤーと暗転を用意して、入城から始める
		void Update() override; //入城と暗転、道を歩いてきて待つ、スタートで落ちてボス戦へ
		void Draw() override; //今の場面のものとプレイヤーと文字と暗転を描く
		void Finalize() override; //ACESとNearFadeを元に戻す

		//次に始まるタイトルを、黒から入城が見えてくるようにする
		static void RequestFadeIn() { isFadeInRequested_ = true; }

	private:
		//今どの場面か
		enum class Phase
		{
			Intro, //お城の門へ入っていって暗転する
			Road, //積み木の道を歩いてきて待ち、スタートで落ちる
		};

		void UpdateIntro(float deltaTime); //入城を進めて、真っ黒になったら道の場面へ切り替える
		void UpdateRoad(float deltaTime); //道の場面を進めて、落ちていくところで場面切り替えを始める
		void UpdateBye(float deltaTime); //ばいばいの最後に黒へ消えて、ゲームを閉じる

		ShowcaseStage stage_; //カメラと空
		PlayerRig rig_; //プレイヤー
		Player player_; //はじめるでゲームと同じジャンプのアニメーションをするglbのプレイヤー
		FloatingCastle castle_; //入城の大きいお城
		CloudIsland gateIsland_; //お城の門までの雲の道
		CloudIsland skyClouds_; //タイトル画面のまわりの空の雲
		TsumikiRoad road_; //タイトル画面の積み木の道
		TitleIntro intro_; //入城の流れ
		TitleDrop drop_; //道を歩いてきて待ち、落ちる流れ
		BlackFade fade_; //暗転
		SkipGuide skipGuide_; //入城と歩いてくる間に出す「Aボタンでスキップ」
		BlockTransition transition_; //場面切り替えの積み木
		TitleUi titleUi_; //はじめるとやめる
		TitleLogo logo_; //タイトルロゴ
		Phase phase_ = Phase::Intro;
		bool isTransitionStarted_ = false; //場面切り替えを始めたか
		float byeTimer_ = 0.0f; //ばいばいを始めてからの秒数
		bool isQuitRequested_ = false; //ゲームを閉じるのを頼んだか
		float fadeInTimer_ = -1.0f; //黒から明け始めてからの秒数で、明けないときはマイナス
		static inline bool isFadeInRequested_ = false; //次のタイトルを黒から明けるか
	};
}
