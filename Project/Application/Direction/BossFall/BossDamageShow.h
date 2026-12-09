#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include <random>
#include <vector>
#include "../../Config/BossDamageConfig.h"
#include "../../UI/UiSprite.h"
#include "DamageFormula.h"

namespace App
{
	class StageCamera;

	//ボスが落ちてドスンとダメージを受けた瞬間に、星と積み木のかけらをはじけさせ、頭の上にダメージを出す
	//落下ダメージは「100 ×4 +30」の式を1つずつ並べてから吸いこみ、合計をドン！と大きく出す。タコ殴りの1発はすぐ数字だけ出す
	class BossDamageShow
	{
	public:
		BossDamageShow() = default;
		~BossDamageShow() = default;

		//積み木のかけらのモデルを持つのでコピーとムーブを禁止する
		BossDamageShow(const BossDamageShow&) = delete;
		BossDamageShow& operator=(const BossDamageShow&) = delete;
		BossDamageShow(BossDamageShow&&) = delete;
		BossDamageShow& operator=(BossDamageShow&&) = delete;

		void Initialize(); //数字の絵と式とかけらのモデルと星を用意する
		//feetの所でdamageのダメージを受けたので、すぐに数字を出す
		void Play(const RyoEngine::Vector3& feet, int32_t damage);
		//feetの所で落下ダメージtotalを受けた。baseに100倍した防御低下の倍率rateHundredthsをかけてbonusを足した式を見せてから、合計をドン！と出す
		void PlayFormula(const RyoEngine::Vector3& feet, int32_t base, int32_t rateHundredths, int32_t bonus, int32_t total);
		//1フレーム進めて、数字をcameraで見たボスの頭の上に置く
		void Update(float deltaTime, const StageCamera& camera);
		void Draw(bool isNumberShown); //かけらと、isNumberShownならダメージの式と数字を描く
		void Clear(); //数字とかけらと星をすぐに消す
		void SetClockSource(const UiRect& rect) { formula_.SetClockSource(rect); } //上のタイマーが画面のrectの所に出ている
		bool IsClockLaunched() const { return formula_.IsClockLaunched(); } //上のタイマーから時計が飛び出したか
		void SetShieldSource(const UiRect& rect) { formula_.SetShieldSource(rect); } //右下の防御低下ゲージの盾が画面のrectの所に出ている
		bool ConsumeShieldLaunch() { return formula_.ConsumeShieldLaunch(); } //防御低下ゲージから盾が飛び出したフレームならtrueを返して忘れる
		float GetHoldTime() const; //式から合計まで見せるために、出してからカメラを寄せておく秒数で、式がなければ0
		bool ConsumeTotalImpact(); //合計が叩きつけられて着いたフレームならtrueを返して忘れる

	private:
		//はじけ飛ぶ積み木のかけら1つ
		struct Chip
		{
			std::unique_ptr<RyoEngine::Model> model;
			RyoEngine::Vector3 position{};
			RyoEngine::Vector3 velocity{};
			RyoEngine::Vector3 rotate{}; //度
			RyoEngine::Vector3 spin{}; //1秒に回る度
			float size = 0.3f;
			float age = 0.0f; //出てからの秒数
		};

		//feetで星をはじけさせ、かけらをまわりへ飛ばす
		void Burst(const RyoEngine::Vector3& feet);
		void UpdateChips(float deltaTime); //かけらを重力で落としながら回す
		void UpdateNumber(const StageCamera& camera); //数字を飛び出させて上げ、消す
		void SetNumber(int32_t value); //ダメージの数字の絵をvalueにする
		float Random(float min, float max); //minからmaxの乱数

		std::array<UiSprite, BossDamageConfig::kMaxDigits> digits_; //数字
		std::array<UiSprite, BossDamageConfig::kMaxDigits> shadows_; //数字のうしろの影
		std::array<int32_t, BossDamageConfig::kMaxDigits> values_{}; //それぞれの桁の数
		DamageFormula formula_; //落下ダメージの式
		std::vector<Chip> chips_; //積み木のかけら
		std::mt19937 random_{ 7u }; //かけらの飛び方の乱数
		RyoEngine::Vector3 feet_{}; //ダメージを受けたボスの足元
		int32_t digitCount_ = 0; //出している桁の数
		float totalTime_ = 0.0f; //合計の数字を出す秒数で、式がなければ0
		float showTime_ = BossDamageConfig::kShowTime; //数字が消え始めるまでの秒数
		bool isTotalShown_ = false; //合計の数字を出したか
		bool isTotalLanded_ = false; //合計が叩きつけられて着いたか
		bool isTotalImpact_ = false; //合計が着いたのをまだ伝えていないか
		float timer_ = -1.0f; //出してからの秒数で、マイナスなら出していない
		float digitGap_ = BossDamageConfig::kDigitGap; //となりの数字の、色がついた所どうしのすきまで、ParamEditorで変えられる
		float digitScale_ = BossDamageConfig::kDigitScale; //数字の絵の大きさの倍率で、ParamEditorで変えられる
	};
}
