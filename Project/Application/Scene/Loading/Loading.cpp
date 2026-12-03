#include "Loading.h"
#include "../Title/Title.h"
#include "../../Config/LoadingConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	//ロード画面を用意する
	void Loading::Initialize()
	{
		screen_.Initialize();
		preloaded_.clear();
		loadIndex_ = 0;
		isChanged_ = false;
	}

	//1フレームに1つずつモデルを読み込み、読み終わるまではロード画面を黒へ消さない
	//読み終わって黒へ消えきったら、タイトルを黒から明けるようにして切り替える
	void Loading::Update()
	{
		const bool isLoaded = loadIndex_ >= LoadingConfig::kPreloadModels.size();
		if (!isLoaded)
		{
			preloaded_.push_back(Model::Create(LoadingConfig::kPreloadModels[loadIndex_]));
			++loadIndex_;
		}
		//起動やモデルの読み込みで止まった長い1フレームを、見せる秒数に数えない
		const float deltaTime = std::min(GetDeltaTime(), LoadingConfig::kMaxDeltaTime);
		screen_.Update(deltaTime, isLoaded);
		if (isChanged_ || !screen_.IsFinished())
		{
			return;
		}
		isChanged_ = true;
		Title::RequestFadeIn();
		SceneManager::ChangeScene<Title>();
	}

	//ロード画面を描く
	void Loading::Draw()
	{
		screen_.Draw();
	}
}
