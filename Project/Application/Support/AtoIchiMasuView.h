#pragma once
#include <RyoEngine.h>
#include <vector>
#include "../Stage/Grid/Cell.h"

namespace App {
	class Floor;
	class AtoIchiMasu;

	//アトイチマスのマスを即時描画で光らせる
	//光の影響を受けない単色なので、床の色に埋もれにくい
	//・マスのふちの枠
	//・マスの中を半透明で塗って、濃さを時間でふわふわ変える
	//・マスの上でゆらゆら浮く球の目印
	class AtoIchiMasuView {
	public:
		//調整する値をParamEditorに登録する
		void Initialize();
		//光らせるマスの位置と大きさを覚えて、ふわふわさせる時間を進める
		void Update(const Floor& floor, const AtoIchiMasu& atoIchiMasu, bool isVisible);
		//覚えたマスを描く
		void Draw();

	private:
		//1マス分を描く
		void DrawCell(const RyoEngine::Vector3& center);

	private:
		std::vector<RyoEngine::Vector3> centers_; // 光らせるマスの真ん中の位置
		RyoEngine::Vector2 tileSize_{};           // 1マスの大きさ
		float time_ = 0.0f;                       // ふわふわさせる時間

		// 枠
		float frameWidth_ = 0.18f;   // 枠の太さ
		float frameHeight_ = 0.06f;  // 枠の厚さ
		float frameY_ = 0.05f;       // 床からの高さ
		RyoEngine::Vector4 frameColor_ = { 0.2f, 0.3333f, 0.0667f, 1.0f }; // 枠の色

		// 中の塗り
		float fillScale_ = 0.9f;     // 1マスに対する塗りの大きさ
		float fillMinAlpha_ = 0.15f; // いちばん薄いときの濃さ
		float fillMaxAlpha_ = 0.55f; // いちばん濃いときの濃さ
		float pulseSpeed_ = 4.0f;    // 濃さが変わる速さ
		RyoEngine::Vector4 fillColor_ = { 0.2f, 0.3333f, 0.0667f, 1.0f }; // 塗りの色。濃さはふわふわで変える

		// 目印の球
		float markerRadius_ = 0.3f;  // 球の半径
		float markerHeight_ = 2.2f;  // 床からの高さ
		float bobAmount_ = 0.25f;    // 上下にゆれる幅
		float bobSpeed_ = 3.0f;      // ゆれる速さ
		RyoEngine::Vector4 markerColor_ = { 0.3333f, 0.3167f, 0.1f, 1.0f }; // 球の色
	};
}
