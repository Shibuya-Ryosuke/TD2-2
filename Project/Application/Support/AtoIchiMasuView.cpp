#include "AtoIchiMasuView.h"
#include "AtoIchiMasu.h"
#include "../Stage/Floor/Floor.h"
#include <cmath>

using namespace RyoEngine;

namespace App {
	//調整する値をParamEditorに登録する
	void AtoIchiMasuView::Initialize() {
		ParamEditor::BeginGroup("アトイチマス");
		ParamEditor::BeginGroup("枠");
		ParamEditor::RegisterValue("太さ", &frameWidth_, 0.005f, 0.01f, 1.0f);
		ParamEditor::RegisterValue("厚さ", &frameHeight_, 0.005f, 0.005f, 1.0f);
		ParamEditor::RegisterValue("床からの高さ", &frameY_, 0.005f, 0.0f, 2.0f);
		ParamEditor::RegisterColor("色", &frameColor_);
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("中の塗り");
		ParamEditor::RegisterValue("1マスに対する大きさ", &fillScale_, 0.01f, 0.1f, 1.0f);
		ParamEditor::RegisterValue("いちばん薄い濃さ", &fillMinAlpha_, 0.01f, 0.0f, 1.0f);
		ParamEditor::RegisterValue("いちばん濃い濃さ", &fillMaxAlpha_, 0.01f, 0.0f, 1.0f);
		ParamEditor::RegisterValue("濃さが変わる速さ", &pulseSpeed_, 0.1f, 0.0f, 20.0f);
		ParamEditor::RegisterColor("色", &fillColor_);
		ParamEditor::EndGroup();
		ParamEditor::BeginGroup("目印の球");
		ParamEditor::RegisterValue("半径", &markerRadius_, 0.01f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("床からの高さ", &markerHeight_, 0.01f, 0.0f, 10.0f);
		ParamEditor::RegisterValue("ゆれる幅", &bobAmount_, 0.01f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("ゆれる速さ", &bobSpeed_, 0.1f, 0.0f, 20.0f);
		ParamEditor::RegisterColor("色", &markerColor_);
		ParamEditor::EndGroup();
		ParamEditor::EndGroup();
	}

	//光らせるマスの位置と大きさを覚えて、ふわふわさせる時間を進める
	void AtoIchiMasuView::Update(const Floor& floor, const AtoIchiMasu& atoIchiMasu, bool isVisible) {
		centers_.clear();
		tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
		// 見た目だけの動きなので、ボス停止中もふわふわさせる
		time_ += GetDeltaTime();
		if (!isVisible) {
			return;
		}
		for (const Cell& cell : atoIchiMasu.GetCells()) {
			centers_.push_back(floor.GetCellCenter(cell));
		}
	}

	//覚えたマスを描く
	void AtoIchiMasuView::Draw() {
		for (const Vector3& center : centers_) {
			DrawCell(center);
		}
	}

	//1マス分を描く
	void AtoIchiMasuView::DrawCell(const Vector3& center) {
		const Vector3 noRotate = { 0.0f, 0.0f, 0.0f };
		const float halfX = tileSize_.x * 0.5f;
		const float halfZ = tileSize_.y * 0.5f;
		const float y = center.y + frameY_;

		// 1. マスのふちの枠。奥と手前、右と左の4本の細い板
		const Vector3 sideX = { tileSize_.x, frameHeight_, frameWidth_ };
		const Vector3 sideZ = { frameWidth_, frameHeight_, tileSize_.y };
		PrimitiveRenderer::DrawBox({ center.x, y, center.z + halfZ }, noRotate, sideX, frameColor_, PrimitiveDrawMode::Fill);
		PrimitiveRenderer::DrawBox({ center.x, y, center.z - halfZ }, noRotate, sideX, frameColor_, PrimitiveDrawMode::Fill);
		PrimitiveRenderer::DrawBox({ center.x + halfX, y, center.z }, noRotate, sideZ, frameColor_, PrimitiveDrawMode::Fill);
		PrimitiveRenderer::DrawBox({ center.x - halfX, y, center.z }, noRotate, sideZ, frameColor_, PrimitiveDrawMode::Fill);

		// 2. マスの中を半透明で塗る。sinで0〜1を行き来させて濃さを変える
		const float pulse = (std::sin(time_ * pulseSpeed_) + 1.0f) * 0.5f;
		Vector4 fill = fillColor_;
		fill.w = fillMinAlpha_ + (fillMaxAlpha_ - fillMinAlpha_) * pulse;
		const Vector3 fillSize = { tileSize_.x * fillScale_, frameHeight_ * 0.5f, tileSize_.y * fillScale_ };
		PrimitiveRenderer::DrawBox({ center.x, y, center.z }, noRotate, fillSize, fill, PrimitiveDrawMode::Fill);

		// 3. マスの上でゆらゆら浮く球
		const float bob = std::sin(time_ * bobSpeed_) * bobAmount_;
		const Vector3 markerPos = { center.x, center.y + markerHeight_ + bob, center.z };
		PrimitiveRenderer::DrawSphere(markerPos, markerRadius_, 12, markerColor_, PrimitiveDrawMode::Fill);
	}
}
