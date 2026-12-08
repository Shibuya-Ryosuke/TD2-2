#include "RemainBadge.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		constexpr const char* kCrossTexture = "Resources/ApplicationResources/UI/InGame/kake.png"; //×の絵
		constexpr const char* kDigitFolder = "Resources/ApplicationResources/UI/Number/"; //0.pngから9.pngがあるフォルダ
	}

	//×と数字の絵を読み込む
	void RemainBadge::Initialize()
	{
		for (UiSprite& outline : cross_.outlines)
		{
			outline.Load(kCrossTexture, { 0.0f, 0.0f });
		}
		cross_.fill.Load(kCrossTexture, { 0.0f, 0.0f });
		const std::string zero = std::string(kDigitFolder) + "0.png";
		for (UiSprite& outline : digit_.outlines)
		{
			outline.Load(zero, { 0.0f, 0.0f });
		}
		digit_.fill.Load(zero, { 0.0f, 0.0f });
		shownRemain_ = -1;
		popTimer_ = 100.0f;
	}

	//置き方と大きさと色をParamEditorに出す
	void RemainBadge::RegisterParams()
	{
		//置く所をゲージの右はしに変えたので、前に保存した値を使わないように名前を変えている
		ParamEditor::RegisterValue("ゲージの右はしの×のずれ", &crossOffset_, 0.5f, -2000.0f, 2000.0f);
		ParamEditor::RegisterValue("ゲージの右はしの数字のずれ", &digitOffset_, 0.5f, -2000.0f, 2000.0f);
		ParamEditor::RegisterValue("残りの形態の×の大きさ", &crossScale_, 0.005f, 0.0f, 3.0f);
		ParamEditor::RegisterValue("残りの形態の数字の大きさ", &digitScale_, 0.005f, 0.0f, 3.0f);
		ParamEditor::RegisterValue("残りの形態の白いふちどりの太さ", &outlineWidth_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterValue("残りの形態の右上がりの傾きの度", &tiltDeg_, 0.5f, -90.0f, 90.0f);
		ParamEditor::RegisterColor("残りの形態の色", &color_);
	}

	//数が変わったら絵をかえて、減ったときだけぽよんと弾ませる
	void RemainBadge::Update(const Vector2& iconCenter, int32_t remain, float alpha, float deltaTime)
	{
		const int32_t clamped = std::clamp(remain, 0, 9);
		popTimer_ += deltaTime;
		if (clamped != shownRemain_)
		{
			if (shownRemain_ >= 0 && clamped < shownRemain_)
			{
				popTimer_ = 0.0f;
			}
			shownRemain_ = clamped;
			const std::string path = std::string(kDigitFolder) + std::to_string(clamped) + ".png";
			for (UiSprite& outline : digit_.outlines)
			{
				outline.SetTexture(path);
			}
			digit_.fill.SetTexture(path);
		}
		//はじめにぎゅっと小さくなってから、大きく弾んでもとの大きさに戻る
		const float pop = 1.0f - popSquash_ * std::sin(popTimer_ * popWave_) * std::exp(-popTimer_ * popFade_);
		//×と数字のまん中を中心に、ひとまとまりで右上がりに傾ける。画面は下がプラスなので、右上がりは絵の回転ではマイナス
		const float rotate = -tiltDeg_ * std::numbers::pi_v<float> / 180.0f;
		const Vector2 center = iconCenter + (crossOffset_ + digitOffset_) * 0.5f;
		const auto turn = [&](const Vector2& offset)
		{
			const Vector2 from = iconCenter + offset - center;
			return center + Vector2{ from.x * std::cos(rotate) - from.y * std::sin(rotate), from.x * std::sin(rotate) + from.y * std::cos(rotate) };
		};
		PlaceGlyph(cross_, turn(crossOffset_), crossScale_, rotate, alpha);
		PlaceGlyph(digit_, turn(digitOffset_), digitScale_ * pop, rotate, alpha);
	}

	//白い絵を同じ大きさのまま8つの向きへ太さの分だけずらして置き、その上に水色の絵を置く
	void RemainBadge::PlaceGlyph(Glyph& glyph, const Vector2& position, float scale, float rotate, float alpha)
	{
		const float thickness = outlineWidth_ * scale;
		for (size_t k = 0; k < kOutlineCount; ++k)
		{
			const float angle = std::numbers::pi_v<float> * 2.0f * static_cast<float>(k) / static_cast<float>(kOutlineCount);
			UiSprite& outline = glyph.outlines[k];
			outline.Position() = position + Vector2{ std::cos(angle) * thickness, std::sin(angle) * thickness };
			outline.SetScale({ scale, scale });
			outline.SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
			outline.SetRotateOffset(rotate);
			outline.SetAlpha(alpha);
			outline.Update();
		}
		glyph.fill.Position() = position;
		glyph.fill.SetScale({ scale, scale });
		glyph.fill.SetColor(color_);
		glyph.fill.SetRotateOffset(rotate);
		glyph.fill.SetAlpha(alpha);
		glyph.fill.Update();
	}

	//白いふちどりを全部描いてから、水色の×と数字を描く
	void RemainBadge::Draw()
	{
		for (Glyph* glyph : { &cross_, &digit_ })
		{
			for (UiSprite& outline : glyph->outlines)
			{
				outline.Draw();
			}
		}
		cross_.fill.Draw();
		digit_.fill.Draw();
	}
}
