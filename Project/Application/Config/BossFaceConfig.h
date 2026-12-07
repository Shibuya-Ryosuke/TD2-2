#pragma once

//ボスの見た目の向きを、スタンプや槍などの攻撃と待機と形態が変わる演出の間、プレイヤーの方へ回す値
namespace App::BossFaceConfig
{
	inline constexpr float kTurnSpeed = 540.0f; //見た目の向きを1秒に回す度数で、急に向きが変わってもくるっと回る
	inline constexpr float kNearDistance = 0.05f; //プレイヤーとこれより近いときは向きを変えない
}
