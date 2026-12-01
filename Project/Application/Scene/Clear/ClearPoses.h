#pragma once
#include "../../Object/Player/Rig/RigPose.h"

//クリアで倒れたボスをハンマーのゴルフスイングでかっ飛ばすプレイヤーの姿勢
namespace App::ClearPoses
{
	RigPose AddressPose(float time); //前かがみで両手のハンマーをボスの足もとへ下ろして、小さくワッグルする
	RigPose BackswingPose(); //上半身を右へひねって、ハンマーを右肩の上へ大きく振り上げる
	RigPose ImpactPose(); //上半身を戻して、ハンマーを足もとへ振り下ろす
	RigPose FollowPose(); //上半身を左へひねりきって、ハンマーを左肩の上へ振り抜き、飛んでいくボスを見上げる
}
