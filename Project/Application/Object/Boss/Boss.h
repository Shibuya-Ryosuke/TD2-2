#pragma once
#include <RyoEngine.h>
#include <functional>
#include <algorithm>
#include <cstdint>
#include <memory>
#include "BossTuning.h"
#include "BossPlan.h"
#include <vector>
#include "../../Stage/Floor/Floor.h"
#include "BossView.h"
#include "Attack/Rush.h"
#include "Attack/GroundPunch.h"
#include "Attack/Stamp.h"
#include "Attack/Missile.h"
#include "Attack/CenterJump.h"
#include "Attack/Spike.h"
#include "Attack/SpearVolley.h"
#include "Phase/BossPhaseController.h"
#include "Phase/BossComboRunner.h"
#include "Phase/BossAttackSelector.h"

namespace App
{
	//アトイチマスを出すかを決めるのに使う、今のボスの状況
	enum class BossHintSituation {
		None,         //アトイチマスを出す状況ではない
		GapJump,      //1マス飛び越えのジャンプ中
		StampLock,    //スタンプの直前予告と落下の間
		RushWindup,   //突進の予備動作で止まっている
		Spike,        //突起を出して止まっている
		Spears,       //槍を撃っている。中央へ跳んで槍と一斉射撃のどちらでも
	};

	//プレイヤーと同時に動き、BossPlannerで近づくか攻撃するか逃げるかを決めるボス
	class Boss
	{
	public:
		Boss() = default;
		~Boss() = default;

		Boss(const Boss&) = delete;
		Boss& operator=(const Boss&) = delete;

		void Initialize(); //体と拳と攻撃の予告のモデルを作る
		//ボスの調整する値をまとめてParamEditorに登録する
		void RegisterParams();

		//攻撃を全部やめて床の上に置く
		void Place(const Floor& floor, const RyoEngine::Vector3& position);
		//攻撃とジャンプを全部やめる
		void Stop();

		//足元が崩れたら跳んで逃げる
		bool TryEvadeCollapse(const Floor& floor, const BossTuning& tuning);
		//攻撃中に足元が崩れそうなら攻撃をやめて逃げることにする
		bool TryInterruptUnsafeFooting(const Floor& floor, const BossTuning& tuning);

		//1フレーム動かして当たった攻撃のダメージを返す
		int32_t Tick(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, float moveSpeed, float deltaTime, bool canDamagePlayer);

		//動かし終わったあとに行列を確定する
		void UpdateVisuals(const RyoEngine::Vector3& playerFeet, const RyoEngine::Vector3& viewForward);
		void Draw(); //体と拳と攻撃の予告を描く

		//跳んでいるか。スタンプと中央へ跳ぶ攻撃で空中にいる間も跳んでいることにする
		bool IsJumping() const { return isJumping_ || stamp_.IsAirborne() || centerJump_.IsAirborne(); }
		//跳んでいるか攻撃中で、この間は新しい行動を始めない
		bool IsBusy() const;
		//このフレームでジャンプから着地したか
		bool LandedThisTick() const { return landedThisTick_; }
		//跳んでいる途中の進み具合で、0で跳び始め、1で着地。跳んでいなければマイナス
		float GetJumpProgress() const
		{
			if (!isJumping_ || jumpDuration_ <= 0.0f)
			{
				return -1.0f;
			}
			return std::clamp(jumpElapsed_ / jumpDuration_, 0.0f, 1.0f);
		}
		//今の跳びが、2マス以上の飛び越えか逃げる跳びか。ちがえば1マスの歩き
		bool IsLeapJump() const { return isLeapJump_; }
		//その向きを向く。登場の演出のあとにプレイヤーの方を向けるのに使う
		void Face(const RyoEngine::Vector3& direction) { LookAt(direction); }
		//跳び始めた所の高さで、歩くときに体を床につけておく高さ
		float GetJumpGroundY() const { return jumpOrigin_.y; }

		const RyoEngine::Vector3& GetPosition() const { return position_; }
		void SetPosition(const RyoEngine::Vector3& position) { position_ = position; }
		float GetYawDeg() const { return yawDeg_; }
		//前の向き
		RyoEngine::Vector3 GetForward() const;

