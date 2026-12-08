#include "DamageFormula.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//0から1を、はじめと終わりがゆっくりになるように変える
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}

		//ポンと飛び出してpeakまでふくらみ、ぷるんと1に収まる大きさ。ageは出てからの秒数
		float PopScale(float age, float peak)
		{
			using namespace BossDamageConfig;
			if (age < kPopTime)
			{
				return peak * Smooth(age / kPopTime);
			}
			const float after = age - kPopTime;
			return 1.0f + (peak - 1.0f) * std::exp(-kSpringDamping * after) * std::cos(kSpringSpeed * after);
		}

		//1からpeakへ一気にふくらんで、ぷるんと1に戻る大きさ。ageはふくらんでからの秒数
		float Bounce(float age, float peak)
		{
			using namespace BossDamageConfig;
			return 1.0f + (peak - 1.0f) * std::exp(-kSpringDamping * age) * std::cos(kSpringSpeed * age);
		}

		//数字の番号の絵のパス
		std::string DigitPath(int32_t digit)
		{
			return std::string(BossDamageConfig::kDigitFolder) + std::to_string(digit) + ".png";
		}

		//数字の絵と影を読みこんで色をつける
		void LoadSign(UiSprite& sign, UiSprite& shadow, const char* path, const Vector4& color, const Vector4& shadowColor)
		{
			shadow.Load(path, { 0.0f, 0.0f }, Anchor::Center);
			shadow.SetColor(shadowColor);
			sign.Load(path, { 0.0f, 0.0f }, Anchor::Center);
			sign.SetColor(color);
		}
	}

	//数字と記号と顔と時計の絵を読みこんで、置き場所をParamEditorに出す
	void DamageFormula::Initialize()
	{
		using namespace BossDamageConfig;
		const std::array<Term*, 3> terms = { &base_, &rate_, &bonus_ };
		const std::array<Vector4, 3> colors = { kDigitColor, kRateColor, kBonusColor };
		const std::array<Vector4, 3> shadowColors = { kShadowColor, kRateShadowColor, kBonusShadowColor };
		for (size_t t = 0; t < terms.size(); ++t)
		{
			Digits& digits = terms[t]->digits;
			for (size_t i = 0; i < digits.faces.size(); ++i)
			{
				const std::string path = DigitPath(0);
				LoadSign(digits.faces[i], digits.shadows[i], path.c_str(), colors[t], shadowColors[t]);
			}
		}
		LoadSign(rate_.sign, rate_.signShadow, kKakeTexture, kRateColor, kRateShadowColor);
		LoadSign(bonus_.sign, bonus_.signShadow, kPlusTexture, kBonusColor, kBonusShadowColor);
		base_.hasSign = false;
		rate_.hasSign = true;
		bonus_.hasSign = true;
		rate_.signRate = kKakeRate;
		bonus_.signRate = kPlusRate;

		face_.Load(kBossFaceTexture, { 0.0f, 0.0f }, Anchor::Center);
		for (size_t i = 0; i < angerFaces_.size(); ++i)
		{
			angerFaces_[i].Load(kAngerFaceTextures[i], { 0.0f, 0.0f }, Anchor::Center);
			angerFaces_[i].SetCrop(kAngerFaceCropMin, kAngerFaceCropMax);
		}
		clock_.Load(kClockTexture, { 0.0f, 0.0f }, Anchor::Center);
		UiRect clockRect{};
		if (clock_.GetScreenRect(clockRect))
		{
			baseClockWidth_ = clockRect.max.x - clockRect.min.x;
		}
		isActive_ = false;

		ParamEditor::BeginGroup("ダメージの計算 3");
		ParamEditor::RegisterValue("式を出す頭の上からの高さ", &formulaLift_, 1.0f, -400.0f, 600.0f);
		ParamEditor::RegisterValue("式の大きさ", &termScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::RegisterValue("1文字の間のピクセル", &glyphAdvance_, 1.0f, 0.0f, 400.0f);
		ParamEditor::RegisterValue("いちばん上にしてよい画面の高さ", &safeTop_, 1.0f, 0.0f, 1080.0f);
		ParamEditor::RegisterValue("顔と時計を浮かべる高さ", &iconLift_, 1.0f, 0.0f, 400.0f);
		ParamEditor::RegisterValue("ボスの顔の大きさ", &faceScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::RegisterValue("時計の大きさ", &clockScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::EndGroup();
	}

	//digitsの数字の絵をvalueにする
	void DamageFormula::SetDigits(Digits& digits, int32_t value)
	{
		const std::string text = std::to_string(std::max(value, 0));
		digits.count = std::min(static_cast<int32_t>(text.size()), BossDamageConfig::kFormulaMaxDigits);
		for (int32_t i = 0; i < digits.count; ++i)
		{
			const std::string path = DigitPath(text[static_cast<size_t>(i)] - '0');
			digits.faces[static_cast<size_t>(i)].SetTexture(path);
			digits.shadows[static_cast<size_t>(i)].SetTexture(path);
		}
	}

	//倍率が1でなければ×のかたまり、ボーナスがあれば+のかたまりを使い、1つずつ出す秒数と横の並びを決める
	void DamageFormula::Start(int32_t base, int32_t rate, int32_t angerStage, int32_t bonus)
	{
		using namespace BossDamageConfig;
		SetDigits(base_.digits, base);
		SetDigits(rate_.digits, rate);
		SetDigits(bonus_.digits, bonus);
		base_.isUsed = true;
		rate_.isUsed = rate != 1;
		bonus_.isUsed = bonus > 0;
		isActive_ = rate_.isUsed || bonus_.isUsed;
		isClockLaunched_ = false;
		totalTime_ = 0.0f;
		mergeStart_ = 0.0f;
		angerStage_ = std::clamp(angerStage, 0, static_cast<int32_t>(angerFaces_.size()));
		if (!isActive_)
		{
			return;
		}

		//はじめのかたまりから順に出し、最後のかたまりがポンと出きって時計も着いたら吸いこむ
		float next = 0.0f;
		float last = 0.0f;
		for (Term* term : { &base_, &rate_, &bonus_ })
		{
			if (!term->isUsed)
			{
				continue;
			}
			term->appear = next;
			last = next;
			next += kTermStep;
		}
		float ready = last + kPopTime * 2.0f;
		if (bonus_.isUsed)
		{
			ready = std::max(ready, LandTime() + kPopTime);
		}
		mergeStart_ = ready + kMergeHold;
		totalTime_ = mergeStart_ + kMergeTime;

		//使うかたまりの記号と数字を、左から1文字ずつ番号をふって並べる
		int32_t slot = 0;
		for (Term* term : { &base_, &rate_, &bonus_ })
		{
			if (!term->isUsed)
			{
				continue;
			}
			term->firstSlot = slot;
			slot += SlotCount(*term);
		}
		slotCount_ = slot;
	}

	//かたまりの文字の数で、記号と桁の数
	int32_t DamageFormula::SlotCount(const Term& term) const
	{
		int32_t count = term.digits.count;
		if (term.hasSign)
		{
			++count;
		}
		return count;
	}

	//式のまん中から見た、左から数えてslot番めの文字のまん中のピクセルで、どの文字も同じ間で並ぶ
	float DamageFormula::SlotX(int32_t slot) const
	{
		const float advance = glyphAdvance_ * termScale_;
		return (static_cast<float>(slot) - static_cast<float>(slotCount_ - 1) * 0.5f) * advance;
	}

	//headの上に式のまん中を置き、顔と時計まで入れたいちばん上が上のUIにかぶるなら、かぶらない所まで下へずらす
	Vector2 DamageFormula::MakeRow(const Vector2& head) const
	{
		using namespace BossDamageConfig;
		Vector2 row = { head.x, head.y - formulaLift_ };
		float top = row.y - kGlyphHeight * termScale_ * 0.5f;
		if (rate_.isUsed || bonus_.isUsed)
		{
			const float iconHalf = kIconHeight * std::max(faceScale_, clockScale_) * 0.5f;
			top = std::min(top, row.y - iconLift_ - iconHalf);
		}
		if (top < safeTop_)
		{
			row.y += safeTop_ - top;
		}
		return row;
	}

	//時計が+の上に着く秒数
	float DamageFormula::LandTime() const
	{
		using namespace BossDamageConfig;
		return bonus_.appear + kClockLaunchDelay + kClockFlyTime;
	}

	//上のタイマーが画面のどこに、どの大きさで出ているかを覚える
	void DamageFormula::SetClockSource(const UiRect& rect)
	{
		clockSource_ = (rect.min + rect.max) * 0.5f;
		if (baseClockWidth_ > 0.0f)
		{
			clockSourceRate_ = (rect.max.x - rect.min.x) / baseClockWidth_;
		}
	}

	//上に浮かべる顔か時計の、吸いこむ前の置き場所で、かたまりのまん中の上
	Vector2 DamageFormula::IconSlot(const Term& term, const Vector2& row) const
	{
		const float middle = (SlotX(term.firstSlot) + SlotX(term.firstSlot + SlotCount(term) - 1)) * 0.5f;
		return { row.x + middle, row.y - iconLift_ };
	}

	//出してからtime秒の式を、ボスの頭の上に置く。並びきったらまん中へ縮みながら吸いこむ
	void DamageFormula::Update(float time, const Vector2& head)
	{
		using namespace BossDamageConfig;
		time_ = time;
		if (!isActive_)
		{
			return;
		}
		row_ = MakeRow(head);
		const Vector2 row = row_;
		const float merge = Smooth((time - mergeStart_) / kMergeTime);
		const float shrink = 1.0f - kMergeShrink * merge;
		const float alpha = 1.0f - Smooth((merge - 0.5f) / 0.5f);
		for (Term* term : { &base_, &rate_, &bonus_ })
		{
			if (term->isUsed)
			{
				PlaceTerm(*term, row, time, merge);
			}
		}

		//×の上に、怒りの段階の顔を浮かべる
		if (rate_.isUsed)
		{
			const Vector2 slot = IconSlot(rate_, row);
			const Vector2 position = row + (slot - row) * (1.0f - merge);
			const float scale = faceScale_ * PopScale(time - rate_.appear, kTermPopScale) * shrink;
			face_.SetOffset(position);
			face_.SetScaleRate(scale);
			face_.SetAlpha(alpha);
			face_.Update();
			if (angerStage_ > 0)
			{
				UiSprite& anger = angerFaces_[static_cast<size_t>(angerStage_ - 1)];
				anger.SetOffset(position + kAngerFaceOffset * scale);
				anger.SetScaleRate(scale * kAngerFaceScale);
				anger.SetAlpha(alpha);
				anger.Update();
			}
		}

		//+の上に、上のタイマーから時計を飛ばしてくる
		if (bonus_.isUsed)
		{
			if (time >= bonus_.appear + kClockLaunchDelay)
			{
				isClockLaunched_ = true;
			}
			float land = 1.0f;
			if (time >= LandTime())
			{
				land = Bounce(time - LandTime(), kClockLandScale);
			}
			const Vector2 slot = IconSlot(bonus_, row);
			PlaceClock(row + (slot - row) * (1.0f - merge), clockScale_ * shrink * land, time, alpha);
		}
	}

	//termの記号と数字を、ポンと出してから置く。吸いこむ割合mergeだけ式のまん中rowへ寄せる
	void DamageFormula::PlaceTerm(Term& term, const Vector2& row, float time, float merge)
	{
		using namespace BossDamageConfig;
		float pop = PopScale(time - term.appear, kTermPopScale);
		//+のかたまりは、時計が着いたときにもう一度ふくらむ
		if (&term == &bonus_ && time >= LandTime())
		{
			pop *= Bounce(time - LandTime(), kClockLandScale);
		}
		const float together = 1.0f - merge;
		const float scale = termScale_ * pop * (1.0f - kMergeShrink * merge);
		const float alpha = 1.0f - Smooth((merge - 0.5f) / 0.5f);
		const float advance = glyphAdvance_ * termScale_;
		int32_t slot = term.firstSlot;
		if (term.hasSign)
		{
			const Vector2 position = { row.x + SlotX(slot) * together, row.y };
			term.signShadow.SetOffset(position + kTermShadowOffset * pop);
			term.signShadow.SetScaleRate(scale * term.signRate);
			term.signShadow.SetAlpha(alpha);
			term.signShadow.Update();
			term.sign.SetOffset(position);
			term.sign.SetScaleRate(scale * term.signRate);
			term.sign.SetAlpha(alpha);
			term.sign.Update();
			++slot;
		}
		const Vector2 first = { row.x + SlotX(slot) * together, row.y };
		PlaceDigits(term.digits, first, advance * together, scale, alpha);
	}

	//digitsの桁をfirstから右へstepずつ並べ、影を少しずらして重ねる
	void DamageFormula::PlaceDigits(Digits& digits, const Vector2& first, float step, float scale, float alpha)
	{
		using namespace BossDamageConfig;
		const Vector2 shadowOffset = kTermShadowOffset * (scale / kTermScale);
		for (int32_t i = 0; i < digits.count; ++i)
		{
			const Vector2 position = { first.x + step * static_cast<float>(i), first.y };
			UiSprite& shadow = digits.shadows[static_cast<size_t>(i)];
			shadow.SetOffset(position + shadowOffset);
			shadow.SetScaleRate(scale);
			shadow.SetAlpha(alpha);
			shadow.Update();
			UiSprite& face = digits.faces[static_cast<size_t>(i)];
			face.SetOffset(position);
			face.SetScaleRate(scale);
			face.SetAlpha(alpha);
			face.Update();
		}
	}

	//時計をタイマーの所からぷくっと飛び出させ、横へふくらんだ道でくるっと回りながらslotまで飛ばす。着いたらslotにくっつける
	void DamageFormula::PlaceClock(const Vector2& slot, float slotScale, float time, float alpha)
	{
		using namespace BossDamageConfig;
		const float flyAge = time - (bonus_.appear + kClockLaunchDelay);
		if (flyAge >= kClockFlyTime)
		{
			clock_.SetOffset(slot);
			clock_.SetScaleRate(slotScale);
			clock_.SetRotateOffset(0.0f);
			clock_.SetAlpha(alpha);
			clock_.Update();
			return;
		}
		const float eased = Smooth(std::max(flyAge, 0.0f) / kClockFlyTime);
		const Vector2 from = clockSource_;
		const Vector2 way = slot - from;
		const float length = std::sqrt(way.x * way.x + way.y * way.y);
		Vector2 side = { 0.0f, 0.0f };
		if (length > 0.001f)
		{
			side = { -way.y / length, way.x / length };
		}
		const Vector2 control = from + way * 0.5f + side * kClockArc;
		const float rest = 1.0f - eased;
		const Vector2 point = from * (rest * rest) + control * (2.0f * rest * eased) + slot * (eased * eased);
		const float startScale = clockSourceRate_ * kClockSpawnRate;
		const float puffRate = std::clamp(flyAge / kClockLaunchPopTime, 0.0f, 1.0f);
		const float puff = 1.0f + kClockLaunchPop * std::sin(std::numbers::pi_v<float> * puffRate);
		clock_.SetOffset(point);
		clock_.SetScaleRate((startScale + (slotScale - startScale) * eased) * puff);
		clock_.SetRotateOffset(std::numbers::pi_v<float> * 2.0f * kClockSpinTurns * eased);
		clock_.SetAlpha(alpha);
		clock_.Update();
	}

	//数字の影と数字を描く
	void DamageFormula::DrawDigits(Digits& digits)
	{
		for (int32_t i = 0; i < digits.count; ++i)
		{
			digits.shadows[static_cast<size_t>(i)].Draw();
			digits.faces[static_cast<size_t>(i)].Draw();
		}
	}

	//出ているかたまりと顔と時計を、合計が出るまで描く
	void DamageFormula::Draw()
	{
		using namespace BossDamageConfig;
		if (!isActive_ || time_ >= totalTime_)
		{
			return;
		}
		for (Term* term : { &base_, &rate_, &bonus_ })
		{
			if (!term->isUsed || time_ < term->appear)
			{
				continue;
			}
			if (term->hasSign)
			{
				term->signShadow.Draw();
				term->sign.Draw();
			}
			DrawDigits(term->digits);
		}
		if (rate_.isUsed && time_ >= rate_.appear)
		{
			face_.Draw();
			if (angerStage_ > 0)
			{
				angerFaces_[static_cast<size_t>(angerStage_ - 1)].Draw();
			}
		}
		if (bonus_.isUsed && time_ >= bonus_.appear + kClockLaunchDelay)
		{
			clock_.Draw();
		}
	}

	//式をすぐに消す
	void DamageFormula::Clear()
	{
		isActive_ = false;
	}
}
