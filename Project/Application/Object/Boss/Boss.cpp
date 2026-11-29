#include "Boss.h"
#include "../../Config/GameConfig.h"
#include "../../Stage/Grid/FloorPathFinder.h"
#include "BossPlanner.h"
#include "Phase/BossPhaseTable.h"
#include "BossDetail.h"
#include <algorithm>
#include <array>
#include <string>
#include <cmath>
#include <numbers>

using namespace RyoEngine;
using namespace App::BossDetail;

namespace App
{
	void Boss::Initialize()
	{
		//体と拳と攻撃の予告のモデルはBossViewが作る
		view_.Initialize();
		fistLocal_ = kFistRest;
		RegisterParams();
	}

	//ボスの調整する値をまとめてParamEditorに登録する
	void Boss::RegisterParams() {
		ParamEditor::BeginGroup("Boss");
		view_.RegisterParams();

		//層ごとの強さ。6層目からは1層目に戻る
		ParamEditor::BeginGroup("層ごとの強さ");
		std::array<BossTuning, kBossTuningLayerCount>& table = GetBossTuningTable();
		for (int32_t i = 0; i < kBossTuningLayerCount; ++i) {
			ParamEditor::BeginGroup(std::to_string(i + 1) + "層目");
			RegisterTuningParams(table[static_cast<size_t>(i)]);
			ParamEditor::EndGroup();
		}
		ParamEditor::EndGroup();

		ParamEditor::EndGroup();
	}

