#pragma once
#include "../../Object/Player/Rig/RigPose.h"

//タイトルで足元が壊れて落ちていくプレイヤーの姿勢
namespace App::TitlePoses
{
	RigPose SurprisePose(float time); //足元がガタガタしてびっくりし、手をばたつかせる
	RigPose SpinFallPose(float time); //立ったまま両手を上へばたばたさせ、足もじたばたさせて落ちる
}
