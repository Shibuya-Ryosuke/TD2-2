#pragma once
#include <cstdint>

namespace App
{
	//ゲームシーンの今の場面
	enum class GamePhase : int32_t
	{
		Battle, //戦闘中
		SeatedBoss, //座りこんだボスをハンマーで攻撃する
		StuckShake, //壊しすぎて詰んだのでプレイヤーの島が揺れている
		Descent, //ボスが落ちてカメラがボスを追う
		LandingImpact, //プレイヤーがボスを追いかけて下の層へ飛びこみ、ボスが起き上がるまで
		PlayerFall, //プレイヤーが穴に落ちて下の層へ
		Opening, //チュートリアルで足場を壊してから、ボスが登場する
		BossTransform, //ボスが次の形態へ変わる演出で、プレイヤーもボスも止める
		CoatBreak, //座りこんだボスのつやつやのコーティングがパリーンと剥がれる演出で、プレイヤーは動かせない
		BeatFinish, //タコ殴りの最後の1発のスローのフィニッシュで、プレイヤーは動かせない
		BokobokoTalk, //プレイヤーの正面からタコ殴りの前のひとりごとを映す
	};
}
