#pragma once
#include "../../Object/Player/Rig/RigPose.h"

//タイトルで雲の道でつまずいてこけ、雲の穴から落ちるプレイヤーの姿勢
namespace App::TitlePoses
{
	RigPose StumblePose(float time); //つま先が引っかかって前へつんのめり、手をばたつかせる
	RigPose PronePose(float time); //両手を前へのばしてうつ伏せにばたっと倒れ、足をぱたぱた
	RigPose ProneFallPose(float time); //うつ伏せのまま落ちながら手足をばたばた
	RigPose SupinePose(float time); //仰向けになって、上へ向けた足をばたばた
}
