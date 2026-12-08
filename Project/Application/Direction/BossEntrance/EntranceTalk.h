#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "../Boss/BossPose.h"

namespace App
{
	class Floor;
	class GameDirection;

	//登場のあとにボスがしゃべるときの動き。セリフの番号で動きを変える
	//0番は「あーーっ！？」でびっくりして両手を上げてぴょんと跳ね、1番は「そこのピンクボール！」でプレイヤーを指さし、
	//2番は「ゆるさないぞ！！」で両腕を振り上げて地団駄を踏む
	class EntranceTalk
	{
	public:
		void Begin(); //しゃべり始める
		//line番目のセリフが出てからlineTime秒の動きにして、跳ねて着いたときと地団駄で床と画面を揺らす
		void Update(size_t line, float lineTime, Floor& floor, GameDirection& direction, const RyoEngine::Vector3& feet);
		BossPose MakePose() const; //今の姿勢で、セリフが変わったら前の姿勢からなめらかに移る
		float GetHop() const; //跳ねている高さ
		bool IsRageStart() const { return isRageStart_; } //地団駄を始めたフレームか
		//しゃべり終えてからtime秒の、こぶしをふるわせてぷんぷんし、ときどき足をドンと踏む姿勢
		static BossPose MakeFumePose(float time);

	private:
		BossPose MakeLinePose(size_t line, float time) const; //セリフの番号と秒数の姿勢
		BossPose MakeShockPose(float time) const; //びっくりして両手を上げる
		BossPose MakePointPose(float time) const; //プレイヤーを指さして、ぐいぐい突き出す
		BossPose MakeRagePose(float time) const; //両腕を振り上げて地団駄

		size_t line_ = 0; //今のセリフの番号
		float time_ = 0.0f; //今のセリフが出てからの秒数
		bool hasLine_ = false; //セリフを1つでも見たか
		bool isRageStart_ = false; //地団駄を始めたフレームか
		int32_t stompCount_ = 0; //地団駄で下ろした回数
		bool isHopLanded_ = false; //びっくりで跳ねて着いたか
		BossPose from_{}; //セリフが変わったときの前の姿勢
	};
}
