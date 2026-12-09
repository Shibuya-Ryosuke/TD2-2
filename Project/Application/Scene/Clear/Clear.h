#pragma once
#include <RyoEngine.h>
#include "ClearShow.h"
#include "../Showcase/ShowcaseStage.h"
#include "../../Stage/Sky/CloudIsland.h"
#include "../../Object/Tsumiki/TsumikiRoad.h"
#include "../../Stage/Sky/FloatingCastle.h"
#include "../../Direction/Transition/BlockTransition.h"
#include "../GameOver/GameOverMenu.h"
#include "RankingUi.h"

namespace App
{
	//雲の島で倒れたボスをお城へかっ飛ばし、ギャルピースの瞬間にお城がハートで大爆発して、はじけ終わったらランキングとメニューを出すクリアシーン
	class Clear : public RyoEngine::BaseScene
	{
	public:
		Clear() = default;
		~Clear() override = default;

		Clear(const Clear&) = delete;
		Clear& operator=(const Clear&) = delete;

		void Initialize() override; //カメラと空と積み木の道と奥の雲とお城とプレイヤーとボスを用意する
		void Update() override; //流れを進めて、お城がはじけ終わったらEnterかAでタイトルへ
		void Draw() override; //空とお城と積み木の道と奥の雲とキャラと爆発と文字を描く
		void Finalize() override; //ACESとNearFadeを元に戻す

	private:
		ShowcaseStage stage_; //カメラと空
		TsumikiRoad road_; //足元の、左右の画面の外まで続く積み木の道
		CloudIsland backClouds_; //道の奥のもこもこ
		FloatingCastle castle_; //奥の空に浮かぶお城
		ClearShow show_; //かっ飛ばして大爆発する流れ
		BlockTransition transition_; //場面切り替えの積み木
		GameOverMenu menu_; //タイトルに戻るかボス戦の最初からやり直すか。ゲームオーバーと同じメニュー
		RankingUi ranking_; //右側に出す、上位3つと自分のクリアタイム
		bool hasPlayedBlastSound_ = false;
		bool hasStartedBgm_ = false;
	};
}
