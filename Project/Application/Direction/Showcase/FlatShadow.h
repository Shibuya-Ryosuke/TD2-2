#pragma once
#include <RyoEngine.h>
#include <cstdint>

namespace App
{
	//モデルを見た目には描かずに、光の向きにそって床までぺたんとつぶして影だけ落とす
	//体そのものは影を落とさないようにして、顔や服に自分の影がかからず、足元には体と同じ形の影だけが残る
	class FlatShadow
	{
	public:
		void Initialize(); //影だけを落とすシェーダーを読む
		void SetFloor(float floorHeight) { floorHeight_ = floorHeight; } //影を落とす床の高さ
		//modelを影だけ落とすつぶれた体として描き、元の見た目に戻して、見た目の方は影を落とさないようにする
		void Cast(RyoEngine::Model& model) const;

	private:
		uint32_t shader_ = 0; //影だけを落とすシェーダー
		float floorHeight_ = 0.0f; //影を落とす床の高さ
	};
}
