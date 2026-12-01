#pragma once
#include <RyoEngine.h>
#include <string>

namespace App {
	//画面に出すスプライト1枚と、ParamEditorで調整する値をまとめたもの
	//毎フレームUpdateで調整した値をスプライトに写してからDrawする
	class UiSprite {
	public:
		//画像を読み込む。位置とアンカーは最初の値で、ParamEditorに保存した値があればそちらになる
		void Load(const std::string& filePath, const RyoEngine::Vector2& position, RyoEngine::Anchor anchor = RyoEngine::Anchor::Center);
		//真っ白な1ピクセルの画像を使う。sizeの大きさに引き伸ばして、色で塗る
		void LoadWhite(const RyoEngine::Vector2& position, const RyoEngine::Vector2& size, const RyoEngine::Vector4& color);
		//調整する値をParamEditorのnameのグループに出す
		void RegisterParams(const std::string& name);

		//見た目だけをほかのUiSpriteからまねる。位置はまねない
		void CopyLook(const UiSprite& other);

		//ゲージとして使う。画像の横のstartXからendXのピクセルのうち、左からrateの割合だけ見せる
		void SetFill(float rate, float startX, float endX);

		//調整した値をスプライトに写す
		void Update();
		//表示するときだけ描く
		void Draw();

		RyoEngine::Vector2& Position() { return position_; }
		const RyoEngine::Vector2& GetPosition() const { return position_; }
		bool IsVisible() const { return isVisible_; }

	private:
		RyoEngine::Sprite sprite_;

		// ParamEditorで調整する値
		bool isVisible_ = true;                                      // 表示するか
		RyoEngine::Vector2 position_ = { 0.0f, 0.0f };               // 画面の位置。左上が0で、右下が1920,1080
		float rotate_ = 0.0f;                                        // 回転。ラジアン
		RyoEngine::Vector2 scale_ = { 1.0f, 1.0f };                  // 画像の大きさに掛ける倍率
		RyoEngine::Vector2 uvTranslate_ = { 0.0f, 0.0f };            // UVをずらす量
		float uvRotate_ = 0.0f;                                      // UVの回転。ラジアン
		RyoEngine::Vector2 uvScale_ = { 1.0f, 1.0f };                // UVの倍率
		RyoEngine::Vector4 color_ = { 1.0f, 1.0f, 1.0f, 1.0f };      // 掛ける色。aで透明度
		RyoEngine::Anchor anchor_ = RyoEngine::Anchor::Center;       // 位置をスプライトのどこに合わせるか

		// ゲージ
		bool isFill_ = false;  // ゲージとして横を削るか
		float fillRate_ = 1.0f; // 見せる割合
		float fillStartX_ = 0.0f; // 削る範囲の左端のピクセル
		float fillEndX_ = 0.0f;   // 削る範囲の右端のピクセル
	};
}