		//ボスのローカル座標をワールド座標にする
		RyoEngine::Vector3 ToWorld(const RyoEngine::Vector3& local) const;
		//ワールド座標をボスのローカル座標にする
		RyoEngine::Vector3 ToLocal(const RyoEngine::Vector3& world) const;

		//倒したら描かない
		void SetActive(bool isActive) { isActive_ = isActive; }
		bool IsActive() const { return isActive_; }
		//寝ている割合で、1なら横になって寝ている見た目
		void SetSleep(float sleep) { sleep_ = sleep; }
		float GetSleep() const { return sleep_; }
		//足場が当たってむぎゅっとつぶれる
		void Flinch(float power);
		float GetFlinch() const { return flinch_; }
		//やられ演出などで体と拳をalphaの濃さに透かして、0なら描かない
		void SetFade(float alpha) { view_.SetFade(alpha); }
		//怒りの強さlevelとプンプンpuffで体を赤くする
		void SetAnger(float level, float puff) { view_.SetAnger(level, puff); }
		//形態が変わる演出で体に足す見た目を渡す
		void SetFormLook(const BossFormLook& look) { view_.SetFormLook(look); }
		//攻撃や待機のときに体を向けるプレイヤーの足元を渡す
		void SetLookTarget(const RyoEngine::Vector3& target) { view_.SetLookTarget(target); }
		float GetShownYawDeg() const { return view_.GetShownYawDeg(); } //今描いている体の向きで、攻撃や待機ではプレイヤーの方
		//つやつやのコーティングの値を体に渡す
		void SetCoat(float packed) { view_.SetCoat(packed); }
		void SetSpikeSink(bool isSinking) { view_.SetSpikeSink(isSinking); } //プレイヤーがやられたら突起を床へひっこめる
		//マップの柵やお城の壁に重なっているかを調べる関数をもらい、重なった槍やミサイルを透かす
		void SetFenceCheck(std::function<bool(const RyoEngine::Vector3&, float)> check) { view_.SetFenceCheck(std::move(check)); }
		//やられ演出でボスを止めている間も、突起をひっこめ、ミサイルと槍を消していく
		void UpdateSpikeSink(const RyoEngine::Vector3& playerFeet, const RyoEngine::Vector3& viewForward) { view_.UpdateSpikeSink(*this, playerFeet, viewForward); }

		// 警告表示で使う
		const Rush& GetRush() const { return rush_; }
		const GroundPunch& GetGroundPunch() const { return groundPunch_; }
		const Stamp& GetStamp() const { return stamp_; }
		const Missile& GetMissile() const { return missile_; }
		const CenterJump& GetCenterJump() const { return centerJump_; }
		const Spike& GetSpike() const { return spike_; }
		const Spike& GetFloorSpikes() const { return perimeterSpikes_.IsActive() ? perimeterSpikes_ : spike_; }
		//外周に突起が出る形態へ入ったら、操作を読む前に出るマスをふさぐ
		void PreparePerimeterSpikes(const Floor& floor, const BossTuning& tuning);
		const SpearVolley& GetSpearVolley() const { return spearVolley_; }

		//プレイヤーが床を崩したか(swung)と正面の向きを毎フレーム渡す。崩した直後は槍を跳ね返せる
		void SetPlayerSwing(bool swung, const RyoEngine::Vector3& forward);

		//HPと形態
		//第1形態のHP満タンに戻す
		void ResetHealth() {
			phaseController_.Reset();
			attackSelector_.Reset();
			perimeterSpikes_.Cancel();
		}
		//今の形態のHPを減らす。尽きたら次の形態へ進み、やりかけの攻撃はやめる
		void Damage(int32_t amount);
		//最後の形態まで倒したか
		bool IsDefeated() const { return phaseController_.IsDefeated(); }
		int32_t GetHp() const { return phaseController_.GetHp(); }
		int32_t GetMaxHp() const { return phaseController_.GetMaxHp(); }
		//今の形態の移動の速さと飛び越えと、攻撃の変数をtuningに入れる
		void ApplyPhaseTuning(BossTuning& tuning) const;
		const BossPhaseController& GetPhaseController() const { return phaseController_; }
		BossPhaseController& GetPhaseController() { return phaseController_; }
		//試し用: 指定した形態にHP満タンで切り替える
		void DebugForcePhase(int32_t index);

