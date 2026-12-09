#pragma once
#include <RyoEngine.h>
#include "../../UI/UiSprite.h"
#include "TalkPlacement.h"
#include "TalkTail.h"
#include <vector>

namespace App
{
	class StageCamera;

	//プレイヤーの頭の上へ出す、ボタンなしのひとりごとのふきだし
	class StuckTalk
	{
	public:
		enum class Line { NoMove, Separated, Bokoboko };

		//ふきだしとひとりごとの絵を読む
		void Initialize();
		//ぽよんと出し始める
		void Show(Line line);
		//ぱちんとはじけて消し始める
		void Burst();
		//すぐに消す
		void HideNow();
		//1フレーム進めて、プレイヤーの頭の上へ寄せる。プレイヤーとボスとUIの四角uiにはかぶらないようにする
		void Update(float deltaTime, const StageCamera& camera, const TalkTarget& player, const TalkTarget& boss, const std::vector<UiRect>& ui);
		void Draw();

	private:
		//今のふきだし
		enum class State
		{
			Hidden, //出していない
			Show, //出している
			Burst, //はじけて消えている途中
		};

		float GetScale() const; //今の大きさの倍率
		float GetAlpha() const; //今の濃さ

		UiSprite base_; //ふきだし
		UiSprite noMoveLine_; //まずい…どこにもいけない…！
		UiSprite separatedLine_; //ツミキングのところにいけない…！
		UiSprite bokobokoLine_; //ぼこぼこたーいむ！
		Line currentLine_ = Line::NoMove;
		TalkPlacement placement_; //プレイヤーの頭の上の置き場所
		TalkTail tail_; //ふきだしからプレイヤーへ並べる丸
		State state_ = State::Hidden;
		float timer_ = 0.0f; //今のふきだしに入ってからの秒数
		float scale_ = TalkConfig::kStuckScale; //ふきだしの大きさで、ParamEditorで変えられる
	};
}
