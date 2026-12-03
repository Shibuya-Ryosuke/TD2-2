#pragma once
#include <RyoEngine.h>
#include <array>
#include "../../Config/TalkConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	//画面のまん中に出すプレイヤーのセリフのふきだし
	//ぽよんと出て、Aで次のセリフへ進むたびに文字がぷるんとなり、最後のセリフでAを押すとしゅっと消える
	class PlayerTalk
	{
	public:
		void Initialize(); //ふきだしと「Aボタンでつぎ」と全部のセリフの絵を読む
		//first番目からcount個のセリフを読み始める
		void Begin(size_t first, size_t count);
		//1フレーム進めて、最後のセリフを読み終えて消えきったフレームだけtrue
		bool Update(float deltaTime);
		bool IsActive() const { return state_ != State::Hidden; } //ふきだしを出しているか
		void Draw();

	private:
		//今のふきだし
		enum class State
		{
			Hidden, //出していない
			Open, //ぽよんと出ている途中
			Show, //セリフを読んでいる
			Close, //しゅっと消えている途中
		};

		void LoadImage(UiSprite& sprite, const TalkConfig::TalkImage& image) const; //絵を読んで描いてある所だけ切り出す
		//絵をふきだしのまん中を中心にscaleの大きさにして、濃さalphaで置く
		void Place(UiSprite& sprite, const TalkConfig::TalkImage& image, float scale, float alpha, const RyoEngine::Vector2& offset) const;
		void SetState(State state); //ふきだしを変える

		UiSprite base_; //ふきだし
		UiSprite pressA_; //「Aボタンでつぎ」
		std::array<UiSprite, TalkConfig::kLines.size()> lines_; //全部のセリフ
		State state_ = State::Hidden;
		float timer_ = 0.0f; //今のふきだしに入ってからの秒数
		float lineTimer_ = 0.0f; //今のセリフが出てからの秒数
		size_t line_ = 0; //今のセリフの番号
		size_t last_ = 0; //最後のセリフの番号
		RyoEngine::Vector2 center_{}; //ふきだしのまん中の画面の位置
	};
}