		//コンボを始める。今の攻撃が終わったら上の段から順に出す
		void StartCombo(const BossCombo& combo) { comboRunner_.Start(combo); }
		//コンボの途中か
		bool IsComboActive() const { return comboRunner_.IsActive(); }

		//アトイチマス
		//今の状況
		BossHintSituation GetHintSituation() const;
		//着地する予定のマス。スタンプなら落ちるマス、ジャンプなら跳んでいく先
		Cell GetHintLandingCell() const;
		//今の状況が終わるまでの残り秒数。分からないときは-1。あとで間に合うかの判定に使う
		float GetHintRemainingTime(const BossTuning& tuning) const;

	private:
		int32_t TickAction(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, float moveSpeed, float deltaTime, bool canDamagePlayer);
		//やりかけの攻撃を全部やめる。位置やジャンプはそのまま
		void CancelAttacks();
		//スタンプを始めて、プレイヤーの方を向く
		void StartStamp(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning);
		//田の線に立っていれば、空ける区画に移ってから突起を出す
		void StartSpike(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, bool skipRecovery);
		//跳ね返した槍のダメージを受ける。最後の形態では倒しきらずにHPを1残す
		void DamageBySpear(int32_t amount);
		//今の形態の技から1つ選んで始める。選べなかったらfalse
		bool TryStartPhaseMove(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning);
		//コンボの攻撃を始める。skipRecoveryなら硬直を飛ばす
		void StartComboAttack(const Floor& floor, const RyoEngine::Vector3& target, const BossTuning& tuning, BossAttackType type, bool skipRecovery);
		void StartJump(const Floor& floor, const Cell& landing, float duration, bool isEvacuation = false); //landingのマスへduration秒で跳び始める
		void AdvanceJump(const Floor& floor, const BossTuning& tuning, float deltaTime); //跳んでいる途中を進める
		void LookAt(const RyoEngine::Vector3& direction); //その向きを向く

		//状態
		RyoEngine::Vector3 position_{}; //足元の位置
		float yawDeg_ = 0.0f; //奥が0の向きの角度
		bool isActive_ = true;
		float sleep_ = 0.0f; //寝ている見た目の割合
		float flinch_ = 0.0f; //足場が当たってつぶれている割合
		Cell cell_{}; //今いるマス
		Cell next_{}; //次に向かうマス

		//崩れそうな床から逃げる
		bool isEvacuating_ = false; //逃げている途中か
		Cell evacuationDestination_{}; //逃げ先のマス
		Cell islandHeading_ = { 1, 0 }; //島の外周を回るときに進んでいる向き

		//跳ぶ
		bool isJumping_ = false;
		float jumpElapsed_ = 0.0f;
		float jumpDuration_ = 0.0f;
		bool isLeapJump_ = false; //今の跳びが飛び越えか逃げる跳びか
		RyoEngine::Vector3 jumpOrigin_{};
		bool landedThisTick_ = false;

		// 突進
		Rush rush_{};

		// 地面パンチ
		GroundPunch groundPunch_{};
		bool isGroundPunchRequested_ = false; //試し用: 次に行動を選ぶときに地面パンチする

		// スタンプ
		Stamp stamp_{};
		bool isStampRequested_ = false; //試し用: 次に行動を選ぶときにスタンプする

		// ミサイル
		Missile missile_{};
		bool isMissileRequested_ = false; //試し用: 次に行動を選ぶときにミサイルを撃つ

		// 中央へ跳んで槍
		CenterJump centerJump_{};
		bool hasPlayerSwung_ = false;        //前のTickからプレイヤーが床を崩したか
		RyoEngine::Vector3 playerForward_{}; //プレイヤーの正面の向き
		float guardTimer_ = 0.0f;            //槍を跳ね返せる残りの秒数

		// 突起
		Spike spike_{};
		bool isSpikeRequested_ = false; //安全な区画に着地してから突起を出す
		Spike perimeterSpikes_{}; //形態中、攻撃と別に外周に残す突起

		// 一斉射撃
		SpearVolley spearVolley_{};

		//HPと形態
		BossPhaseController phaseController_;

		//コンボ
		BossComboRunner comboRunner_;

		//今の形態の技から次の技を選ぶ
		BossAttackSelector attackSelector_;

		//見た目
		BossView view_;
	};
}
