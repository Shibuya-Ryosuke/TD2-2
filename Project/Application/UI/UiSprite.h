#pragma once
#include <RyoEngine.h>
#include <string>

namespace App {
	//画面の上の四角
	struct UiRect {
		RyoEngine::Vector2 min; //左上
		RyoEngine::Vector2 max; //右下
	};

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
		//表示するかと位置とスケールだけをParamEditorのnameのグループに出す。色をほかと共通にするときに使う
		void RegisterTransformParams(const std::string& name);
		//画像を差し替える。切り出しは画像全体に戻る
		void SetTexture(const std::string& filePath);
		//色を外から決める。ほかと共通の色を毎フレーム入れるときに使う
		void SetColor(const RyoEngine::Vector4& color) { color_ = color; }

		//見た目だけをほかのUiSpriteからまねる。位置はまねない
		void CopyLook(const UiSprite& other, bool copyUv = true);

		//ゲージとして使う。画像の指定範囲のうち、横を左からrateの割合だけ見せる
		void SetFill(float rate, const RyoEngine::Vector2& leftTop, const RyoEngine::Vector2& rightBottom);
		//画像のうちleftTopからrightBottomのピクセルだけを切り出して使う。スプライトの大きさも切り出した大きさになる
		void SetCrop(const RyoEngine::Vector2& leftTop, const RyoEngine::Vector2& rightBottom);

		//調整した値の上から掛ける。フェードや押したときの見た目に使い、ParamEditorには出さない
		//最初のスケールを決める。ParamEditorに保存した値があればそちらになるので、RegisterParamsより前に呼ぶ
		void SetScale(const RyoEngine::Vector2& scale) { scale_ = scale; }

		void SetAlpha(float alpha) { alphaRate_ = alpha; }           // 透明度に掛ける
		void SetScaleRate(float rate) { scaleRate_ = rate; }         // スケールに掛ける
		void SetBrightness(float brightness) { brightness_ = brightness; } // 色の明るさに掛ける
		void SetStretch(const RyoEngine::Vector2& stretch) { stretch_ = stretch; } // スケールの縦と横にべつべつに掛ける。ぷるんとした動きに使う
		void SetRotateOffset(float rotate) { rotateOffset_ = rotate; } // 回転に足すラジアン。傾く動きに使う
		void SetOffset(const RyoEngine::Vector2& offset) { offset_ = offset; }    // 位置に足すピクセル。出てくる、飛んでいく動きに使う

		//調整した値をスプライトに写す
		void Update();
		//表示するときだけ描く
		void Draw();

		RyoEngine::Vector2& Position() { return position_; }
		const RyoEngine::Vector2& GetPosition() const { return position_; }
		const RyoEngine::Vector2& GetScale() const { return scale_; }
		bool IsVisible() const { return isVisible_; }
		//画像のpartLeftTopからpartRightBottomの所が、画面のどこに出ているか。見えていなければfalseで、回転は見ない
		bool GetScreenRect(const RyoEngine::Vector2& partLeftTop, const RyoEngine::Vector2& partRightBottom, UiRect& rect) const;
		//描いている所全体が、画面のどこに出ているか。見えていなければfalse
		bool GetScreenRect(UiRect& rect) const;

	private:
		float GetFillRightX() const { return fillLeftTop_.x + (fillRightBottom_.x - fillLeftTop_.x) * fillRate_; }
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
		RyoEngine::Vector2 fillLeftTop_{};     // 削る範囲の左上のピクセル
		RyoEngine::Vector2 fillRightBottom_{}; // 削る範囲の右下のピクセル

		// 切り出し
		bool isCrop_ = false;                         // 画像の一部だけを使うか
		RyoEngine::Vector2 cropLeftTop_ = {};         // 切り出す左上のピクセル
		RyoEngine::Vector2 cropRightBottom_ = {};     // 切り出す右下のピクセル

		// 上から掛ける値
		float alphaRate_ = 1.0f;  // 透明度に掛ける
		float scaleRate_ = 1.0f;  // スケールに掛ける
		float brightness_ = 1.0f; // 色の明るさに掛ける
		RyoEngine::Vector2 stretch_ = { 1.0f, 1.0f }; // スケールの縦と横にべつべつに掛ける
		float rotateOffset_ = 0.0f;                   // 回転に足すラジアン
		RyoEngine::Vector2 offset_ = { 0.0f, 0.0f };  // 位置に足すピクセル
	};
}
