#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include "SkyConfig.h"

//ゲームオーバーでプレイヤーがきょろきょろして積み木のシャワーに埋もれる演出の数値
namespace App::GameOverConfig
{
	inline constexpr RyoEngine::Vector3 kOverEye = { 0.0f, 8.5f, -10.5f }; //カメラの位置
	inline constexpr RyoEngine::Vector3 kOverTarget = { 0.0f, 1.0f, 0.0f }; //カメラが見る所
	inline constexpr RyoEngine::Vector3 kOverPlayer = { 0.0f, 0.0f, 0.0f }; //プレイヤーの足元
	inline constexpr float kLookTime = 2.4f; //きょろきょろする秒数
	inline constexpr float kLookSpeed = 4.0f; //きょろきょろの速さ
	inline constexpr int32_t kShowerCount = 360; //降ってくる積み木の数
	inline constexpr float kShowerTime = 2.4f; //全部降らせ終わるまでの秒数
	inline constexpr float kShowerSpread = 1.0f; //降ってくる積み木の広がりで、正規分布の幅
	inline constexpr float kShowerHeight = 14.0f; //降らせ始める高さ
	inline constexpr float kShowerSpeed = 16.0f; //降ってくる最初の速さ
	inline constexpr float kShowerGravity = 30.0f; //降ってくる積み木の重力
	inline constexpr float kShowerMinSize = 0.42f; //降ってくる積み木のいちばん小さい1辺
	inline constexpr float kShowerMaxSize = 0.7f; //降ってくる積み木のいちばん大きい1辺
	inline constexpr float kPileCell = 0.4f; //積もる高さを覚える升目の1辺
	inline constexpr int32_t kPileCells = 15; //積もる升目の1辺の数
	inline constexpr float kPileStack = 0.6f; //1個積もるとその升目が高くなる積み木の1辺に対する割合
	inline constexpr float kPileSpill = 0.15f; //1個積もるととなりの升目が高くなる積み木の1辺に対する割合
	inline constexpr int32_t kPileRollLimit = 4; //高すぎるときに転がすいちばん多い升目の数
	inline constexpr float kMenuDelay = 0.6f; //埋もれきってからメニューを出すまでの秒数

	inline constexpr const char* kFloorShader = "CloudFloor"; //ライトと積み木の影を受けて上の面のもこもこが見える足場の雲のシェーダー
	//足元の雲の床で、上の面をそろえた雲をすき間なく広く並べ、積み木が積もる広さより大きくして、左右と奥のふちは空が見えるようにする
	//上の面は床より少し高くして、積み木とプレイヤーの足が雲に少しうもれて浮いて見えないようにする
	inline constexpr std::array<SkyConfig::IslandCloud, 11> kIsland = { {
		{ { 0.0f, 0.06f, 0.0f }, 2.2f, 90.0f, 0.0f },
		{ { -2.8f, 0.1f, 0.5f }, 2.0f, 70.0f, 0.9f },
		{ { 2.8f, 0.1f, 0.3f }, 2.0f, 110.0f, 1.8f },
		{ { -1.4f, 0.1f, 2.6f }, 2.0f, 100.0f, 2.7f },
		{ { 1.7f, 0.1f, 2.7f }, 2.0f, 80.0f, 3.6f },
		{ { -1.5f, 0.1f, -2.2f }, 1.8f, 120.0f, 4.5f },
		{ { 1.6f, 0.1f, -2.1f }, 1.8f, 60.0f, 5.4f },
		{ { 0.1f, 0.08f, 3.6f }, 1.7f, 140.0f, 0.6f },
		{ { 0.0f, 0.08f, -3.4f }, 1.7f, 20.0f, 1.5f },
		{ { -4.4f, -0.15f, -1.4f }, 1.4f, 30.0f, 0.4f },
		{ { 4.4f, -0.15f, 2.2f }, 1.4f, 150.0f, 1.3f } } };
}
