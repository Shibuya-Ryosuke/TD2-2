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

		//数字の絵で色がついている所の幅
		float DigitInkWidth(int32_t digit)
		{
			using namespace BossDamageConfig;
			const size_t index = static_cast<size_t>(std::clamp(digit, 0, 9));
			return kDigitInkRight[index] - kDigitInkLeft[index];
		}

		//数字の絵で色がついている所のまん中が、絵のまん中から右へずれているピクセル
		float DigitInkOffset(int32_t digit)
		{
			using namespace BossDamageConfig;
			const size_t index = static_cast<size_t>(std::clamp(digit, 0, 9));
			return (kDigitInkLeft[index] + kDigitInkRight[index] - kDigitImageWidth) * 0.5f;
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

	//数字と記号と点と盾と時計の絵を読みこんで、置き場所をParamEditorに出す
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
			//点の絵はピンクなので、ピンクを打ち消す色をかけて数字と同じ色にする
			const auto tint = [](const Vector4& color)
			{
				return Vector4{ color.x * kDotTint.x, color.y * kDotTint.y, color.z * kDotTint.z, color.w * kDotTint.w };
			};
			LoadSign(digits.dot, digits.dotShadow, kDotTexture, tint(colors[t]), tint(shadowColors[t]));
		}
		LoadSign(rate_.sign, rate_.signShadow, kKakeTexture, kRateColor, kRateShadowColor);
		LoadSign(bonus_.sign, bonus_.signShadow, kPlusTexture, kBonusColor, kBonusShadowColor);
		base_.hasSign = false;
		rate_.hasSign = true;
		bonus_.hasSign = true;
		rate_.signRate = kKakeRate;
		bonus_.signRate = kPlusRate;
		rate_.signInkLeft = kKakeInkLeft;
		rate_.signInkRight = kKakeInkRight;
		bonus_.signInkLeft = kPlusInkLeft;
		bonus_.signInkRight = kPlusInkRight;

		//盾は画面と同じ大きさの絵なので、盾の所だけ切り出す
		shield_.sprite.Load(kShieldTexture, { 0.0f, 0.0f }, Anchor::Center);
		clock_.sprite.Load(kClockTexture, { 0.0f, 0.0f }, Anchor::Center);
		for (Flyer* flyer : { &shield_, &clock_ })
		{
			UiRect rect{};
			if (flyer->sprite.GetScreenRect(rect))
			{
				flyer->baseWidth = rect.max.x - rect.min.x;
			}
		}
		isActive_ = false;

		ParamEditor::BeginGroup("ダメージの計算 5");
		ParamEditor::RegisterValue("式を出す頭の上からの高さ", &formulaLift_, 1.0f, -400.0f, 600.0f);
		ParamEditor::RegisterValue("式の大きさ", &termScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::RegisterValue("字と字のすきまのピクセル", &glyphGap_, 1.0f, -100.0f, 200.0f);
		ParamEditor::RegisterValue("いちばん上にしてよい画面の高さ", &safeTop_, 1.0f, 0.0f, 1080.0f);
		ParamEditor::RegisterValue("盾と時計を浮かべる高さ", &iconLift_, 1.0f, 0.0f, 400.0f);
		ParamEditor::RegisterValue("盾の大きさ", &shieldScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::RegisterValue("時計の大きさ", &clockScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::EndGroup();
	}

	//digitsの数字の絵をvalueにして、hasDotなら下2けたの前に小数の点を入れる
	void DamageFormula::SetDigits(Digits& digits, int32_t value, bool hasDot)
	{
		std::string text = std::to_string(std::max(value, 0));
		//小数の点を入れるときは、0.05のように点の前に必ず1けたあるようにする
		while (hasDot && text.size() < 3)
		{
			text.insert(text.begin(), '0');
		}
		digits.count = std::min(static_cast<int32_t>(text.size()), BossDamageConfig::kFormulaMaxDigits);
		digits.hasDot = hasDot && digits.count >= 3;
		for (int32_t i = 0; i < digits.count; ++i)
		{
			const int32_t digit = text[static_cast<size_t>(i)] - '0';
			digits.values[static_cast<size_t>(i)] = digit;
			const std::string path = DigitPath(digit);
			digits.faces[static_cast<size_t>(i)].SetTexture(path);
			digits.shadows[static_cast<size_t>(i)].SetTexture(path);
		}
	}

	//termの記号と数字と点の横の位置を、cursorから右へ1文字ずつ決める
	//絵ごとに字の太さがちがうので、色がついた所の幅で並べ、どの字と字のあいだもgapのすきまにする。点の両どなりだけはせまいすきま
	void DamageFormula::LayOut(Term& term, float& cursor, float gap)
	{
		using namespace BossDamageConfig;
		const float start = cursor;
		if (term.hasSign)
		{
			const float width = (term.signInkRight - term.signInkLeft) * term.signRate;
			term.signCenter = cursor + width * 0.5f;
			cursor += width + gap;
		}
		Digits& digits = term.digits;
		for (int32_t i = 0; i < digits.count; ++i)
		{
			if (digits.hasDot && i == digits.count - 2)
			{
				const float width = (kDotInkRight - kDotInkLeft) * kDotRate;
				cursor += kDotGap - gap;
				digits.dotCenter = cursor + width * 0.5f;
				cursor += width + kDotGap;
			}
			const float width = DigitInkWidth(digits.values[static_cast<size_t>(i)]);
			digits.centers[static_cast<size_t>(i)] = cursor + width * 0.5f;
			cursor += width + gap;
		}
		term.middle = (start + cursor - gap) * 0.5f;
	}

	//倍率が1でなければ×のかたまり、ボーナスがあれば+のかたまりを使い、1つずつ出す秒数と横の並びを決める
	void DamageFormula::Start(int32_t base, int32_t rateHundredths, int32_t bonus)
	{
		using namespace BossDamageConfig;
		SetDigits(base_.digits, base, false);
		SetDigits(rate_.digits, rateHundredths, true);
		SetDigits(bonus_.digits, bonus, false);
		base_.isUsed = true;
		rate_.isUsed = rateHundredths != 100;
		bonus_.isUsed = bonus > 0;
		isActive_ = rate_.isUsed || bonus_.isUsed;
		shield_.isLaunched = false;
		clock_.isLaunched = false;
		isShieldLaunchNotified_ = false;
		totalTime_ = 0.0f;
		mergeStart_ = 0.0f;
		if (!isActive_)
		{
			return;
		}

		//はじめのかたまりから順に出し、最後のかたまりがポンと出きって、盾と時計も着いたら吸いこむ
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
		shield_.launch = rate_.appear + kIconLaunchDelay;
		clock_.launch = bonus_.appear + kIconLaunchDelay;
		float ready = last + kPopTime * 2.0f;
		if (rate_.isUsed)
		{
			ready = std::max(ready, shield_.launch + kIconFlyTime + kPopTime);
		}
		if (bonus_.isUsed)
		{
			ready = std::max(ready, clock_.launch + kIconFlyTime + kPopTime);
		}
		mergeStart_ = ready + kMergeHold;
		totalTime_ = mergeStart_ + kMergeTime;

		//使うかたまりを左から1文字ずつ並べ、全体の幅の半分だけずらして式のまん中をそろえる
		float cursor = 0.0f;
		for (Term* term : { &base_, &rate_, &bonus_ })
		{
			if (term->isUsed)
			{
				LayOut(*term, cursor, glyphGap_);
			}
		}
		const float half = (cursor - glyphGap_) * 0.5f;
		for (Term* term : { &base_, &rate_, &bonus_ })
		{
			term->signCenter -= half;
			term->middle -= half;
			term->digits.dotCenter -= half;
			for (float& center : term->digits.centers)
			{
				center -= half;
			}
		}
	}

	//飛び出すもとの絵が、画面のどこにどの大きさで出ているかを覚える
	void DamageFormula::SetSource(Flyer& flyer, const UiRect& rect)
	{
		flyer.source = (rect.min + rect.max) * 0.5f;
		if (flyer.baseWidth > 0.0f)
		{
			flyer.sourceRate = (rect.max.x - rect.min.x) / flyer.baseWidth;
		}
	}

	//防御低下ゲージから盾が飛び出したフレームならtrueを返して忘れる
	bool DamageFormula::ConsumeShieldLaunch()
	{
		if (!shield_.isLaunched || isShieldLaunchNotified_)
		{
			return false;
		}
		isShieldLaunchNotified_ = true;
		return true;
	}

	//上に浮かべる盾か時計の、吸いこむ前の置き場所で、かたまりのまん中の上
	Vector2 DamageFormula::IconSlot(const Term& term, const Vector2& row) const
	{
		return { row.x + term.middle * termScale_, row.y - iconLift_ };
	}

	//headの上に式のまん中を置き、盾と時計まで入れたいちばん上が上のUIにかぶるなら、かぶらない所まで下へずらす
	Vector2 DamageFormula::MakeRow(const Vector2& head) const
	{
		using namespace BossDamageConfig;
		Vector2 row = { head.x, head.y - formulaLift_ };
		float top = row.y - kGlyphHeight * termScale_ * 0.5f;
		float iconHeight = 0.0f;
		if (rate_.isUsed)
		{
			iconHeight = std::max(iconHeight, kShieldHeight * shieldScale_);
		}
		if (bonus_.isUsed)
		{
			iconHeight = std::max(iconHeight, kClockHeight * clockScale_);
		}
		if (iconHeight > 0.0f)
		{
			top = std::min(top, row.y - iconLift_ - iconHeight * 0.5f);
		}
		if (top < safeTop_)
		{
			row.y += safeTop_ - top;
		}
		return row;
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

		//×の上には防御低下ゲージから盾を、+の上には上のタイマーから時計を飛ばしてくる
		const std::array<Term*, 2> iconTerms = { &rate_, &bonus_ };
		const std::array<Flyer*, 2> flyers = { &shield_, &clock_ };
		const std::array<float, 2> scales = { shieldScale_, clockScale_ };
		for (size_t i = 0; i < flyers.size(); ++i)
		{
			if (!iconTerms[i]->isUsed)
			{
				continue;
			}
			Flyer& flyer = *flyers[i];
			if (time >= flyer.launch)
			{
				flyer.isLaunched = true;
			}
			float land = 1.0f;
			const float landTime = flyer.launch + kIconFlyTime;
			if (time >= landTime)
			{
				land = Bounce(time - landTime, kIconLandScale);
			}
			const Vector2 slot = IconSlot(*iconTerms[i], row);
			PlaceFlyer(flyer, row + (slot - row) * (1.0f - merge), scales[i] * shrink * land, time, alpha);
		}
	}

	//termの記号と数字と点を、ポンと出してから置く。吸いこむ割合mergeだけ式のまん中rowへ寄せる
	void DamageFormula::PlaceTerm(Term& term, const Vector2& row, float time, float merge)
	{
		using namespace BossDamageConfig;
		float pop = PopScale(time - term.appear, kTermPopScale);
		//盾や時計が着いたときに、かたまりももう一度ふくらむ
		const Flyer* flyer = nullptr;
		if (&term == &rate_)
		{
			flyer = &shield_;
		}
		if (&term == &bonus_)
		{
			flyer = &clock_;
		}
		if (flyer != nullptr && time >= flyer->launch + kIconFlyTime)
		{
			pop *= Bounce(time - (flyer->launch + kIconFlyTime), kIconLandScale);
		}
		const float together = 1.0f - merge;
		const float scale = termScale_ * pop * (1.0f - kMergeShrink * merge);
		const float alpha = 1.0f - Smooth((merge - 0.5f) / 0.5f);
		const float spread = termScale_ * together;
		const Vector2 shadowOffset = kTermShadowOffset * (scale / kTermScale);
		//centerは字のまん中なので、絵のまん中から字のまん中がずれているinkだけ絵を戻して置く
		const auto place = [&](UiSprite& face, UiSprite& shadow, const Vector2& center, float ink, float size)
		{
			const Vector2 position = { center.x - ink * size, center.y };
			shadow.SetOffset(position + shadowOffset);
			shadow.SetScaleRate(size);
			shadow.SetAlpha(alpha);
			shadow.Update();
			face.SetOffset(position);
			face.SetScaleRate(size);
			face.SetAlpha(alpha);
			face.Update();
		};
		if (term.hasSign)
		{
			const float ink = (term.signInkLeft + term.signInkRight - kSignImageWidth) * 0.5f;
			place(term.sign, term.signShadow, { row.x + term.signCenter * spread, row.y }, ink, scale * term.signRate);
		}
		Digits& digits = term.digits;
		for (int32_t i = 0; i < digits.count; ++i)
		{
			const size_t index = static_cast<size_t>(i);
			place(digits.faces[index], digits.shadows[index], { row.x + digits.centers[index] * spread, row.y }, DigitInkOffset(digits.values[index]), scale);
		}
		if (digits.hasDot)
		{
			const float ink = (kDotInkLeft + kDotInkRight - kDotImageWidth) * 0.5f;
			place(digits.dot, digits.dotShadow, { row.x + digits.dotCenter * spread, row.y + kDotDrop * scale }, ink, scale * kDotRate);
		}
	}

	//flyerを飛び出すもとからぷくっと飛び出させ、横へふくらんだ道でくるっと回りながらslotまで飛ばす。着いたらslotにくっつける
	void DamageFormula::PlaceFlyer(Flyer& flyer, const Vector2& slot, float slotScale, float time, float alpha)
	{
		using namespace BossDamageConfig;
		UiSprite& sprite = flyer.sprite;
		const float flyAge = time - flyer.launch;
		if (flyAge >= kIconFlyTime)
		{
			sprite.SetOffset(slot);
			sprite.SetScaleRate(slotScale);
			sprite.SetRotateOffset(0.0f);
			sprite.SetAlpha(alpha);
			sprite.Update();
			return;
		}
		const float eased = Smooth(std::max(flyAge, 0.0f) / kIconFlyTime);
		const Vector2 from = flyer.source;
		const Vector2 way = slot - from;
		const float length = std::sqrt(way.x * way.x + way.y * way.y);
		Vector2 side = { 0.0f, 0.0f };
		if (length > 0.001f)
		{
			side = { -way.y / length, way.x / length };
		}
		const Vector2 control = from + way * 0.5f + side * kIconArc;
		const float rest = 1.0f - eased;
		const Vector2 point = from * (rest * rest) + control * (2.0f * rest * eased) + slot * (eased * eased);
		const float startScale = flyer.sourceRate * kIconSpawnRate;
		const float puffRate = std::clamp(flyAge / kIconLaunchPopTime, 0.0f, 1.0f);
		const float puff = 1.0f + kIconLaunchPop * std::sin(std::numbers::pi_v<float> * puffRate);
		sprite.SetOffset(point);
		sprite.SetScaleRate((startScale + (slotScale - startScale) * eased) * puff);
		sprite.SetRotateOffset(std::numbers::pi_v<float> * 2.0f * kIconSpinTurns * eased);
		sprite.SetAlpha(alpha);
		sprite.Update();
	}

	//数字の影と数字と、点の影と点を描く
	void DamageFormula::DrawDigits(Digits& digits)
	{
		for (int32_t i = 0; i < digits.count; ++i)
		{
			digits.shadows[static_cast<size_t>(i)].Draw();
			digits.faces[static_cast<size_t>(i)].Draw();
		}
		if (digits.hasDot)
		{
			digits.dotShadow.Draw();
			digits.dot.Draw();
		}
	}

	//出ているかたまりと盾と時計を、合計が出るまで描く
	void DamageFormula::Draw()
	{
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
		if (rate_.isUsed && time_ >= shield_.launch)
		{
			shield_.sprite.Draw();
		}
		if (bonus_.isUsed && time_ >= clock_.launch)
		{
			clock_.sprite.Draw();
		}
	}

	//式をすぐに消す
	void DamageFormula::Clear()
	{
		isActive_ = false;
	}
}
