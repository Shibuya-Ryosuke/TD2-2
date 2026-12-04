#pragma once
#include "../Boss/BossPose.h"

//やられたボスの姿勢
namespace App::DefeatBossPoses
{
	//ひざに手をついて前かがみになり、ぜぇぜぇと肩で大きく息をする。breathは息の0から1で、1で吸いきる
	BossPose Tired(float time, float& breath);
	BossPose LookUp(); //頭を上へ向けて上半身をそらし、お城の旗を見上げる
	BossPose Shock(float time); //両手をほっぺに当てて、口をあけたままぶるぶる震える
	BossPose Stone(); //ほっぺに手を当てたまま、震えも止まって石みたいにピンとかたまる
}