	//1層分の強さをParamEditorに登録する
	//長さと速さは床の大きさの倍率をかける前の値
	void Boss::RegisterTuningParams(BossTuning& tuning) {
		ParamEditor::RegisterValue("移動の速さ", &tuning.moveSpeed, 0.01f, 0.0f, 20.0f);
		ParamEditor::RegisterValue("ダメージ", &tuning.damage, 1.0f, 0, 10);

		ParamEditor::BeginGroup("ジャンプ");
		ParamEditor::RegisterFlag("穴を飛び越える", &tuning.canJump);
		ParamEditor::RegisterValue("跳ぶ高さ", &tuning.jumpHeight, 0.01f, 0.0f, 10.0f);
		ParamEditor::RegisterValue("逃げるときに跳ぶ秒数", &tuning.jumpDuration, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("着地の余裕の秒数", &tuning.landingSafetyMargin, 0.01f, 0.0f, 5.0f);
		ParamEditor::EndGroup();

		ParamEditor::BeginGroup("パンチ");
		ParamEditor::RegisterFlag("使う", &tuning.punch);
		ParamEditor::RegisterValue("届く距離", &tuning.punchRange, 0.01f, 0.0f, 20.0f);
		ParamEditor::RegisterValue("横の幅", &tuning.punchWidth, 0.01f, 0.0f, 20.0f);
		ParamEditor::RegisterValue("予告の秒数", &tuning.punchWindup, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("拳が伸びる秒数", &tuning.punchStrikeDuration, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("拳が戻る秒数", &tuning.punchRecovery, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("はじく速さ", &tuning.punchPushSpeed, 0.1f, 0.0f, 50.0f);
		ParamEditor::RegisterValue("はじかれる秒数", &tuning.punchPushDuration, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("浮く速さ", &tuning.punchLiftSpeed, 0.1f, 0.0f, 20.0f);
		ParamEditor::EndGroup();
	}

	//攻撃を全部やめて床の上に置く
	void Boss::Place(const Floor& floor, const Vector3& position)
	{
		Stop();
		cell_ = floor.GetCellAt(position);
		next_ = cell_;
		position_ = position;
		yawDeg_ = 0.0f;
		nextPatternTurn_ = 0;
	}

	//今の形態のHPを減らす。次の形態に進んだらやりかけの攻撃はやめる
	void Boss::Damage(int32_t amount) {
		if (phaseController_.Damage(amount) == BossPhaseController::Event::PhaseChanged) {
			CancelAttacks();
		}
	}

	//今の形態の移動の速さと飛び越えと、攻撃の変数をtuningに入れる
	void Boss::ApplyPhaseTuning(BossTuning& tuning) const {
		const BossPhaseData& phase = phaseController_.GetPhase();
		//層の強さと同じく床の大きさの倍率をかける
		tuning.moveSpeed = phase.moveSpeed * GameConfig::kWorldScale;
		tuning.canJump = phase.canJump;

		const BossAttackParams& attacks = phase.attacks;
		//近接攻撃。届く距離は層の強さと同じく床の大きさの倍率をかける
		tuning.meleeWindup = attacks.melee.windup;
		tuning.meleeRange = attacks.melee.range * GameConfig::kWorldScale;
		tuning.meleeHeight = attacks.melee.height;
		//突進
		tuning.rushWindup = attacks.rush.windup;
		tuning.rushSpeed = attacks.rush.speed;
		tuning.rushRecovery = attacks.rush.recovery;
		tuning.rushMaxDistance = attacks.rush.maxDistance;
		tuning.rushBodyRadius = attacks.rush.bodyRadius;
		tuning.rushHitRadius = attacks.rush.hitRadius;
		tuning.rushIsTracking = attacks.rush.isTracking;
		//地面パンチ
		tuning.groundPunchAnnouncement = attacks.groundPunch.announcement;
		tuning.groundPunchRecovery = attacks.groundPunch.recovery;
		tuning.groundPunchWaveMaxSteps = attacks.groundPunch.waveMaxSteps;
		tuning.groundPunchWaveStepDelay = attacks.groundPunch.waveStepDelay;
		tuning.groundPunchBounceHeight = attacks.groundPunch.bounceHeight;
		tuning.groundPunchBounceSpeed = attacks.groundPunch.bounceSpeed;
		tuning.groundPunchBounceDamping = attacks.groundPunch.bounceDamping;
		tuning.groundPunchKnockbackCells = attacks.groundPunch.knockbackCells;
		tuning.groundPunchUseRange = attacks.groundPunch.useRange;
		//スタンプ
		tuning.stampAnnouncement = attacks.stamp.announcement;
		tuning.stampRiseDuration = attacks.stamp.riseDuration;
		tuning.stampHoverDuration = attacks.stamp.hoverDuration;
		tuning.stampLockDuration = attacks.stamp.lockDuration;
		tuning.stampFallDuration = attacks.stamp.fallDuration;
		tuning.stampHoverHeight = attacks.stamp.hoverHeight;
		tuning.stampRecovery = attacks.stamp.recovery;
		//ミサイル
		tuning.missileTrackDuration = attacks.missile.trackDuration;
		tuning.missileSpeed = attacks.missile.speed;
		tuning.missileSpacing = attacks.missile.spacing;
		tuning.missileCount = attacks.missile.count;
		tuning.missileRecovery = attacks.missile.recovery;
		//中央へ跳んで槍
		tuning.centerJumpDuration = attacks.centerJump.jumpDuration;
		tuning.centerJumpHeight = attacks.centerJump.jumpHeight;
		tuning.spearCount = attacks.centerJump.spearCount;
		tuning.spearDistance = attacks.centerJump.spearDistance;
		tuning.spearOrbitSpeed = attacks.centerJump.spearOrbitSpeed;
		tuning.spearInterval = attacks.centerJump.spearInterval;
		tuning.spearSpeed = attacks.centerJump.spearSpeed;
		tuning.spearBlinkTime = attacks.centerJump.spearBlinkTime;
		tuning.spearReflectWindow = attacks.centerJump.reflectWindow;
		tuning.spearReflectDamage = attacks.centerJump.reflectDamage;
		tuning.centerJumpRecovery = attacks.centerJump.recovery;
		//突起
		tuning.spikeWarning = attacks.spike.warning;
		tuning.spikeRiseDuration = attacks.spike.riseDuration;
		tuning.spikeLifetime = attacks.spike.lifetime;
		tuning.spikeSinkDuration = attacks.spike.sinkDuration;
		tuning.spikeSpacing = attacks.spike.spacing;
		tuning.spikeOffset = attacks.spike.offset;
		tuning.spikeIsAlongZ = attacks.spike.isAlongZ;
		tuning.spikeHeight = attacks.spike.height;
		tuning.spikeWidth = attacks.spike.width;
		tuning.spikeRecovery = attacks.spike.recovery;
	}

	//試し用: 指定した形態にHP満タンで切り替える
	void Boss::DebugForcePhase(int32_t index) {
		phaseController_.ForcePhase(index);
		CancelAttacks();
	}

	//やりかけの攻撃を全部やめる。位置やジャンプはそのまま
	void Boss::CancelAttacks() {
		isWindingUp_ = false;
		isMeleeTellVisible_ = false;
		CancelPunch();
		rush_.Cancel();
		groundPunch_.Cancel();
		stamp_.Cancel();
		missile_.Cancel();
		centerJump_.Cancel();
		spike_.Cancel();
		comboRunner_.Cancel();
	}

	//プレイヤーが床を崩したかと正面の向きを受け取る。跳ね返せる時間はTickで数える
	void Boss::SetPlayerSwing(bool swung, const Vector3& forward) {
		hasPlayerSwung_ = hasPlayerSwung_ || swung;
		playerForward_ = forward;
	}

	//跳ね返した槍のダメージを受ける。最後の形態では倒しきらずにHPを1残す
	void Boss::DamageBySpear(int32_t amount) {
		const int32_t phaseCount = static_cast<int32_t>(BossPhaseTable::GetPhases().size());
		const bool isLastPhase = phaseController_.GetIndex() + 1 >= phaseCount;
		if (isLastPhase) {
			amount = std::min(amount, GetHp() - 1);
		}
		Damage(amount);
	}

	//コンボの攻撃を始める。skipRecoveryなら硬直を飛ばす
	void Boss::StartComboAttack(const Floor& floor, const Vector3& target, const BossTuning& tuning, BossAttackType type, bool skipRecovery) {
		switch (type) {
		case BossAttackType::Rush:
			rush_.SetSkipRecovery(skipRecovery);
			rush_.Start(floor, position_, target, tuning);
			LookAt(rush_.GetForward());
			break;
		case BossAttackType::GroundPunch:
			groundPunch_.SetSkipRecovery(skipRecovery);
			groundPunch_.Start(floor, position_, target, tuning);
			break;
		case BossAttackType::Stamp:
			stamp_.SetSkipRecovery(skipRecovery);
			StartStamp(floor, target, tuning);
			break;
		case BossAttackType::Missile:
			missile_.SetSkipRecovery(skipRecovery);
			missile_.Start(floor, position_, target, tuning);
			break;
		case BossAttackType::CenterJump:
			centerJump_.SetSkipRecovery(skipRecovery);
			centerJump_.Start(floor, position_, target, tuning);
			break;
		case BossAttackType::Spike:
			spike_.SetSkipRecovery(skipRecovery);
			spike_.Start(floor, position_, target, tuning);
			break;
		case BossAttackType::Melee: {
			//近接攻撃はStartAttackの中でStopが呼ばれてコンボも止まるので、残りを覚えておいて戻す
			const BossComboRunner runner = comboRunner_;
			StartAttack(floor, target, tuning, BossActionKind::Melee);
			comboRunner_ = runner;
			break;
		}
		default:
			break;
		}
	}

	//今の形態の技から1つ選んで始める
	bool Boss::TryStartPhaseMove(const Floor& floor, const Vector3& target, const BossTuning& tuning) {
		// 考える間隔の途中なら選ばない
		if (!moveSelector_.CanThink()) {
			return false;
		}

		// 技を選ぶ
		BossMoveEntry move{};
		const float tileSize = std::min(floor.GetTileSizeX(), floor.GetTileSizeZ());
		if (!moveSelector_.Choose(phaseController_.GetPhase(), position_, target, tuning, tileSize, move)) {
			return false;
		}

		// 組み合わせ技なら、コンボとして始める。1段目は次のフレームから出る
		if (move.isCombo) {
			const BossCombo* combo = BossPhaseTable::FindCombo(move.comboName);
			if (combo == nullptr) {
				return false;
			}
			comboRunner_.Start(*combo);
			return true;
		}

		// 単発技ならそのまま始める
		StartComboAttack(floor, target, tuning, move.attack, false);
		return true;
	}

	//スタンプを始めて、プレイヤーの方を向く
	void Boss::StartStamp(const Floor& floor, const Vector3& target, const BossTuning& tuning) {
		stamp_.Start(floor, position_, target, tuning);
		Vector3 toTarget = target - position_;
		toTarget.y = 0.0f;
		if (LengthSquared(toTarget) > 0.0001f) {
			LookAt(toTarget);
		}
	}

	//攻撃とジャンプをやめる
	void Boss::Stop()
	{
		isEvacuating_ = false;
		isWindingUp_ = false;
		isJumping_ = false;
		CancelPunch();
		rush_.Cancel();
		groundPunch_.Cancel();
		stamp_.Cancel();
		missile_.Cancel();
		centerJump_.Cancel();
		spike_.Cancel();
		comboRunner_.Cancel();
		isMeleeTellVisible_ = false;
	}

	//足元が崩れたらとなりの床へ跳んで逃げる
	bool Boss::TryEvadeCollapse(const Floor& floor, const BossTuning& tuning)
	{
		if (isEvacuating_ || !tuning.canJump || IsJumping())
		{
			return false;
		}
		Cell landing{};
		if (!FloorPathFinder::FindLandingNeighbor(floor, position_, tuning.jumpDuration + tuning.landingSafetyMargin, landing))
		{
			return false;
		}
		StartJump(floor, landing, tuning.jumpDuration);
		++nextPatternTurn_;
		return true;
	}

	//攻撃中に足元が崩れそうなら攻撃をやめて逃げることにする
	bool Boss::TryInterruptUnsafeFooting(const Floor& floor, const BossTuning& tuning)
	{
		if (IsJumping() || !IsBusy())
		{
			return false;
		}
		Vector3 destination{};
		if (!BossPlanner::TryFindSafetyStep(floor, position_, tuning.moveSpeed, 0.0f, tuning.landingSafetyMargin, destination))
		{
			return false;
		}
		Stop();
		isEvacuating_ = true;
		evacuationDestination_ = floor.GetCellAt(destination);
		return true;
	}

	//跳んでいるか攻撃中か
	bool Boss::IsBusy() const
	{
		return isJumping_ || isWindingUp_ || punchPhase_ != PunchPhase::None || rush_.IsActive() || groundPunch_.IsActive() || stamp_.IsActive() || missile_.IsActive() || centerJump_.IsActive() || spike_.IsActive() || comboRunner_.IsActive();
	}

	int32_t Boss::Tick(const Floor& floor, const Vector3& target, const BossTuning& tuning, float moveSpeed, float deltaTime)
	{
		//このフレームの結果を消す
		landedThisTick_ = false;
		punchHitThisTick_ = false;

		//プレイヤーが床を崩した直後は槍を跳ね返せる
		if (hasPlayerSwung_) {
			guardTimer_ = tuning.spearReflectWindow;
			hasPlayerSwung_ = false;
		}
		guardTimer_ = std::max(0.0f, guardTimer_ - deltaTime);

		//攻撃中に足元が崩れそうならやめて逃げることにする
		TryInterruptUnsafeFooting(floor, tuning);

#ifdef NRELEASE
		//試し用: Tキーで突進を始める
		if (Input::TriggerKey(DIK_T) && !IsBusy()) {
			rush_.Start(floor, position_, target, tuning);
			LookAt(rush_.GetForward());
		}
		//試し用: Gキーを押したら、次に行動を選ぶときに地面パンチする
		if (Input::TriggerKey(DIK_G)) {
			isGroundPunchRequested_ = true;
		}
		//試し用: Sキーは移動と重なるので、Bキーを押したら次に行動を選ぶときにスタンプする
		if (Input::TriggerKey(DIK_B)) {
			isStampRequested_ = true;
		}
		//試し用: Mキーを押したら、次に行動を選ぶときにミサイルを撃つ
		if (Input::TriggerKey(DIK_M)) {
			isMissileRequested_ = true;
		}
#endif

		//突進中はそれだけ進める
		if (rush_.IsActive()) {
			const int32_t damage = rush_.Update(floor, position_, target, tuning, deltaTime);
			position_ = rush_.GetPosition();
			//ためている間はプレイヤーを追いかけて向きが変わる
			LookAt(rush_.GetForward());
			//終わったら今いるマスを合わせる
			if (!rush_.IsActive()) {
				cell_ = floor.GetCellAt(position_);
				next_ = cell_;
			}
			return damage;
		}

		//地面パンチ中はそれだけ進める
		if (groundPunch_.IsActive()) {
			return groundPunch_.Update(floor, position_, target, tuning, deltaTime);
		}

		//スタンプ中はそれだけ進める
		if (stamp_.IsActive()) {
			const int32_t damage = stamp_.Update(floor, position_, target, tuning, deltaTime);
			position_ = stamp_.GetPosition();
			//着地したら、穴なら落ちる・切り離しの判定をBossBattleにしてもらう
			if (stamp_.IsLandedThisTick()) {
				landedThisTick_ = true;
				cell_ = floor.GetCellAt(position_);
				next_ = cell_;
			}
			return damage;
		}

		//ミサイル中はそれだけ進める。ボスはその場から動かない
		if (missile_.IsActive()) {
			return missile_.Update(floor, position_, target, tuning, deltaTime);
		}

		//中央へ跳んで槍を撃っている間はそれだけ進める
		if (centerJump_.IsActive()) {
			LockOnSpears::Guard guard{};
			guard.isActive = guardTimer_ > 0.0f;
			guard.forward = playerForward_;
			centerJump_.SetGuard(guard);
			const int32_t damage = centerJump_.Update(floor, position_, target, tuning, deltaTime);
			position_ = centerJump_.GetPosition();
			//着地したら、穴なら落ちる・切り離しの判定をBossBattleにしてもらう
			if (centerJump_.IsLandedThisTick()) {
				landedThisTick_ = true;
				cell_ = floor.GetCellAt(position_);
				next_ = cell_;
			}
			//跳ね返した槍が当たったらボスのHPを減らす
			const int32_t reflectedDamage = centerJump_.GetReflectedDamageThisTick();
			if (reflectedDamage > 0) {
				DamageBySpear(reflectedDamage);
			}
			return damage;
		}

		//突起を出している間はそれだけ進める。ボスはその場から動かない
		if (spike_.IsActive()) {
			return spike_.Update(floor, position_, target, tuning, deltaTime);
		}

		//やりかけのパンチとジャンプはそれだけ進める
		if (punchPhase_ != PunchPhase::None)
		{
			return AdvancePunch(floor, target, tuning, deltaTime);
		}
		if (isJumping_)
		{
			AdvanceJump(floor, tuning, deltaTime);
			return 0;
		}

		//近接攻撃の予告が終わったら当てる
		if (isWindingUp_)
		{
			windup_ -= deltaTime;
			if (windup_ > 0.0f)
			{
				return 0;
			}
			isWindingUp_ = false;
			isMeleeTellVisible_ = false;
			Vector3 toTarget = target - position_;
			toTarget.y = 0.0f;
			if (std::sqrt(LengthSquared(toTarget)) <= tuning.meleeRange && std::abs(target.y - floor.GetHeight()) <= tuning.meleeHeight)
			{
				return tuning.damage;
			}
			return 0;
		}

		//逃げ先に着いた
		if (isEvacuating_ && floor.GetCellAt(position_) == evacuationDestination_)
		{
			isEvacuating_ = false;
		}

		//コンボの途中なら、行動を選ぶ代わりに次の攻撃を出す。間隔を待っている間はその場で待つ
		if (comboRunner_.IsActive()) {
			BossAttackType attack{};
			bool skipRecovery = false;
			if (comboRunner_.Next(deltaTime, attack, skipRecovery)) {
				StartComboAttack(floor, target, tuning, attack, skipRecovery);
				return 0;
			}
			if (comboRunner_.IsActive()) {
				return 0;
			}
		}

		//試し用の地面パンチの予約があれば、行動を選ぶ代わりに地面パンチする
		if (isGroundPunchRequested_) {
			isGroundPunchRequested_ = false;
			groundPunch_.Start(floor, position_, target, tuning);
			return 0;
		}

		//試し用のスタンプの予約があれば、行動を選ぶ代わりにスタンプする
		if (isStampRequested_) {
			isStampRequested_ = false;
			StartStamp(floor, target, tuning);
			return 0;
		}

		//試し用のミサイルの予約があれば、行動を選ぶ代わりにミサイルを撃つ
		if (isMissileRequested_) {
			isMissileRequested_ = false;
			missile_.Start(floor, position_, target, tuning);
			return 0;
		}

		//形態に選ばれる技があるときは、攻撃はmoveSelector_に選ばせる
		//BossPlannerにはパンチを選ばせず、移動と逃げるのだけ任せる
		const bool hasPhaseMoves = !phaseController_.GetPhase().moves.empty();
		BossTuning planTuning = tuning;
		if (hasPhaseMoves) {
			planTuning.punch = false;
		}

		//BossPlannerで何をするか決める
		const BossPlannedAction action = BossPlanner::Choose(floor, position_, target, planTuning, moveSpeed, nextPatternTurn_, 0.0f,
			isEvacuating_, floor.GetCellCenter(evacuationDestination_));
		if (action.kind == BossActionKind::Fall)
		{
			return 0; //落ちるのはGameが見る
		}

		//逃げている途中でなければ、形態の技を選ぶ
		const bool isEscaping = isEvacuating_ || (action.kind == BossActionKind::Move && action.isEvading);
		if (hasPhaseMoves && !isEscaping) {
			moveSelector_.Update(deltaTime);
			if (TryStartPhaseMove(floor, target, tuning)) {
				++nextPatternTurn_;
				return 0;
			}
			//技を選ばなかったときは、近づく移動だけする。BossPlannerの攻撃は使わない
			if (action.kind != BossActionKind::Move) {
				return 0;
			}
		}
		if (action.kind == BossActionKind::Move)
		{
			//1マス跳び、逃げるときは逃げ先を覚えておく
			if (!action.isBlocked)
			{
				if (action.isEvading)
				{
					isEvacuating_ = true;
					evacuationDestination_ = floor.GetCellAt(action.to);
				}
				StartJump(floor, floor.GetCellAt(action.to), action.duration, isEvacuating_);
				AdvanceJump(floor, tuning, deltaTime);
			}
		}
		else if (!StartAttack(floor, target, tuning, action.kind))
		{
			return 0;
		}

		//1回動いた
		++nextPatternTurn_;
		return 0;
	}

	//その向きを向く
	void Boss::LookAt(const Vector3& direction)
	{
		yawDeg_ = std::atan2(direction.x, direction.z) * 180.0f / std::numbers::pi_v<float>;
	}

	//前の向き
	Vector3 Boss::GetForward() const
	{
		return RotateY({ 0.0f, 0.0f, 1.0f }, yawDeg_);
	}

	//ボスから見た位置をワールドの位置にする
	Vector3 Boss::ToWorld(const Vector3& local) const
	{
		return position_ + RotateY(local, yawDeg_);
	}

	//ワールドの位置をボスから見た位置にする
	Vector3 Boss::ToLocal(const Vector3& world) const
	{
		return RotateY(world - position_, -yawDeg_);
	}

	void Boss::StartJump(const Floor& floor, const Cell& landing, float duration, bool isEvacuation)
	{
		//逃げるためのジャンプでなければ逃げるのはやめる
		if (!isEvacuation)
		{
			isEvacuating_ = false;
		}
		//攻撃をやめて行き先と時間と始まりの位置を決める
		CancelPunch();
		groundPunch_.Cancel();
		stamp_.Cancel();
		missile_.Cancel();
		centerJump_.Cancel();
		spike_.Cancel();
		isWindingUp_ = false;
		isMeleeTellVisible_ = false;
		isJumping_ = true;
		next_ = landing;
		jumpElapsed_ = 0.0f;
		jumpDuration_ = duration;
		jumpOrigin_ = position_;
		//着地先の方を向く
		const Vector3 toLanding = floor.GetCellCenter(landing) - jumpOrigin_;
		if (LengthSquared(Vector3{ toLanding.x, 0.0f, toLanding.z }) > 0.0001f)
		{
			LookAt(toLanding);
		}
	}

	//跳んでいる途中を進める
	void Boss::AdvanceJump(const Floor& floor, const BossTuning& tuning, float deltaTime)
	{
		jumpElapsed_ += deltaTime;
		//0から1の進み具合
		float t = 1.0f;
		if (jumpDuration_ > 0.0f)
		{
			t = std::clamp(jumpElapsed_ / jumpDuration_, 0.0f, 1.0f);
		}
		//マスの線にそって山なりに進む
		Vector3 position = Floor::AlongGrid(jumpOrigin_, floor.GetCellCenter(next_), t);
		position.y += 4.0f * tuning.jumpHeight * t * (1.0f - t);
		position_ = position;
		//上下に動かず歩くときは穴の上に来たらそこで止まって落ちる
		if (tuning.jumpHeight <= 0.0f && !floor.IsSolid(floor.GetCellAt(position)))
		{
			next_ = floor.GetCellAt(position);
			cell_ = next_;
			isJumping_ = false;
			landedThisTick_ = true;
			return;
		}
		if (t < 1.0f)
		{
			return;
		}
		//着いた
		cell_ = next_;
		isJumping_ = false;
		landedThisTick_ = true;
	}

	void Boss::UpdateVisuals()
	{
		//当たってつぶれたのがだんだん戻る
		flinch_ = std::max(0.0f, flinch_ - RyoEngine::GetDeltaTime() * GameConfig::kBossFlinchRecover);
		view_.Update(*this);
	}

	//足場が当たってむぎゅっとつぶれる
	void Boss::Flinch(float power)
	{
		flinch_ = std::min(1.0f, std::max(flinch_, power));
	}

	//体と拳と攻撃の予告を描く
	void Boss::Draw()
	{
		view_.Draw(*this);
	}
}
