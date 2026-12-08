#pragma once
#include <RyoEngine.h>
#include "../Boss/BossRig.h"
#include "SweatDrops.h"

namespace App
{
	//落ちてからじたばた、ドスン、痛そうに座りこみ、足場が当たってむぎゅ、起き上がるまでのパーツのボス
	class BossFallShow
	{
	public:
		BossFallShow() = default;
		~BossFallShow() = default;

		//モデルを持つパーツのボスを持つのでコピーとムーブを禁止する
		BossFallShow(const BossFallShow&) = delete;
		BossFallShow& operator=(const BossFallShow&) = delete;
		BossFallShow(BossFallShow&&) = delete;
		BossFallShow& operator=(BossFallShow&&) = delete;

		void Initialize(); //パーツと煙と光の輪を用意する
		//feetの位置でfaceYawDeg度を向いて、足元がなくなって「えっ」となる
		void Begin(const RyoEngine::Vector3& feet, float faceYawDeg);
		//じたばた落ち始める
		void StartFlail();
		//落ちている間の足元の位置
		void SetFeet(const RyoEngine::Vector3& feet) { feet_ = feet; }
		const RyoEngine::Vector3& GetFeet() const { return feet_; } //足元の位置
		//ドスンと叩きつけられて座りこむ
		void Slam();
		//足場が当たってsquashだけむぎゅっとつぶれて白く光る
		void Hit(float squash);
		//座りこんだまま前へうなだれて頭を前に出すか、起こして元の座りこみに戻す
		void SetBowed(bool isBowed) { isBowed_ = isBowed; }
		//座りこみからやっと立って、ぜぇぜぇふらふらwalkTime秒でgoalまで歩き、座る向きへ回ってどすんと座りこんでうなだれる
		void BeginTrudge(const RyoEngine::Vector3& goal, float walkTime);
		bool IsTrudging() const { return state_ == State::Trudge; } //歩いているか
		//yawDeg度の向きへ回りながら起き上がる
		void BeginGetUp(float yawDeg);
		//起き上がり終わったか
		bool IsGetUpFinished() const;
		//見えなくする
		void Hide() { state_ = State::Hidden; }
		bool IsShown() const { return state_ != State::Hidden; } //見えているか
		float GetYawDeg() const { return yawDeg_; } //今向いている度数
		//姿勢とつぶれと光を進めて行列を確定する
		void Update(float deltaTime);
		void StartDamageBlink() { damageTimer_ = 0.0f; } //落下ダメージを受けたので赤白にチカチカさせ始める
		void Draw(); //見えているときだけパーツを描く
		//怒りの強さlevelとプンプンpuffでパーツを赤くする
		void SetAnger(float level, float puff) { rig_.SetAnger(level, puff); }
		//形態ごとのふちの光の強さrimと色rimColorを渡す
		void SetGlow(float rim, const RyoEngine::Vector3& rimColor) { rig_.SetGlow(0.0f, rim, rimColor); }
		//つやつやのコーティングの値を渡す
		void SetCoat(float packed) { rig_.SetCoat(packed); }

		//カメラで映すときの胸のあたり
		RyoEngine::Vector3 GetFocus() const;
		//足場が飛んでいく先
		RyoEngine::Vector3 GetHitTarget() const;
		//首の関節から見たlocalの所で、localは倍率をかける前の長さ
		RyoEngine::Vector3 GetHeadPoint(const RyoEngine::Vector3& local) const { return rig_.GetHeadPoint(local); }

	private:
		void ApplyFlash(float deltaTime); //白い光か、ダメージの赤白のチカチカをパーツに渡す
		//今の場面
		enum class State
		{
			Hidden, //見えない
			Notice, //足元がなくなって「えっ」となっている
			Flail, //じたばた落ちている
			Hurt, //叩きつけられて座りこんでいる
			GetUp, //起き上がっている
			Trudge, //ぜぇぜぇまん中へ歩いている
		};

		BossPose MakePose() const; //今の場面の姿勢

		BossRig rig_; //6つのパーツに分けたボス
		State state_ = State::Hidden;
		RyoEngine::Vector3 feet_{}; //足元の位置
		float yawDeg_ = 0.0f; //今向いている度数
		float faceYawDeg_ = 0.0f; //座りこむときに向く度数
		float getUpYawDeg_ = 0.0f; //起き上がったときに向く度数
		RyoEngine::Vector3 trudgeFrom_{}; //歩き始めた足元
		RyoEngine::Vector3 trudgeTo_{}; //歩いて座りこむ足元
		float trudgeYawDeg_ = 0.0f; //歩くときに向く度数
		float trudgeWalkTime_ = 1.0f; //歩く秒数
		float lastBreath_ = 0.0f; //前のフレームの息で、吸うから吐くへ変わったらもくもくを出す
		float lastStep_ = 0.0f; //前のフレームの足の運びで、踏み出しから引きずりへ変わったら汗を飛ばす
		SweatDrops sweat_; //へとへとで頭から飛ぶ汗のしずく
		void UpdateTrudge(); //歩く足元と向きを進め、着いたらどすんと座りこむ
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		float slamTimer_ = -1.0f; //ドスンからの秒数で、マイナスならまだ
		float hitTimer_ = -1.0f; //最後に足場が当たってからの秒数で、マイナスならまだ
		float hitSquash_ = 0.0f; //最後に足場が当たったときのつぶれる量
		float flash_ = 0.0f; //白い光の強さ
		float bow_ = 0.0f; //うなだれている割合
		bool isBowed_ = false; //うなだれるか
		float damageTimer_ = -1.0f; //赤白にチカチカし始めてからの秒数で、マイナスならしていない
		BossPose flailAtSlam_{}; //ドスンの瞬間のじたばたの姿勢
		BossPose noticeAtFlail_{}; //じたばたし始めた瞬間の姿勢
	};
}
