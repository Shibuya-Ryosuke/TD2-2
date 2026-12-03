#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//床の大きさと崩れ方と色
namespace App::FloorConfig
{
	//床と長さ
	inline constexpr float kWorldScale = 1.25f; //タイルを大きくするために床とボスの届く距離などの長さにかける倍率
	inline constexpr float kFloorSize = 14.0f * kWorldScale; //床全体の1辺の長さで、7マスで1マス2.5
	inline constexpr float kTileThickness = 0.45f; //タイルの厚さ
	inline constexpr float kTileGap = 0.055f; //1マスに対するタイルのすき間の割合

	//床を崩す
	inline constexpr float kCollapseDelay = 1.5f; //崩してから穴になるまでの秒数
	inline constexpr float kShapePreviewBlend = 0.6f; //床に出す正面1マスの予告の色の濃さ
	inline constexpr RyoEngine::Vector4 kBreakPreviewColor = { 0.2f, 0.9f, 0.95f, 1.0f }; //正面1マスの予告の水色
	inline constexpr float kPreviewGlowMin = 0.16f; //予告のマスの光のいちばん弱いとき
	inline constexpr float kPreviewGlowMax = 0.36f; //予告のマスの光のいちばん強いとき
	inline constexpr float kPreviewGlowSpeed = 1.5f; //予告のマスが1秒に明滅する回数

	//詰んで切り離したプレイヤーの島
	inline constexpr float kEscapeDelay = 2.0f; //切り離されてから落ちるまでの秒数
	inline constexpr float kShakeDistance = 0.12f; //切り離された床の揺れ幅
	inline constexpr float kShakeFrequency = 13.0f; //切り離された床が1秒に揺れる回数

	//カラフルな積み木の画像にかける色
	inline constexpr RyoEngine::Vector4 kFloorColor = { 1.0f, 1.0f, 1.0f, 1.0f }; //ふつうの床で、画像の色そのまま
	inline constexpr RyoEngine::Vector4 kIsolatedColor = { 1.0f, 0.55f, 0.62f, 1.0f }; //切り離された床を赤っぽくする
	inline constexpr RyoEngine::Vector4 kBonusColor = { 1.0f, 1.0f, 1.0f, 1.0f }; //穴のとなりの床で、色は変えずにヒビだけで知らせる

	//マスごとに選ぶ積み木の画像と、選ばれやすさと、画像にかける色
	struct TileTexture
	{
		const char* path; //画像
		uint32_t weight; //選ばれやすさ
		RyoEngine::Vector4 tint; //画像にかける色で、白なら画像の色そのまま
	};
	inline constexpr RyoEngine::Vector4 kPlainTint = { 1.0f, 1.0f, 1.0f, 1.0f }; //画像の色そのまま
	inline constexpr RyoEngine::Vector4 kMintTint = { 0.58f, 1.0f, 0.98f, 1.0f }; //白い積み木にかけてミントにする色
	inline constexpr std::array<TileTexture, 7> kTileTextures = { {
		{ "Model/Tsumiki/pink.png", 3, kPlainTint },
		{ "Model/Tsumiki/purple.png", 3, kPlainTint },
		{ "Model/Tsumiki/white.png", 3, kPlainTint },
		{ "Model/Tsumiki/yellow.png", 2, kPlainTint },
		{ "Model/Tsumiki/blue.png", 1, kPlainTint },
		{ "Model/Tsumiki/rightgreen.png", 1, kPlainTint },
		{ "Model/Tsumiki/white.png", 1, kMintTint } } }; //赤っぽい積み木は切り離しの赤とまぎれるのでやめて、白にミントをかける
}
