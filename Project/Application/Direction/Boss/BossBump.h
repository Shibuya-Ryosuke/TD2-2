#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>

namespace App
{
	//叩くたびに右ななめ上へにょきっと育つ、ボスの頭のてっぺんのたんこぶ。積み木を首の関節にくっつけて、シェーダーで逆台形のぷっくり角丸に見せる
	class BossBump
	{
	public:
		BossBump() = default;
		~BossBump() = default;

		//積み木のモデルを持つのでコピーとムーブを禁止する
		BossBump(const BossBump&) = delete;
		BossBump& operator=(const BossBump&) = delete;
		BossBump(BossBump&&) = delete;
		BossBump& operator=(BossBump&&) = delete;

		void Initialize(); //積み木を用意して、たんこぶのない状態にする
		void Reset(); //たんこぶをなくす
		void Grow(); //叩かれてぷくっと大きくなり、ぷるんと揺れる
		//首の関節headにくっつけて大きさを決め、isVisibleなら見せる
		void Update(float deltaTime, RyoEngine::WorldTransform* head, bool isVisible);
		void Draw(); //たんこぶがあって見せるときだけ、首の動きを入れて描く

	private:
		std::unique_ptr<RyoEngine::Model> model_; //たんこぶの積み木
		RyoEngine::WorldTransform* head_ = nullptr; //今くっつけている首の関節
		int32_t count_ = 0; //叩かれた回数
		float shownGrow_ = 0.0f; //今の育ち具合で、叩かれた回数まで少しずつ増える
		float fromGrow_ = 0.0f; //大きくなり始めたときの育ち具合
		float growTimer_ = -1.0f; //大きくなり始めてからの秒数で、マイナスなら止まっている
		bool isVisible_ = false; //見せるか
	};
}
