#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include "../../Config/BossDamageConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	//ボスの落下ダメージの計算を、頭の上に「100×4+30」と1つずつポンと並べて見せる。数字も記号も1文字ずつ同じ間で並べる
	//×4の上には怒ったボスの顔、+30の上には上のタイマーから飛んできた時計を浮かべ、並びきったらまん中へ吸いこむ
	//顔と時計まで入れたいちばん上が、上のHPゲージやタイマーにかぶらないように、式を下へずらす
	class DamageFormula
	{
	public:
		void Initialize(); //数字と記号と顔と時計の絵を読みこんで、置き場所をParamEditorに出す
		//baseに倍率rateをかけてbonusを足す式を始める。angerStageは怒りの段階で、怒った顔を選ぶ。倍率が1でボーナスが0なら式は出さない
		void Start(int32_t base, int32_t rate, int32_t angerStage, int32_t bonus);
		//出してからtime秒の式を、headのボスの頭の上の画面の位置に置く
		void Update(float time, const RyoEngine::Vector2& head);
		void Draw();
		void Clear(); //式をすぐに消す

		bool IsActive() const { return isActive_; } //式を出しているか
		float GetTotalTime() const { return totalTime_; } //式を吸いこみきって合計を出す秒数で、式がなければ0
		void SetClockSource(const UiRect& rect); //上のタイマーが画面のrectの所に出ている
		bool IsClockLaunched() const { return isClockLaunched_; } //上のタイマーから時計が飛び出したか
		const RyoEngine::Vector2& GetRow() const { return row_; } //いま式を置いている、式のまん中の画面の位置
		float GetSafeTop() const { return safeTop_; } //式と合計のいちばん上をこれより下にする画面の高さ

	private:
		//数字を桁ごとに並べる絵と影
		struct Digits
		{
			std::array<UiSprite, BossDamageConfig::kFormulaMaxDigits> faces; //数字
			std::array<UiSprite, BossDamageConfig::kFormulaMaxDigits> shadows; //数字のうしろの影
			int32_t count = 0; //出している桁の数
		};

		//式のかたまり1つで、記号と数字と上に浮かべる絵
		struct Term
		{
			UiSprite sign; //×か+で、はじめのかたまりにはない
			UiSprite signShadow; //記号のうしろの影
			Digits digits; //数字
			bool hasSign = false; //記号があるか
			bool isUsed = false; //このかたまりを出すか
			float signRate = 1.0f; //記号の絵の大きさの倍率で、見た目の幅を数字にそろえる
			float appear = 0.0f; //出す秒数
			int32_t firstSlot = 0; //式の左から数えた、かたまりのはじめの文字の番号
		};

		//digitsの数字の絵をvalueにする
		static void SetDigits(Digits& digits, int32_t value);
		//digitsの桁をfirstから右へstepずつ並べる
		static void PlaceDigits(Digits& digits, const RyoEngine::Vector2& first, float step, float scale, float alpha);
		static void DrawDigits(Digits& digits);
		//termを、式のまん中rowから、吸いこむ割合mergeで置く
		void PlaceTerm(Term& term, const RyoEngine::Vector2& row, float time, float merge);
		//上に浮かべる顔か時計の、吸いこむ前の置き場所で、かたまりのまん中の上
		RyoEngine::Vector2 IconSlot(const Term& term, const RyoEngine::Vector2& row) const;
		float SlotX(int32_t slot) const; //式のまん中から見た、左から数えてslot番めの文字のまん中のピクセル
		int32_t SlotCount(const Term& term) const; //かたまりの文字の数
		//headの上に式のまん中を置き、顔と時計まで入れたいちばん上が上のUIにかぶるなら下へずらす
		RyoEngine::Vector2 MakeRow(const RyoEngine::Vector2& head) const;
		//時計をタイマーからslotへ飛ばし、着いたらslotにslotScaleの大きさで置く
		void PlaceClock(const RyoEngine::Vector2& slot, float slotScale, float time, float alpha);
		float LandTime() const; //時計が着く秒数

		Term base_; //落下ダメージ
		Term rate_; //×怒りの倍率
		Term bonus_; //+残り時間のボーナス
		UiSprite face_; //ボスの顔
		std::array<UiSprite, 4> angerFaces_; //怒りの段階の1から4の、顔に重ねる怒った顔
		UiSprite clock_; //上のタイマーから飛んでくる時計
		int32_t angerStage_ = 0; //怒りの段階
		float time_ = 0.0f; //出してからの秒数
		int32_t slotCount_ = 0; //式の文字の数
		RyoEngine::Vector2 row_{}; //いま式を置いている、式のまん中の画面の位置
		float totalTime_ = 0.0f; //式を吸いこみきって合計を出す秒数
		float mergeStart_ = 0.0f; //まん中へ吸いこみ始める秒数
		bool isActive_ = false; //式を出しているか
		bool isClockLaunched_ = false; //上のタイマーから時計が飛び出したか
		RyoEngine::Vector2 clockSource_ = { 960.0f, 110.0f }; //上のタイマーのまん中の画面の位置
		float clockSourceRate_ = 1.0f; //上のタイマーの、時計の絵に対する大きさ
		float baseClockWidth_ = 0.0f; //時計の絵を等倍で出したときの横のピクセル
		float formulaLift_ = BossDamageConfig::kFormulaLift; //式を出す高さで、ParamEditorで変えられる
		float termScale_ = BossDamageConfig::kTermScale; //式の絵の大きさで、ParamEditorで変えられる
		float iconLift_ = BossDamageConfig::kIconLift; //顔と時計を浮かべる高さで、ParamEditorで変えられる
		float faceScale_ = BossDamageConfig::kFaceScale; //ボスの顔の大きさで、ParamEditorで変えられる
		float clockScale_ = BossDamageConfig::kClockScale; //着いた時計の大きさで、ParamEditorで変えられる
		float glyphAdvance_ = BossDamageConfig::kGlyphAdvance; //1文字の間で、ParamEditorで変えられる
		float safeTop_ = BossDamageConfig::kSafeTop; //いちばん上をこれより下にする画面の高さで、ParamEditorで変えられる
	};
}
