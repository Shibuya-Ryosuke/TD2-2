#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include "UiSprite.h"

namespace App
{
	//ボスのHPゲージの右はしに重ねる、あと何回形態が変わるかの「×4」のバッジ
	//水色に白いふちどりで、右上がりに少し傾け、数が減るときはぎゅっとつぶれてからぽよんと弾んで新しい数になる
	class RemainBadge
	{
	public:
		void Initialize(); //×と数字の絵を読み込む
		void RegisterParams(); //置き方と大きさと色をParamEditorに出す。今のグループの中に入れる
		//顔アイコンのまん中iconCenterからずらして置き、残りの数remainを出す。減ったらぽよんと弾ませる
		void Update(const RyoEngine::Vector2& iconCenter, int32_t remain, float alpha, float deltaTime);
		void Draw(); //白いふちどりを描いてから、水色の×と数字を描く

	private:
		static constexpr size_t kOutlineCount = 8; //ふちどりの白い絵をずらして置く向きの数

		//白いふちどり8枚と、その上の水色の1枚
		struct Glyph
		{
			std::array<UiSprite, kOutlineCount> outlines;
			UiSprite fill;
		};
		//glyphをpositionにscaleで、rotateラジアン回して置く
		void PlaceGlyph(Glyph& glyph, const RyoEngine::Vector2& position, float scale, float rotate, float alpha);

		Glyph cross_; //×
		Glyph digit_; //残りの数
		int32_t shownRemain_ = -1; //出している数で、まだ出していなければ-1
		float popTimer_ = 100.0f; //数が減ってからの秒数

		RyoEngine::Vector2 crossOffset_ = { 676.0f, 40.0f }; //顔アイコンのまん中から×までのずれで、HPゲージの右はしの下
		RyoEngine::Vector2 digitOffset_ = { 716.0f, 36.0f }; //顔アイコンのまん中から数字までのずれ
		float crossScale_ = 0.28f; //×の大きさ
		float digitScale_ = 0.34f; //数字の大きさ
		float outlineWidth_ = 12.0f; //白いふちどりの太さで、大きさを掛ける前
		float tiltDeg_ = 10.0f; //×と数字をひとまとまりで右上がりに傾ける度で、シールを貼ったように見せる
		RyoEngine::Vector4 color_ = { 0.35f, 0.85f, 1.0f, 1.0f }; //水色
		float popSquash_ = 0.35f; //減ったときに弾む大きさの割合
		float popWave_ = 18.0f; //弾む速さ
		float popFade_ = 6.0f; //弾みが収まる速さ
	};
}
