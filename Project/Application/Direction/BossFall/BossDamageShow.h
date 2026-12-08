#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include <random>
#include <vector>
#include "../../Config/BossDamageConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	class StageCamera;

	//ボスが落ちてドスンとダメージを受けた瞬間に、頭の上にダメージの数字をポンと出し、星と積み木のかけらをはじけさせる
	//残り時間のボーナスがあれば、+の数字を出して上のタイマーから時計を飛ばしてきて、ダメージの数字へ吸いこませて数字を増やす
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

		void Initialize(); //数字の絵と時計と+とかけらのモデルと星を用意する
		//feetの所でdamageのダメージを受け、あとからbonusが足される。bonusが0ならボーナスは出さない
		void Play(const RyoEngine::Vector3& feet, int32_t damage, int32_t bonus);
		//1フレーム進めて、数字をcameraで見たボスの頭の上に置く
		void Update(float deltaTime, const StageCamera& camera);
		void Draw();
		void Clear(); //数字とかけらと星をすぐに消す
		void SetClockSource(const UiRect& rect); //上のタイマーが画面のrectの所に出ている
		bool IsClockLaunched() const { return isClockLaunched_; } //上のタイマーから時計が飛び出したか
		float GetBonusEndTime() const; //ボーナスで数字が増えきる、出してからの秒数で、ボーナスがなければ0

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

		void UpdateChips(float deltaTime); //かけらを重力で落としながら回す
		void UpdateNumber(const StageCamera& camera); //数字を飛び出させて上げ、消す
		//ボーナスを飛び出させ、mainCenterのダメージの数字へ飛ばす。headはボスの頭の上の画面の位置
		void UpdateBonus(const RyoEngine::Vector2& head, const RyoEngine::Vector2& mainCenter, float rise);
		//時計をタイマーからslotへ飛ばし、着いたらslotにslotScaleの大きさで置く
		void UpdateClock(const RyoEngine::Vector2& slot, float slotScale, float alpha);
		void SetNumber(int32_t value); //ダメージの数字の絵をvalueにする
		float GetLaunchTime() const; //タイマーから時計が飛び出す秒数
		float GetLandTime() const; //時計が+の横に着く秒数
		float GetFlyStart() const; //ボーナスが飛び始める秒数
		float GetArriveTime() const; //ボーナスが吸いこまれる秒数
		float Random(float min, float max); //minからmaxの乱数

		std::array<UiSprite, BossDamageConfig::kMaxDigits> digits_; //数字
		std::array<UiSprite, BossDamageConfig::kMaxDigits> shadows_; //数字のうしろの影
		UiSprite clock_; //ボーナスの時計
		UiSprite plus_; //ボーナスの+
		UiSprite plusShadow_; //+のうしろの影
		std::array<UiSprite, BossDamageConfig::kMaxBonusDigits> bonusDigits_; //ボーナスの数字
		std::array<UiSprite, BossDamageConfig::kMaxBonusDigits> bonusShadows_; //ボーナスの数字のうしろの影
		std::vector<Chip> chips_; //積み木のかけら
		std::mt19937 random_{ 7u }; //かけらの飛び方の乱数
		RyoEngine::Vector3 feet_{}; //ダメージを受けたボスの足元
		int32_t digitCount_ = 0; //出している桁の数
		int32_t damage_ = 0; //ボーナスを足す前のダメージ
		int32_t bonus_ = 0; //残り時間のボーナス
		int32_t shownValue_ = -1; //今出しているダメージの数字
		int32_t bonusDigitCount_ = 0; //ボーナスの桁の数
		bool isBonusShown_ = false; //ボーナスを描くか
		bool isBonusArrived_ = false; //ボーナスがダメージの数字へ吸いこまれたか
		bool isClockLaunched_ = false; //上のタイマーから時計が飛び出したか
		RyoEngine::Vector2 clockSource_ = { 960.0f, 110.0f }; //上のタイマーのまん中の画面の位置
		float clockSourceRate_ = 1.0f; //上のタイマーの、時計の絵に対する大きさ
		float baseClockWidth_ = 0.0f; //時計の絵を等倍で出したときの横のピクセル
		float showTime_ = BossDamageConfig::kShowTime; //数字が消え始めるまでの秒数で、ボーナスがあると長くなる
		float timer_ = -1.0f; //出してからの秒数で、マイナスなら出していない
		float digitSpacing_ = BossDamageConfig::kDigitSpacing; //数字と数字の間のピクセルで、ParamEditorで変えられる
		float digitScale_ = BossDamageConfig::kDigitScale; //数字の絵の大きさの倍率で、ParamEditorで変えられる
		RyoEngine::Vector2 bonusOffset_ = BossDamageConfig::kBonusOffset; //ボーナスの+のずれで、ParamEditorで変えられる
		RyoEngine::Vector2 clockOffset_ = BossDamageConfig::kClockOffset; //時計の+からのずれで、ParamEditorで変えられる
		float clockScale_ = BossDamageConfig::kClockScale; //時計の大きさで、ParamEditorで変えられる
		float bonusDigitScale_ = BossDamageConfig::kBonusDigitScale; //+とボーナスの数字の大きさで、ParamEditorで変えられる
		float bonusDigitSpacing_ = BossDamageConfig::kBonusDigitSpacing; //+とボーナスの数字の間で、ParamEditorで変えられる
	};
}
