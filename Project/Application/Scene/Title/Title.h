#pragma once
#include <RyoEngine.h>
#include "TitleDrop.h"
#include "../Showcase/ShowcaseStage.h"
#include "../../Stage/Sky/CloudIsland.h"
#include "../../Stage/Sky/FloatingCastle.h"
#include "../../Direction/Transition/BlockTransition.h"

namespace App
{
	//雲の島でハンマーをかついだプレイヤーが待っていて、スタートで右奥のお城へスキップし、ふちでつるっと落ちて場面切り替えにつながるタイトルシーン
	class Title : public RyoEngine::BaseScene
	{
	public:
		Title() = default;
		~Title() override = default;

		Title(const Title&) = delete;
		Title& operator=(const Title&) = delete;

		void Initialize() override; //カメラと空と雲の島とお城とプレイヤーを用意する
		void Update() override; //EnterかAでお城へ歩き始めて、落ちたらチュートリアルへ
		void Draw() override; //空とお城と雲の島とプレイヤーと文字を描く
		void Finalize() override; //ACESとNearFadeを元に戻す

	private:
		void UpdateCamera(); //待つのは引き、歩くのは斜め後ろから追い、落ちたら見下ろして追う

		ShowcaseStage stage_; //カメラと空
		CloudIsland island_; //足元の雲の島
		FloatingCastle castle_; //右奥の空に浮かぶ積み木のお城
		TitleDrop drop_; //ハンマーをかつぐプレイヤー
		BlockTransition transition_; //場面切り替えの積み木
		bool isTransitionStarted_ = false; //場面切り替えを始めたか
	};
}
