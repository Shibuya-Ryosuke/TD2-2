#pragma once
#include <RyoEngine.h>
#include <array>
#include "../../Config/TalkConfig.h"
#include "../../UI/UiSprite.h"
#include "TalkPlacement.h"
#include "TalkTail.h"

namespace App
{
	//話す人の頭の上に出すセリフのふきだし。いつも右下に「Aボタンでつぎ」を出し、Aで次のセリフへ進む
	//話す人ともう1人のモデルにかぶるなら、横や下へ逃がす
	//プレイヤーはぽよんと出てセリフが変わるたびに文字がぷるん、ボスはドン！と出てセリフが変わるたびにガタガタ揺れる
	//ふきだし全体の位置と大きさ、セリフと「Aボタンでつぎ」の位置、動きの秒数はParamEditorでずらせる
	class TalkBubble
	{
	public:
		//styleのふきだしと「Aボタンでつぎ」と全部のセリフの絵を読み、ずらす値をParamEditorに出す
		void Initialize(const TalkConfig::TalkStyle& style);
		//first番目からcount個のセリフを読み始める
		void Begin(size_t first, size_t count);
		//1フレーム進めて、最後のセリフを読み終えて消えきったフレームだけtrue
		bool Update(float deltaTime);
		//話す人の頭の上へふきだしを寄せる。isBelowなら下へ寄せる。otherはかぶらないようにするもう1人で、いなければnullptr。毎フレーム呼ぶ
		void Follow(const RyoEngine::Camera& camera, const TalkTarget& speaker, const TalkTarget* other, bool isBelow, float deltaTime);
		bool IsActive() const { return state_ != State::Hidden; } //ふきだしを出しているか
		size_t GetLine() const { return line_ - first_; } //読み始めてから何番目のセリフか
		float GetLineTime() const { return lineTimer_; } //今のセリフが出てからの秒数
		void Draw();

	private:
		//今のふきだし
		enum class State
		{
			Hidden, //出していない
			Open, //出ている途中
			Show, //セリフを読んでいる
			Close, //しゅっと消えている途中
		};

		void LoadImage(UiSprite& sprite, const TalkConfig::TalkImage& image) const; //絵を読んで描いてある所だけ切り出す
		void RegisterParams(); //ずらす値をParamEditorに出す
		void PlayLineVoice() const; //今のセリフの声を一度流す
		float GetOpenScale() const; //出ている途中の大きさ
		RyoEngine::Vector2 GetShake() const; //ボスのセリフが変わったときのガタガタ
		//絵をふきだしのまん中を中心にscaleの大きさにして、moveだけずらし、濃さalphaで置く
		void Place(UiSprite& sprite, const TalkConfig::TalkImage& image, float scale, float alpha, const RyoEngine::Vector2& move) const;
		void SetState(State state); //ふきだしを変える

		const TalkConfig::TalkStyle* style_ = nullptr; //ふきだしの種類
		UiSprite base_; //ふきだし
		UiSprite pressA_; //「Aボタンでつぎ」
		std::array<UiSprite, TalkConfig::kMaxLines> lines_; //全部のセリフ
		State state_ = State::Hidden;
		float timer_ = 0.0f; //今のふきだしに入ってからの秒数
		float lineTimer_ = 0.0f; //今のセリフが出てからの秒数
		size_t first_ = 0; //最初のセリフの番号
		size_t line_ = 0; //今のセリフの番号
		size_t last_ = 0; //最後のセリフの番号
		RyoEngine::Vector2 center_{}; //絵の中のふきだしのまん中の位置
		TalkPlacement placement_; //話す人の頭の上の置き場所
		TalkTail tail_; //ふきだしから話す人へ並べる丸

		//ParamEditorでずらす値
		RyoEngine::Vector2 offset_{}; //ふきだし全体をずらすピクセル
		float scale_ = TalkConfig::kBubbleScale; //ふきだし全体の大きさ
		RyoEngine::Vector2 lineOffset_{}; //ふきだしの中でセリフをずらすピクセル
		RyoEngine::Vector2 pressOffset_{}; //ふきだしの中で「Aボタンでつぎ」をずらすピクセル
		float openTime_ = TalkConfig::kPopTime; //出るまでの秒数
		float closeTime_ = TalkConfig::kCloseTime; //消えるまでの秒数
		float lineMoveTime_ = TalkConfig::kLineBounceTime; //セリフが変わったときにぷるんかガタガタする秒数
		float inputDelay_ = TalkConfig::kInputDelay; //セリフが出てからAで次へ進めるようになるまでの秒数
	};
}
