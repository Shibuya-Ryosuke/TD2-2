#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>

namespace App
{
	class StageCamera;

	//「ぼこぼこたーいむ！」のセリフが出たら、顔へグッと寄って両目をキラキランと光らせ、セリフがはじけたら寄るのをやめる
	class BokobokoShine
	{
	public:
		BokobokoShine() = default;
		~BokobokoShine() = default;

		//モデルを持つのでコピーとムーブを禁止する
		BokobokoShine(const BokobokoShine&) = delete;
		BokobokoShine& operator=(const BokobokoShine&) = delete;
		BokobokoShine(BokobokoShine&&) = delete;
		BokobokoShine& operator=(BokobokoShine&&) = delete;

		void Initialize(); //両目のキランの板を作って、置き場所と寄り方をParamEditorに出す
		void Start(); //セリフが出たので、顔へ寄り始めてキランと光らせる
		void Stop(); //セリフがはじけたので、顔へ寄るのをやめていく
		void Clear(); //すぐにやめる
		//feetに立つプレイヤーの両目の少し手前に、カメラcameraへ向けてキランを置く
		void Update(float deltaTime, const RyoEngine::Vector3& feet, const StageCamera& camera);
		void Draw();

		float GetFaceZoom() const; //顔へ寄っている割合で、0でいつものアップ、1で顔のアップ
		float GetFaceZoomRate() const { return faceZoomRate_; } //顔へ寄ったときの映す広さの倍率
		float GetFaceFocusHeight() const { return faceFocusHeight_; } //顔へ寄ったときに画面のまん中にする足元からの高さ

	private:
		std::array<std::unique_ptr<RyoEngine::Model>, 2> glints_; //左目と右目のキラン
		float timer_ = -1.0f; //出してからの秒数で、マイナスなら出していない
		float stopTimer_ = -1.0f; //やめ始めてからの秒数で、マイナスならまだ
		float centerSide_ = 0.0f; //両目のまん中の画面の右への長さで、ParamEditorで変えられる
		float eyeGap_ = 0.0f; //左目と右目の間の長さで、ParamEditorで変えられる
		float glintHeight_ = 0.0f; //キランの高さで、ParamEditorで変えられる
		float glintSize_ = 0.0f; //キランの大きさで、ParamEditorで変えられる
		float faceZoomRate_ = 0.0f; //顔へ寄ったときの映す広さの倍率で、ParamEditorで変えられる
		float faceFocusHeight_ = 0.0f; //顔へ寄ったときのまん中の高さで、ParamEditorで変えられる
	};
}
