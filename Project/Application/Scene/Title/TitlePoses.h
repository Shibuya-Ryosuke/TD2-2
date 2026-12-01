#pragma once
#include "../../Object/Player/Rig/RigPose.h"

//タイトルで雲のふちでつるっと足をすべらせて、頭から落ちていくプレイヤーの姿勢
namespace App::TitlePoses
{
	RigPose SlipPose(float time); //前の足がふちでつるっと前へすべって、体が前へつんのめり、手をばたつかせる
	RigPose HeadFirstPose(float time); //両手を前へのばして頭から落ちながら手足をばたばた
	RigPose SupinePose(float time); //仰向けになって、上へ向けた足をばたばた
}
