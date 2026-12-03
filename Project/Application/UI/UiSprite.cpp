#include "UiSprite.h"
#include <algorithm>

using namespace RyoEngine;

namespace App {
	//画像を読み込む
	void UiSprite::Load(const std::string& filePath, const Vector2& position, Anchor anchor) {
		position_ = position;
		anchor_ = anchor;
		sprite_.Initialize(filePath, position, anchor);
	}

	//真っ白な1ピクセルの画像を使う
	void UiSprite::LoadWhite(const Vector2& position, const Vector2& size, const Vector4& color) {
		position_ = position;
		scale_ = size;
		color_ = color;
		sprite_.Initialize(TextureManager::GetWhiteTex(), position, anchor_);
	}

	//調整する値をParamEditorに出す
	void UiSprite::RegisterParams(const std::string& name) {
		ParamEditor::BeginGroup(name);
		ParamEditor::RegisterFlag("表示する", &isVisible_);
		ParamEditor::RegisterValue("位置", &position_, 1.0f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("回転", &rotate_, 0.01f, -6.3f, 6.3f);
		ParamEditor::RegisterValue("スケール", &scale_, 0.01f, -3000.0f, 3000.0f);
		ParamEditor::RegisterValue("UVの位置", &uvTranslate_, 0.001f, -10.0f, 10.0f);
		ParamEditor::RegisterValue("UVの回転", &uvRotate_, 0.01f, -6.3f, 6.3f);
		ParamEditor::RegisterValue("UVのスケール", &uvScale_, 0.001f, -10.0f, 10.0f);
		ParamEditor::RegisterColor("色", &color_);
		ParamEditor::RegisterAnchor("アンカー", &anchor_);
		ParamEditor::EndGroup();
	}

	//表示するかと位置とスケールだけをParamEditorに出す
	void UiSprite::RegisterTransformParams(const std::string& name) {
		ParamEditor::BeginGroup(name);
		ParamEditor::RegisterFlag("表示する", &isVisible_);
		ParamEditor::RegisterValue("位置", &position_, 1.0f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("スケール", &scale_, 0.01f, -3000.0f, 3000.0f);
		ParamEditor::EndGroup();
	}

	//画像を差し替える
	void UiSprite::SetTexture(const std::string& filePath) {
		sprite_.SetTex(filePath);
	}

	//見た目だけをほかのUiSpriteからまねる
	void UiSprite::CopyLook(const UiSprite& other) {
		isVisible_ = other.isVisible_;
		rotate_ = other.rotate_;
		scale_ = other.scale_;
		uvTranslate_ = other.uvTranslate_;
		uvRotate_ = other.uvRotate_;
		uvScale_ = other.uvScale_;
		color_ = other.color_;
		anchor_ = other.anchor_;
	}

	//ゲージとして使う
	void UiSprite::SetFill(float rate, float startX, float endX) {
		isFill_ = true;
		fillRate_ = std::clamp(rate, 0.0f, 1.0f);
		fillStartX_ = startX;
		fillEndX_ = endX;
	}

	//画像の一部だけを切り出して使う
	void UiSprite::SetCrop(const Vector2& leftTop, const Vector2& rightBottom) {
		isCrop_ = true;
		cropLeftTop_ = leftTop;
		cropRightBottom_ = rightBottom;
	}

	//調整した値をスプライトに写す
	void UiSprite::Update() {
		// ゲージなら、見せる範囲だけ画像を切り出す。スプライトの大きさも切り出した幅になる
		// 画像が読めなくて小さい画像に差し替わっていると切り出せないので、切り出す左上が画像の中にあるときだけ切り出す
		const Vector2& sourceSize = sprite_.GetSourceTexSize();
		if (isFill_ && fillStartX_ < sourceSize.x) {
			const float height = sprite_.GetSourceTexSize().y;
			const float endX = fillStartX_ + (fillEndX_ - fillStartX_) * fillRate_;
			// 幅が1ピクセルもないときは切り出せないので描かない
			if (endX - fillStartX_ >= 1.0f) {
				sprite_.SetTextureRect(static_cast<uint32_t>(fillStartX_), 0, static_cast<uint32_t>(endX), static_cast<uint32_t>(height));
			}
		}
		// 切り出すなら、決めた範囲だけにする。右下が左上より大きいときだけ
		if (isCrop_ && cropRightBottom_.x > cropLeftTop_.x && cropRightBottom_.y > cropLeftTop_.y
			&& cropLeftTop_.x < sourceSize.x && cropLeftTop_.y < sourceSize.y) {
			sprite_.SetTextureRect(static_cast<uint32_t>(cropLeftTop_.x), static_cast<uint32_t>(cropLeftTop_.y),
				static_cast<uint32_t>(cropRightBottom_.x), static_cast<uint32_t>(cropRightBottom_.y));
		}

		// 上から掛ける値を合わせる
		const Vector2 scale = { scale_.x * scaleRate_ * stretch_.x, scale_.y * scaleRate_ * stretch_.y };
		const Vector4 color = { color_.x * brightness_, color_.y * brightness_, color_.z * brightness_, color_.w * alphaRate_ };

		sprite_.SetAnchor(anchor_);
		sprite_.SetTransform2D({ scale, rotate_ + rotateOffset_, position_ + offset_ });
		sprite_.SetUVTransform({ uvScale_, uvRotate_, uvTranslate_ });
		sprite_.SetColor(color);
		sprite_.TransferMatrix();
	}

	//表示するときだけ描く
	void UiSprite::Draw() {
		if (!isVisible_) {
			return;
		}
		// 透明になりきっているときは描かない
		if (color_.w * alphaRate_ <= 0.0f) {
			return;
		}
		// ゲージが空のときは描かない
		if (isFill_ && (fillEndX_ - fillStartX_) * fillRate_ < 1.0f) {
			return;
		}
		sprite_.Draw();
	}
}
