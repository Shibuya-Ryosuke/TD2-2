#pragma once
#include "../../Object/Player/Rig/RigPose.h"

//タイトルとクリアで共通の、呼吸とスキップのプレイヤーの姿勢
namespace App::ShowcasePoses
{
	RigPose BreathePose(float time, bool hasHammer); //肩と胸をふわっと上下させて呼吸し、hasHammerならハンマーを右肩にかつぐ
	RigPose SkipPose(float time, bool hasHammer); //うれしそうに手を振ってスキップし、hasHammerならハンマーを右肩にかつぐ
}
