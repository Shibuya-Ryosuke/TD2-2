#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include "SkyConfig.h"

//ゲームオーバーでプレイヤーがきょろきょろして積み木のシャワーに埋もれる演出の数値
namespace App::GameOverConfig
{
	inline constexpr RyoEngine::Vector3 kOverEye = { -0.46f, 3.71f, -8.96f }; //カメラの位置で、デバッグカメラで決めた低めで正面寄りの構図を、このシーンの画角に合わせて寄せた所
	inline constexpr RyoEngine::Vector3 kOverTarget = { -0.46f, 1.74f, 0.0f }; //カメラが見る所で、プレイヤーの胸の少し下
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

	//足元の地面は、いつもの雲のモデル1つを大きくして、ゲームクリアと同じ明るさで画面の左右のはしまで広げる
	//横に長い面をカメラに向けて、上のもこもこが平らに近くなるように縦だけ少しつぶし、平らな所をプレイヤーと積み木の下に合わせる
	inline constexpr const char* kGroundShader = "CloudGround"; //平らな上の面に丸いもこもこの影を描く雲のシェーダー
	inline constexpr RyoEngine::Vector3 kGroundScale = { 7.0f, 1.2f, 7.0f }; //雲のモデルに掛ける大きさ
	inline constexpr RyoEngine::Vector3 kGroundPosition = { -2.1f, -1.78f, 0.0f }; //雲のモデルの原点の位置で、上の平らな所が床の高さになる

	//大きい雲の奥と左右のふちに、いつもの雲を少しだけ置いて、空とのさかい目をもこもこにする
	//積み木が積もるまん中からははなして、上の面は大きい雲より少し高くする
	inline constexpr std::array<SkyConfig::IslandCloud, 6> kEdgeClouds = { {
		{ { -6.4f, 0.35f, 4.6f }, 2.3f, 0.0f, 0.0f },
		{ { -1.8f, 0.45f, 5.2f }, 2.6f, 20.0f, 1.3f },
		{ { 3.0f, 0.4f, 4.8f }, 2.4f, -15.0f, 2.6f },
		{ { 7.6f, 0.3f, 4.2f }, 2.2f, 35.0f, 3.9f },
		{ { -7.4f, 0.2f, 0.4f }, 2.0f, 75.0f, 5.2f },
		{ { 7.2f, 0.2f, -0.6f }, 2.0f, -70.0f, 0.7f } } };
}
