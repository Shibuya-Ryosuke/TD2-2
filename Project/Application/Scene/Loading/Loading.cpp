#include "Loading.h"
#include "../Title/Title.h"
#include "../../Config/LoadingConfig.h"
#include "LoadTimer.h"
#include "../../../Engine/Audio/Audio.h"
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

	//1フレームに1つずつ先に読み込み、読み終わるまではロード画面を黒へ消さない
	//読み終わって黒へ消えきったら、タイトルを黒から明けるようにして切り替える
	void Loading::Update()
	{
		const bool isLoaded = PreloadNext();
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

	//次の1つを先に読む。読んだものはエンジンに残るので、あとで同じものを使うときは読み直さない
	bool Loading::PreloadNext()
	{
		using namespace LoadingConfig;
		size_t index = loadIndex_;
		// 1つ読むのにかかった時間をログに出す。どれが重いかを見分けるため
		LoadTimer timer;

		// 1. タイトルで使うモデル
		if (index < kPreloadModels.size())
		{
			preloaded_.push_back(Model::Create(kPreloadModels[index]));
			timer.Log(kPreloadModels[index]);
			++loadIndex_;
			return false;
		}
		index -= kPreloadModels.size();

		// 2. プレイヤーのモデル
		if (index == 0)
		{
			playerModel_ = Model::Create(kPreloadPlayerModel);
			timer.Log(kPreloadPlayerModel);
			++loadIndex_;
			return false;
		}
		index -= 1;

		// 3. プレイヤーのアニメーション
		if (index < kPreloadAnimations.size())
		{
			playerModel_->LoadAnimation(kPreloadAnimations[index].file, kPreloadAnimations[index].name);
			timer.Log(kPreloadAnimations[index].file);
			++loadIndex_;
			return false;
		}
		index -= kPreloadAnimations.size();

		// 4. モデルのシェーダー
		if (index < kPreloadShaders.size())
		{
			ShaderManager::Load(kPreloadShaders[index]);
			timer.Log(kPreloadShaders[index]);
			++loadIndex_;
			return false;
		}
		index -= kPreloadShaders.size();

		// 5. ポストエフェクトのシェーダー
		if (index < kPreloadPostEffects.size())
		{
			ShaderManager::LoadPostEffect(kPreloadPostEffects[index]);
			timer.Log(kPreloadPostEffects[index]);
			++loadIndex_;
			return false;
		}
		index -= kPreloadPostEffects.size();

		// 6. UIの画像。フォルダごとに中の画像を全部読む
		if (index < kPreloadTextureFolders.size())
		{
			AssetRegistry::Preload(kPreloadTextureFolders[index]);
			timer.Log(kPreloadTextureFolders[index]);
			++loadIndex_;
			return false;
		}
		index -= kPreloadTextureFolders.size();

		// 7. BGM。鳴らすときと同じ場所の名前で読まないと、別のものとして読み直されるので名前を合わせる
		if (index < kPreloadBgms.size())
		{
			const std::string path = AssetRegistry::Resolve(AssetRegistry::Type::Sound, kPreloadBgms[index]);
			if (!path.empty())
			{
				Audio::LoadBGM(path);
			}
			timer.Log(kPreloadBgms[index]);
			++loadIndex_;
			return false;
		}
		index -= kPreloadBgms.size();

		// 8. 効果音
		if (index < kPreloadSes.size())
		{
			const std::string path = AssetRegistry::Resolve(AssetRegistry::Type::Sound, kPreloadSes[index]);
			if (!path.empty())
			{
				Audio::LoadSE(path);
			}
			timer.Log(kPreloadSes[index]);
			++loadIndex_;
			return false;
		}

		// 全部読み終わった
		return true;
	}

	//ロード画面を描く
	void Loading::Draw()
	{
		screen_.Draw();
	}
}
