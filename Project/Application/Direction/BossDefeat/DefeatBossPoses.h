#pragma once
#include "../Boss/BossPose.h"

//やられたボスの姿勢
namespace App::DefeatBossPoses
{
	BossPose Dizzy(float time); //座ったまま、頭と上半身がぐるぐる回ってくらくらし、腕はだらんと下がる
	BossPose Wobble(float time); //立ったまま、くらくらが少し残ってふらふら揺れる
	BossPose LookUp(); //頭を上へ向けて上半身をそらし、お城の旗を見上げる
	BossPose Shock(float time); //両手をほっぺに当てて、口をあけたままぶるぶる震える
	BossPose Stone(); //ほっぺに手を当てたまま、震えも止まって石みたいにピンとかたまる
}
