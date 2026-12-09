#pragma once
#include <RyoEngine.h>
#include "../../Config/TalkConfig.h"
#include "../../UI/UiSprite.h"
#include "TalkTail.h"
#include <array>
#include <cstdint>
#include <random>
#include <vector>

namespace App
{
	//戦っている間、ボスの頭の上へ時々出すとげとげのふきだし。出すたびにセリフをランダムに1つ選ぶ
	//待つ秒数が過ぎたらドン！と出てガタガタ揺れ、しばらく出したらしゅっと消えて、また待つ
	//頭のまわりの置き場所の候補から、プレイヤーやUIや画面のはしにかぶらない所を選び、そこへすっと寄る
	class BossTalkBubble
	{
	public:
		//ふきだしの絵を読み、秒数や大きさをParamEditorに出す
		void Initialize();
		//すぐに消して、待つところからやり直す
		void HideNow();
		void ShowTimeUp(); //時間切れのセリフをすぐに出す
		//1フレーム進めて、ボスの足元bossFeetから頭の位置を画面に映し、そこへ付いていく。isActiveでない間は出さず、出ていたら消し始める
		//プレイヤーの足元playerFeetとUIの四角uiにかぶらない置き場所を選ぶ
		void Update(float deltaTime, bool isActive, const RyoEngine::Camera& camera, const RyoEngine::Vector3& bossFeet, const RyoEngine::Vector3& playerFeet, const std::vector<UiRect>& ui);
		void Draw();

	private:
		//頭のまわりの置き場所の候補
		struct Candidate
		{
			const char* name; //ParamEditorに出す名前
			RyoEngine::Vector2 offset; //ボスの頭の画面の位置から、ふきだしのまん中をずらすピクセル
			bool isUsed; //候補にするか
		};

		//今のふきだし
		enum class State
		{
			Wait, //出していなくて、次に出すまで待っている
			Open, //ドン！と出ている途中
			Show, //出している
			Close, //しゅっと消えている途中
		};

		void SetState(State state); //ふきだしを変える
		void ChooseLine(); //出すセリフをランダムに選ぶ
		float GetScale() const; //今の大きさの倍率
		float GetAlpha() const; //今の濃さ
		RyoEngine::Vector2 GetShake() const; //出た瞬間のガタガタ
		static RyoEngine::Vector2 ToScreen(const RyoEngine::Camera& camera, const RyoEngine::Vector3& world); //3Dの位置を画面のピクセルの位置へ変える
		UiRect MakePlayerRect(const RyoEngine::Camera& camera, const RyoEngine::Vector3& playerFeet) const; //プレイヤーを囲む箱を画面に映した四角
		RyoEngine::Vector2 GetHalfSize() const; //動きを入れないときのふきだしの大きさの半分
		float GetOverlap(const RyoEngine::Vector2& center, const UiRect& player, const std::vector<UiRect>& ui) const; //まん中がcenterのふきだしが、プレイヤーとUIと画面の外にかぶる広さ
		void ChoosePlace(const UiRect& player, const std::vector<UiRect>& ui, bool isFirst); //置き場所の候補を選び直す。isFirstなら一番かぶらない所へすぐ決める

		UiSprite base_; //ふきだし
		std::array<UiSprite, TalkConfig::kBossBattleLines.size()> lines_; //全部のセリフ
		UiSprite timeUpLine_; //時間切れのセリフ
		bool isTimeUpLine_ = false;
		size_t lineIndex_ = 0; //今出しているセリフの番号
		std::mt19937 random_{ std::random_device{}() }; //セリフを選ぶ乱数
		RyoEngine::Vector2 headScreen_{}; //ボスの頭の画面の位置
		bool isPlaced_ = false; //頭の画面の位置を一度でも決めたか
		TalkTail tail_; //ふきだしからボスへ並べる丸
		int32_t choice_ = 0; //今使っている置き場所の候補の番号
		RyoEngine::Vector2 shownOffset_{}; //今の頭からのずれで、選んだ候補へすっと寄っていく
		float switchTimer_ = 0.0f; //置き場所を変えてからの秒数
		State state_ = State::Wait;
		float timer_ = 0.0f; //今のふきだしに入ってからの秒数

		//ParamEditorでずらす値
		float waitTime_ = 6.0f; //消えてから次に出すまでの秒数
		float showTime_ = 2.5f; //出しておく秒数
		float openTime_ = 0.14f; //ドン！と縮みきるまでの秒数
		float closeTime_ = 0.15f; //しゅっと消えるまでの秒数
		float scale_ = 0.5f; //ふきだしの大きさ
		float headHeight_ = 6.3f; //ボスの足元から頭までの高さ
		std::array<Candidate, 5> candidates_ = { {
			{ "上", { 0.0f, -120.0f }, true },
			{ "左上", { -260.0f, -90.0f }, true },
			{ "右上", { 260.0f, -90.0f }, true },
			{ "左", { -340.0f, 20.0f }, true },
			{ "右", { 340.0f, 20.0f }, true } } };
		float followSpeed_ = 10.0f; //選んだ置き場所へ寄っていく速さ
		float switchCooldown_ = 0.5f; //置き場所を変えてから次に変えられるまでの秒数
		float switchRate_ = 0.3f; //かぶる広さがこの割合より多く減るときだけ置き場所を変える
		float playerHeight_ = 3.3f; //プレイヤーの足元から頭までの高さ
		float playerHalfWidth_ = 0.9f; //プレイヤーの横の幅の半分
		float playerWeight_ = 2.0f; //プレイヤーにかぶる広さにかける重さで、UIよりかぶらせたくない
		float screenMargin_ = 24.0f; //ふきだしを画面のはしから離すピクセル
		RyoEngine::Vector2 lineOffset_{}; //ふきだしの中でセリフをずらすピクセル
		float lineScale_ = 1.0f; //ふきだしの大きさに対するセリフの大きさの倍率
	};
}
