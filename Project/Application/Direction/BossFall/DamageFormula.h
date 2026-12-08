#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include "../../Config/BossDamageConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	//ボスの落下ダメージの計算を、頭の上に「100×1.35+30」と1つずつポンと並べて見せる。数字も記号も、色がついた所どうしのすきまが同じになるように並べる
	//×1.35の上には右下の防御低下ゲージから飛んできた盾、+30の上には上のタイマーから飛んできた時計を浮かべ、並びきったらまん中へ吸いこむ
	//盾と時計まで入れたいちばん上が、上のHPゲージやタイマーにかぶらないように、式を下へずらす
	class DamageFormula
	{
	public:
		void Initialize(); //数字と記号と点と盾と時計の絵を読みこんで、置き場所をParamEditorに出す
		//baseに、100倍した倍率rateHundredthsをかけてbonusを足す式を始める。倍率が1でボーナスが0なら式は出さない
		void Start(int32_t base, int32_t rateHundredths, int32_t bonus);
		//出してからtime秒の式を、headのボスの頭の上の画面の位置に置く
		void Update(float time, const RyoEngine::Vector2& head);
		void Draw();
		void Clear(); //式をすぐに消す

		bool IsActive() const { return isActive_; } //式を出しているか
		float GetTotalTime() const { return totalTime_; } //式を吸いこみきって合計を出す秒数で、式がなければ0
		void SetClockSource(const UiRect& rect) { SetSource(clock_, rect); } //上のタイマーが画面のrectの所に出ている
		void SetShieldSource(const UiRect& rect) { SetSource(shield_, rect); } //右下の防御低下ゲージの盾が画面のrectの所に出ている
		bool IsClockLaunched() const { return clock_.isLaunched; } //上のタイマーから時計が飛び出したか
		bool ConsumeShieldLaunch(); //防御低下ゲージから盾が飛び出したフレームならtrueを返して忘れる
		const RyoEngine::Vector2& GetRow() const { return row_; } //いま式を置いている、式のまん中の画面の位置
		float GetSafeTop() const { return safeTop_; } //式と合計のいちばん上をこれより下にする画面の高さ

	private:
		//数字を桁ごとに並べる絵と影と、小数の点
		struct Digits
		{
			std::array<UiSprite, BossDamageConfig::kFormulaMaxDigits> faces; //数字
			std::array<UiSprite, BossDamageConfig::kFormulaMaxDigits> shadows; //数字のうしろの影
			std::array<int32_t, BossDamageConfig::kFormulaMaxDigits> values{}; //それぞれの桁の数
			std::array<float, BossDamageConfig::kFormulaMaxDigits> centers{}; //式のまん中から見た、それぞれの桁の字のまん中の横の位置で、大きさの倍率をかける前のピクセル
			UiSprite dot; //小数の点
			UiSprite dotShadow; //小数の点のうしろの影
			float dotCenter = 0.0f; //小数の点のまん中の横の位置
			int32_t count = 0; //出している桁の数
			bool hasDot = false; //小数の点を出すか
		};

		//式のかたまり1つで、記号と数字
		struct Term
		{
			UiSprite sign; //×か+で、はじめのかたまりにはない
			UiSprite signShadow; //記号のうしろの影
			Digits digits; //数字
			bool hasSign = false; //記号があるか
			bool isUsed = false; //このかたまりを出すか
			float signRate = 1.0f; //記号の絵の大きさの倍率で、見た目の幅を数字にそろえる
			float signInkLeft = 0.0f; //記号の絵で色がついている所の左はし
			float signInkRight = 0.0f; //記号の絵で色がついている所の右はし
			float signCenter = 0.0f; //記号の字のまん中の横の位置
			float middle = 0.0f; //かたまりのまん中の横の位置で、この上に盾や時計を浮かべる
			float appear = 0.0f; //出す秒数
		};

		//ゲージやタイマーからかたまりの上へ飛んでくる絵
		struct Flyer
		{
			UiSprite sprite; //盾か時計
			RyoEngine::Vector2 source = { 960.0f, 110.0f }; //飛び出すもとの絵のまん中の画面の位置
			float sourceRate = 1.0f; //飛び出すもとの絵の、この絵に対する大きさ
			float baseWidth = 0.0f; //この絵を等倍で出したときの横のピクセル
			float launch = 0.0f; //飛び出す秒数
			bool isLaunched = false; //飛び出したか
		};

		static void SetSource(Flyer& flyer, const UiRect& rect); //飛び出すもとの絵が画面のrectの所に出ている
		//digitsの数字の絵をvalueにして、hasDotなら下2けたの前に小数の点を入れる
		static void SetDigits(Digits& digits, int32_t value, bool hasDot);
		//termの記号と数字と点の横の位置を、cursorから右へ1文字ずつ決めて、cursorを進める。gapは字と字のすきま
		static void LayOut(Term& term, float& cursor, float gap);
		static void DrawDigits(Digits& digits);
		//termを、式のまん中rowから、吸いこむ割合mergeで置く
		void PlaceTerm(Term& term, const RyoEngine::Vector2& row, float time, float merge);
		//flyerを飛び出すもとからslotへ飛ばし、着いたらslotにslotScaleの大きさで置く
		static void PlaceFlyer(Flyer& flyer, const RyoEngine::Vector2& slot, float slotScale, float time, float alpha);
		//termの上に浮かべる絵の、吸いこむ前の置き場所
		RyoEngine::Vector2 IconSlot(const Term& term, const RyoEngine::Vector2& row) const;
		//headの上に式のまん中を置き、盾と時計まで入れたいちばん上が上のUIにかぶるなら下へずらす
		RyoEngine::Vector2 MakeRow(const RyoEngine::Vector2& head) const;

		Term base_; //落下ダメージ
		Term rate_; //×防御低下の倍率
		Term bonus_; //+残り時間のボーナス
		Flyer shield_; //防御低下ゲージから飛んでくる盾
		Flyer clock_; //上のタイマーから飛んでくる時計
		float time_ = 0.0f; //出してからの秒数
		RyoEngine::Vector2 row_{}; //いま式を置いている、式のまん中の画面の位置
		float totalTime_ = 0.0f; //式を吸いこみきって合計を出す秒数
		float mergeStart_ = 0.0f; //まん中へ吸いこみ始める秒数
		bool isActive_ = false; //式を出しているか
		bool isShieldLaunchNotified_ = false; //盾が飛び出したのを伝えたか
		float formulaLift_ = BossDamageConfig::kFormulaLift; //式を出す高さで、ParamEditorで変えられる
		float termScale_ = BossDamageConfig::kTermScale; //式の絵の大きさで、ParamEditorで変えられる
		float iconLift_ = BossDamageConfig::kIconLift; //盾と時計を浮かべる高さで、ParamEditorで変えられる
		float shieldScale_ = BossDamageConfig::kShieldScale; //着いた盾の大きさで、ParamEditorで変えられる
		float clockScale_ = BossDamageConfig::kClockScale; //着いた時計の大きさで、ParamEditorで変えられる
		float glyphGap_ = BossDamageConfig::kGlyphGap; //字と字のすきまで、ParamEditorで変えられる
		float safeTop_ = BossDamageConfig::kSafeTop; //いちばん上をこれより下にする画面の高さで、ParamEditorで変えられる
	};
}
