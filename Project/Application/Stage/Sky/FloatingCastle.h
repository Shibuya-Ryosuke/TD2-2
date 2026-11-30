#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include "../../Config/TitleConfig.h"

namespace App
{
	//タイトルの奥の空に、雲をまとってふわふわ浮かぶ積み木のお城
	class FloatingCastle
	{
	public:
		FloatingCastle() = default;
		~FloatingCastle() = default;

		//モデルと親子のつながりを持つのでコピーを禁止する
		FloatingCastle(const FloatingCastle&) = delete;
		FloatingCastle& operator=(const FloatingCastle&) = delete;
		FloatingCastle(FloatingCastle&&) = delete;
		FloatingCastle& operator=(FloatingCastle&&) = delete;

		//お城と雲のモデルを作って親につなぎ、最初の位置で行列を確定する
		void Initialize();
		//お城と雲をふわふわ上下させる
		void Update(float deltaTime);
		//お城と雲を描く
		void Draw();

	private:
		static constexpr size_t kCloudCount = TitleConfig::kCastleClouds.size(); //雲の数

		RyoEngine::WorldTransform group_; //お城と雲をまとめてふわふわさせる親
		RyoEngine::WorldTransform turn_; //お城の向きと大きさ
		std::unique_ptr<RyoEngine::Model> castle_{}; //積み木のお城
		std::array<std::unique_ptr<RyoEngine::Model>, kCloudCount> clouds_{}; //お城の下の雲
		float time_ = 0.0f; //ふわふわの時間
	};
}
