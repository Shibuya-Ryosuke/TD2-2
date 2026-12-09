#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <vector>
#include "../../Config/TalkConfig.h"
#include "../../UI/UiSprite.h"

namespace App
{
	//ふきだしを出すキャラの足元と体の大きさ
	struct TalkTarget
	{
		RyoEngine::Vector3 feet; //足元
		TalkConfig::TalkBody body; //体の大きさ
	};

	//ふきだしを話す人の頭の上に置き、話す人ともう1人のモデルや画面のUIにかぶるなら横や下へ逃がす
	//置き場所が変わってもふきだしはすっと寄っていく
	class TalkPlacement
	{
	public:
		//次に置くときは寄せずにその場所へすぐ置く
		void Reset();
		//sizeの大きさのふきだしを置く場所を決めて、今のまん中を寄せる
		//otherはかぶらないようにするもう1人、uiはかぶらないようにするUIの四角で、なければnullptr。isBelowなら頭の上より先に下を試す
		//towardは足の下に出すとき、話す人の真下からもう1人の方へ寄せる割合
		void Follow(const RyoEngine::Camera& camera, const TalkTarget& speaker, const TalkTarget* other, const std::vector<UiRect>* ui, const RyoEngine::Vector2& size, bool isBelow, float toward, float deltaTime);
		//話す人の頭の真上に置く
		void PlaceAbove(const RyoEngine::Camera& camera, const TalkTarget& speaker, const RyoEngine::Vector2& size, float gap);
		bool IsPlaced() const { return isPlaced_; } //一度でも置いたか
		const RyoEngine::Vector2& GetCenter() const { return center_; } //ふきだしのまん中の画面の位置
		const UiRect& GetSpeakerRect() const { return speakerRect_; } //話す人を囲む画面の四角で、しっぽの丸を向ける

	private:
		//かぶらないようにするものをまとめたもの
		struct Avoid
		{
			const UiRect* speaker; //話す人
			const UiRect* other; //もう1人で、いなければnullptr
			const std::vector<UiRect>* ui; //UIで、なければnullptr
		};

		//キャラを囲む箱を画面に映した四角
		static UiRect MakeRect(const RyoEngine::Camera& camera, const TalkTarget& target);
		//置き場所の候補のindex番目で、ふきだしのまん中を返す。足の下の候補はもう1人の方へtowardの割合だけ寄せる
		static RyoEngine::Vector2 MakeCandidate(int32_t index, const UiRect& speaker, const UiRect* other, const RyoEngine::Vector2& half, float toward);
		//まん中がcenterのふきだしを画面の中に収める
		static RyoEngine::Vector2 KeepOnScreen(const RyoEngine::Vector2& center, const RyoEngine::Vector2& half);
		//まん中がcenterのふきだしが、キャラやUIにかぶる広さ
		static float GetOverlap(const RyoEngine::Vector2& center, const RyoEngine::Vector2& half, const Avoid& avoid);

		RyoEngine::Vector2 center_{}; //ふきだしの今のまん中
		UiRect speakerRect_{}; //話す人を囲む画面の四角
		int32_t choice_ = -1; //今使っている置き場所の候補の番号
		bool isPlaced_ = false; //一度でも置いたか
	};
}
