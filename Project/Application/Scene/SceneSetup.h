#pragma once
#include <RyoEngine.h>

//各シーン
#include "Loading/Loading.h"
#include "Title/Title.h"
#include "Tutorial/Tutorial.h"
#include "Game/Game.h"
#include "Clear/Clear.h"
#include "GameOver/GameOver.h"

namespace App
{
	//シーンを登録して起動時のシーンを決める
	//シーンを増やしたらRegisterSceneを1行足す
	//起動のロードからタイトルへ、タイトルからチュートリアル、ゲーム、クリアかゲームオーバーからタイトルへ
	//ロードは起動したときだけで、ゲームのくり返しはタイトルから
	inline void SetupScenes()
	{
		//ImGuiのシーン一覧にクラス名で出る各シーンの登録
		RyoEngine::SceneManager::RegisterScene<Loading>();
		RyoEngine::SceneManager::RegisterScene<Title>();
		RyoEngine::SceneManager::RegisterScene<Tutorial>();
		RyoEngine::SceneManager::RegisterScene<Game>();
		RyoEngine::SceneManager::RegisterScene<Clear>();
		RyoEngine::SceneManager::RegisterScene<GameOver>();

		//起動時のシーン
		RyoEngine::SceneManager::SetDefaultScene<Loading>();
	}
}
