#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>
#include "../../Direction/Loading/LoadingScreen.h"

namespace App
{
	//アプリを起動したときだけ出るロード画面のシーンで、タイトルで使う重いモデルを先に読み込み、見せ終わったら黒からタイトルの入城へ
	class Loading : public RyoEngine::BaseScene
	{
	public:
		Loading() = default;
		~Loading() override = default;

		Loading(const Loading&) = delete;
		Loading& operator=(const Loading&) = delete;

		void Initialize() override; //ロード画面を用意する
		void Update() override; //1つずつ読み込みながらロード画面を進めて、読み終わって黒へ消えきったらタイトルへ
		void Draw() override; //ロード画面を描く

	private:
		LoadingScreen screen_; //ロード画面
		std::vector<std::unique_ptr<RyoEngine::Model>> preloaded_; //先に読み込んだモデルで、読み込んだ中身はエンジンに残る
		size_t loadIndex_ = 0; //次に読み込むモデルの番号
		bool isChanged_ = false; //タイトルへの切り替えを頼んだか
	};
}
