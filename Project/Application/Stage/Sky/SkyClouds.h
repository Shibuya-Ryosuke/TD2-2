#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include "../../Config/SkyConfig.h"

namespace App
{
	class StageCamera;

	//空と一緒にカメラについてきて、ステージのまわりにかたまりで浮かぶ背景の雲で、上はまっ白、奥ほど小さく空の色になじむ
	class SkyClouds
	{
	public:
		SkyClouds() = default;
		~SkyClouds() = default;

		//モデルと親子のつながりを持つのでコピーを禁止する
		SkyClouds(const SkyClouds&) = delete;
		SkyClouds& operator=(const SkyClouds&) = delete;

		//雲のモデルを作って、雲のシェーダーと段ごとのなじみ方を入れる
		void Initialize();
		//カメラの位置と向きと映す広さに合わせて、画面の同じ所に横に長い面をカメラへ向けて置く
		void Update(const StageCamera& camera, float deltaTime = RyoEngine::GetDeltaTime());
		//雲を描く
		void Draw();

	private:
		static constexpr size_t kCount = SkyConfig::kCloudSpots.size(); //雲の数
		std::array<RyoEngine::WorldTransform, kCount> anchors_{}; //カメラと同じ向きの、雲ごとの親
		std::array<std::unique_ptr<RyoEngine::Model>, kCount> models_{}; //雲のモデル
		float time_ = 0.0f; //ふわふわと流れの時間
	};
}
