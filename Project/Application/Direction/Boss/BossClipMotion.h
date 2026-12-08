#pragma once
#include <RyoEngine.h>
#include <cstdint>

namespace App
{
	class Boss;
	class AttackBase;

	//戦闘中のボスの動きから、glbのボスでどのアニメーションの何秒目を見せるかと、足元と縦のつぶれを決める
	//攻撃は予告が終わる瞬間に叩くように、予告の間はためを引きのばし、そのあとはふつうの速さで流す
	class BossClipMotion
	{
	public:
		void Reset(); //待機の立ち姿から始める
		void Update(const Boss& boss, float deltaTime); //ボスの動きから今のアニメーションと秒を決める
		const char* GetClip() const { return clip_; } //今のアニメーションの名前
		float GetClipTime() const { return clipTime_; } //今のアニメーションの秒
		const RyoEngine::Vector3& GetFeet() const { return feet_; } //今の足元
		float GetSquash() const { return squash_; } //縦につぶす量で、マイナスならのびる
		int32_t GetCycle() const { return cycle_; } //同じアニメーションを最初からくり返した回数で、変わったら混ぜながら戻す

	private:
		//今見せている動き
		enum class Mode
		{
			Idle, //立って息をする
			Walk, //1マス歩く
			Leap, //飛び越えるか逃げる跳び
			Land, //跳んだあとの着地
			Rush, //突進
			Punch, //地面パンチ
			Stamp, //スタンプ
			Spike, //突起で、両手で地面を殴る
			Missile, //ミサイルで、積み木を払う
			Spear, //槍で、積み木を操作する
			CenterJump, //中央へ跳んで槍を撃つ
		};

		Mode ChooseMode(const Boss& boss) const; //ボスの動きから今の動きを決める
		void ChangeMode(Mode mode); //動きが変わったら時間を最初からにする
		//予告の間はstrikeまでを引きのばし、予告が終わったらstrikeから最後の秒endまでふつうの速さで流す
		//loopStartが0以上なら、攻撃がまだ続くときにloopStartからendをくり返す
		float MakeStrikeTime(const AttackBase& attack, float strike, float end, float loopStart = -1.0f);
		float LoopAfterEnd(float time, float loopStart, float end); //endを過ぎたらloopStartからendをくり返す秒にして、くり返した回数を数える
		void UpdateRush(const Boss& boss); //突進のためと走り
		void UpdateStamp(const Boss& boss, float deltaTime); //スタンプのしゃがみ、跳び、浮き、落ち、着地
		void UpdateCenterJump(const Boss& boss); //中央へ跳んで、着いたら槍を撃つ

		const char* clip_ = nullptr; //今のアニメーションの名前
		float clipTime_ = 0.0f; //今のアニメーションの秒
		RyoEngine::Vector3 feet_{}; //今の足元
		float squash_ = 0.0f; //縦につぶす量
		Mode mode_ = Mode::Idle; //今の動き
		float timer_ = 0.0f; //今の動きになってからの秒数
		float time_ = 0.0f; //ずっと進む秒数で、息や走りのくり返しに使う
		float announceTotal_ = 0.0f; //予告の長さで、予告の始めの残り秒数
		float afterTimer_ = -1.0f; //予告が終わってからか、跳び終えてからの秒数で、マイナスならまだ
		float stampFallTimer_ = -1.0f; //スタンプで落ち始めてからの秒数で、マイナスならまだ
		float stampRiseTimer_ = -1.0f; //スタンプで跳び上がってからの秒数で、マイナスならまだ
		RyoEngine::Vector3 lastPosition_{}; //前のフレームのボスの位置
		float fallSpeed_ = 0.0f; //ボスが下へ落ちる速さ
		bool isRushRunning_ = false; //突進で走り始めたか
		int32_t cycle_ = 0; //同じアニメーションを最初からくり返した回数
	};
}
