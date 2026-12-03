#pragma once
#include "BossPose.h"

//ボスが戦うときの姿勢で、timeは秒、rateは0から1の進み具合
//ひざがないので、体を下げるときは足を前と外へ開いて、足が床にめりこまないようにする
namespace App::BossPoses
{
	BossPose Idle(float time); //息をして立っている
	BossPose Walk(float phase); //足を交互に出して手を勢いよく振る。phaseは歩きのラジアン
	BossPose LeapCrouch(); //跳ぶ前にぐっとかがんで、腕をうしろへ引く
	BossPose LeapAir(); //立ち幅跳びのように足をそろえて前へ出し、両手は万歳
	BossPose LeapLand(); //着地でかがんで腕を前へ
	BossPose Leap(float rate); //跳びの進み具合に合わせて、かがむ、万歳、着地の構えをつなぐ
	BossPose RushCharge(float time); //前かがみで腕をうしろへ引き、足をダダダとならす
	BossPose RushRun(float time); //前かがみのまま足を大きく回して突っ走る
	BossPose PunchWindup(float rate); //片手を大きく振りかぶる
	BossPose PunchSlam(); //低く構えて片手で地面を思いきり叩き、もう片手はひざに
	BossPose Float(float time); //浮いている間、両腕をぱたぱたさせて空をこぎ、足もばたつかせる
	BossPose Cast(float time); //ゆらゆら揺れながら両手を上げて魔法を唱える
}
