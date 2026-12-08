#include "BossPhaseTable.h"
#include "../Boss.h"
#include "../../../Config/BossConfig.h"
#include <RyoEngine.h>
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>

#ifdef NRELEASE
#include <imgui.h>
#endif

#pragma warning(disable: 4866)
#include <json.hpp>

using namespace RyoEngine;

namespace App {
	namespace {
		using json = nlohmann::json;

		//攻撃の名前から種類にする。知らない名前ならfalse
		//消した攻撃の名前が前のファイルに残っていても、別の攻撃にならないように飛ばすのに使う
		bool TryAttackFromId(const std::string& id, BossAttackType& attack) {
			for (int32_t i = 0; i < kBossAttackTypeCount; ++i) {
				if (id == kBossAttackIds[i]) {
					attack = static_cast<BossAttackType>(i);
					return true;
				}
			}
			return false;
		}

		// -----------------------------------------------------------------
		// 攻撃の変数とJSON
		// -----------------------------------------------------------------

		json AttackParamsToJson(const BossAttackParams& p) {
			json j;
			j["rush"] = {
				{ "windup", p.rush.windup }, { "speed", p.rush.speed }, { "recovery", p.rush.recovery },
				{ "maxDistance", p.rush.maxDistance }, { "bodyRadius", p.rush.bodyRadius }, { "hitRadius", p.rush.hitRadius },
				{ "isTracking", p.rush.isTracking },
			};
			j["groundPunch"] = {
				{ "announcement", p.groundPunch.announcement }, { "recovery", p.groundPunch.recovery },
				{ "waveMaxSteps", p.groundPunch.waveMaxSteps }, { "waveStepDelay", p.groundPunch.waveStepDelay },
				{ "bounceHeight", p.groundPunch.bounceHeight }, { "bounceSpeed", p.groundPunch.bounceSpeed },
				{ "bounceDamping", p.groundPunch.bounceDamping }, { "knockbackCells", p.groundPunch.knockbackCells },
				{ "useRange", p.groundPunch.useRange }, { "knockbackDuration", p.groundPunch.knockbackDuration },
				{ "knockbackLiftSpeed", p.groundPunch.knockbackLiftSpeed },
			};
			j["stamp"] = {
				{ "announcement", p.stamp.announcement }, { "riseDuration", p.stamp.riseDuration },
				{ "hoverDuration", p.stamp.hoverDuration }, { "lockDuration", p.stamp.lockDuration },
				{ "fallDuration", p.stamp.fallDuration }, { "hoverHeight", p.stamp.hoverHeight },
				{ "recovery", p.stamp.recovery },
			};
			j["missile"] = {
				{ "trackDuration", p.missile.trackDuration }, { "speed", p.missile.speed },
				{ "spacing", p.missile.spacing }, { "count", p.missile.count }, { "recovery", p.missile.recovery },
			};
			j["centerJump"] = {
				{ "jumpDuration", p.centerJump.jumpDuration }, { "jumpHeight", p.centerJump.jumpHeight },
				{ "spearCount", p.centerJump.spearCount }, { "spearDistance", p.centerJump.spearDistance },
				{ "spearOrbitSpeed", p.centerJump.spearOrbitSpeed }, { "spearInterval", p.centerJump.spearInterval },
				{ "spearSpeed", p.centerJump.spearSpeed }, { "spearBlinkTime", p.centerJump.spearBlinkTime },
				{ "reflectWindow", p.centerJump.reflectWindow }, { "reflectDamage", p.centerJump.reflectDamage },
				{ "recovery", p.centerJump.recovery }, { "avoidIsolatedLanding", p.centerJump.avoidIsolatedLanding },
			};
			j["spike"] = {
				{ "warning", p.spike.warning }, { "riseDuration", p.spike.riseDuration },
				{ "holdDuration", p.spike.holdDuration }, { "sinkDuration", p.spike.sinkDuration },
				{ "spacing", p.spike.spacing }, { "offset", p.spike.offset }, { "isAlongZ", p.spike.isAlongZ },
				{ "isCross", p.spike.isCross }, { "crossDelay", p.spike.crossDelay },
				{ "height", p.spike.height }, { "width", p.spike.width }, { "recovery", p.spike.recovery },
				{ "fillTwoSections", p.spike.fillTwoSections }, { "cooldown", p.spike.cooldown },
			};
			j["volley"] = {
				{ "spearCount", p.volley.spearCount }, { "spearDistance", p.volley.spearDistance },
				{ "orbitSpeed", p.volley.orbitSpeed }, { "interval", p.volley.interval },
				{ "speed", p.volley.speed }, { "blinkTime", p.volley.blinkTime },
				{ "reflectWindow", p.volley.reflectWindow }, { "reflectDamage", p.volley.reflectDamage },
				{ "cooldown", p.volley.cooldown }, { "recovery", p.volley.recovery },
			};
			return j;
		}

		//書いていない値は初期値のまま
		BossAttackParams AttackParamsFromJson(const json& j) {
			BossAttackParams p{};
			if (j.contains("rush")) {
				const json& r = j["rush"];
				p.rush.windup = r.value("windup", p.rush.windup);
				p.rush.speed = r.value("speed", p.rush.speed);
				p.rush.recovery = r.value("recovery", p.rush.recovery);
				p.rush.maxDistance = r.value("maxDistance", p.rush.maxDistance);
				p.rush.bodyRadius = r.value("bodyRadius", p.rush.bodyRadius);
				p.rush.hitRadius = r.value("hitRadius", p.rush.hitRadius);
				p.rush.isTracking = r.value("isTracking", p.rush.isTracking);
			}
			if (j.contains("groundPunch")) {
				const json& g = j["groundPunch"];
				p.groundPunch.announcement = g.value("announcement", p.groundPunch.announcement);
				p.groundPunch.recovery = g.value("recovery", p.groundPunch.recovery);
				p.groundPunch.waveMaxSteps = g.value("waveMaxSteps", p.groundPunch.waveMaxSteps);
				p.groundPunch.waveStepDelay = g.value("waveStepDelay", p.groundPunch.waveStepDelay);
				p.groundPunch.bounceHeight = g.value("bounceHeight", p.groundPunch.bounceHeight);
				p.groundPunch.bounceSpeed = g.value("bounceSpeed", p.groundPunch.bounceSpeed);
				p.groundPunch.bounceDamping = g.value("bounceDamping", p.groundPunch.bounceDamping);
				p.groundPunch.knockbackCells = g.value("knockbackCells", p.groundPunch.knockbackCells);
				p.groundPunch.useRange = g.value("useRange", p.groundPunch.useRange);
				p.groundPunch.knockbackDuration = g.value("knockbackDuration", p.groundPunch.knockbackDuration);
				p.groundPunch.knockbackLiftSpeed = g.value("knockbackLiftSpeed", p.groundPunch.knockbackLiftSpeed);
			}
			if (j.contains("stamp")) {
				const json& s = j["stamp"];
				p.stamp.announcement = s.value("announcement", p.stamp.announcement);
				p.stamp.riseDuration = s.value("riseDuration", p.stamp.riseDuration);
				p.stamp.hoverDuration = s.value("hoverDuration", p.stamp.hoverDuration);
				p.stamp.lockDuration = s.value("lockDuration", p.stamp.lockDuration);
				p.stamp.fallDuration = s.value("fallDuration", p.stamp.fallDuration);
				p.stamp.hoverHeight = s.value("hoverHeight", p.stamp.hoverHeight);
				p.stamp.recovery = s.value("recovery", p.stamp.recovery);
			}
			if (j.contains("missile")) {
				const json& m = j["missile"];
				p.missile.trackDuration = m.value("trackDuration", p.missile.trackDuration);
				p.missile.speed = m.value("speed", p.missile.speed);
				p.missile.spacing = m.value("spacing", p.missile.spacing);
				p.missile.count = m.value("count", p.missile.count);
				p.missile.recovery = m.value("recovery", p.missile.recovery);
			}
			if (j.contains("centerJump")) {
				const json& c = j["centerJump"];
				p.centerJump.jumpDuration = c.value("jumpDuration", p.centerJump.jumpDuration);
				p.centerJump.jumpHeight = c.value("jumpHeight", p.centerJump.jumpHeight);
				p.centerJump.spearCount = c.value("spearCount", p.centerJump.spearCount);
				p.centerJump.spearDistance = c.value("spearDistance", p.centerJump.spearDistance);
				p.centerJump.spearOrbitSpeed = c.value("spearOrbitSpeed", p.centerJump.spearOrbitSpeed);
				p.centerJump.spearInterval = c.value("spearInterval", p.centerJump.spearInterval);
				p.centerJump.spearSpeed = c.value("spearSpeed", p.centerJump.spearSpeed);
				p.centerJump.spearBlinkTime = c.value("spearBlinkTime", p.centerJump.spearBlinkTime);
				p.centerJump.reflectWindow = c.value("reflectWindow", p.centerJump.reflectWindow);
				p.centerJump.reflectDamage = c.value("reflectDamage", p.centerJump.reflectDamage);
				p.centerJump.recovery = c.value("recovery", p.centerJump.recovery);
				p.centerJump.avoidIsolatedLanding = c.value("avoidIsolatedLanding", p.centerJump.avoidIsolatedLanding);
			}
			if (j.contains("spike")) {
				const json& s = j["spike"];
				p.spike.warning = s.value("warning", p.spike.warning);
				p.spike.riseDuration = s.value("riseDuration", p.spike.riseDuration);
				p.spike.holdDuration = s.value("holdDuration", p.spike.holdDuration);
				p.spike.sinkDuration = s.value("sinkDuration", p.spike.sinkDuration);
				p.spike.spacing = s.value("spacing", p.spike.spacing);
				p.spike.offset = s.value("offset", p.spike.offset);
				p.spike.isAlongZ = s.value("isAlongZ", p.spike.isAlongZ);
				p.spike.isCross = s.value("isCross", p.spike.isCross);
				p.spike.fillTwoSections = s.value("fillTwoSections", p.spike.fillTwoSections);
				p.spike.crossDelay = s.value("crossDelay", p.spike.crossDelay);
				p.spike.height = s.value("height", p.spike.height);
				p.spike.width = s.value("width", p.spike.width);
				p.spike.recovery = s.value("recovery", p.spike.recovery);
				p.spike.cooldown = s.value("cooldown", p.spike.cooldown);
			}
			if (j.contains("volley")) {
				const json& v = j["volley"];
				p.volley.spearCount = v.value("spearCount", p.volley.spearCount);
				p.volley.spearDistance = v.value("spearDistance", p.volley.spearDistance);
				p.volley.orbitSpeed = v.value("orbitSpeed", p.volley.orbitSpeed);
				p.volley.interval = v.value("interval", p.volley.interval);
				p.volley.speed = v.value("speed", p.volley.speed);
				p.volley.blinkTime = v.value("blinkTime", p.volley.blinkTime);
				p.volley.reflectWindow = v.value("reflectWindow", p.volley.reflectWindow);
				p.volley.reflectDamage = v.value("reflectDamage", p.volley.reflectDamage);
				p.volley.cooldown = v.value("cooldown", p.volley.cooldown);
				p.volley.recovery = v.value("recovery", p.volley.recovery);
			}
			return p;
		}

		// -----------------------------------------------------------------
		// 組み合わせ技と形態のJSON
		// -----------------------------------------------------------------

		json ComboToJson(const BossCombo& combo) {
			json j;
			j["name"] = combo.name;
			j["steps"] = json::array();
			for (const BossComboStep& step : combo.steps) {
				json s;
				s["attack"] = kBossAttackIds[static_cast<int32_t>(step.attack)];
				s["repeat"] = step.repeat;
				s["interval"] = step.interval;
				j["steps"].push_back(s);
			}
			return j;
		}

		BossCombo ComboFromJson(const json& j) {
			BossCombo combo{};
			combo.name = j.value("name", combo.name);
			if (j.contains("steps") && j["steps"].is_array()) {
				for (const json& s : j["steps"]) {
					BossComboStep step{};
					//消した攻撃の段は飛ばす
					if (!TryAttackFromId(s.value("attack", std::string{}), step.attack)) {
						continue;
					}
					step.repeat = s.value("repeat", step.repeat);
					step.interval = s.value("interval", step.interval);
					combo.steps.push_back(step);
				}
			}
			return combo;
		}

		json PhaseToJson(const BossPhaseData& phase) {
			json j;
			j["name"] = phase.name;
			j["maxHp"] = phase.maxHp;
			j["isSeated"] = phase.isSeated;
			j["hammerDamage"] = phase.hammerDamage;
			j["moveSpeed"] = phase.moveSpeed;
			j["canJump"] = phase.canJump;
			j["evacuateSmallIsland"] = phase.evacuateSmallIsland;
			j["approachRange"] = phase.approachRange;
			j["jumpHeight"] = phase.jumpHeight;
			j["gapJumpDuration"] = phase.gapJumpDuration;
			j["evacuateJumpDuration"] = phase.evacuateJumpDuration;
			j["landingSafetyMargin"] = phase.landingSafetyMargin;
			j["thinkInterval"] = phase.thinkInterval;
			j["randomness"] = phase.randomness;
			j["moveStyle"] = kBossMoveStyleIds[static_cast<int32_t>(phase.moveStyle)];
			j["keepDistance"] = phase.keepDistance;
			j["rushFallsIntoHole"] = phase.rushFallsIntoHole;
			j["canEvadeCollapse"] = phase.canEvadeCollapse;
			j["avoidCollapsingCells"] = phase.avoidCollapsingCells;
			j["hasPerimeterSpikes"] = phase.hasPerimeterSpikes;
			j["moves"] = json::array();
			for (const BossMoveEntry& move : phase.moves) {
				json m;
				if (move.isCombo) {
					m["combo"] = move.comboName;
				} else {
					m["attack"] = kBossAttackIds[static_cast<int32_t>(move.attack)];
				}
				m["weight"] = move.weight;
				j["moves"].push_back(m);
			}
			j["attacks"] = AttackParamsToJson(phase.attacks);
			j["atoIchiMasu"] = {
				{ "isEnabled", phase.atoIchiMasu.isEnabled }, { "onGapJump", phase.atoIchiMasu.onGapJump },
				{ "onRushWindup", phase.atoIchiMasu.onRushWindup }, { "onSpike", phase.atoIchiMasu.onSpike },
				{ "onStampLock", phase.atoIchiMasu.onStampLock }, { "onSpears", phase.atoIchiMasu.onSpears },
			};
			return j;
		}

		BossPhaseData PhaseFromJson(const json& j) {
			BossPhaseData phase{};
			phase.name = j.value("name", phase.name);
			phase.maxHp = j.value("maxHp", phase.maxHp);
			phase.isSeated = j.value("isSeated", phase.isSeated);
			phase.hammerDamage = std::max(1, j.value("hammerDamage", phase.hammerDamage));
			phase.moveSpeed = j.value("moveSpeed", phase.moveSpeed);
			phase.canJump = j.value("canJump", phase.canJump);
			phase.evacuateSmallIsland = j.value("evacuateSmallIsland", phase.evacuateSmallIsland);
			phase.approachRange = j.value("approachRange", phase.approachRange);
			phase.jumpHeight = j.value("jumpHeight", phase.jumpHeight);
			phase.gapJumpDuration = j.value("gapJumpDuration", phase.gapJumpDuration);
			phase.evacuateJumpDuration = j.value("evacuateJumpDuration", phase.evacuateJumpDuration);
			phase.landingSafetyMargin = j.value("landingSafetyMargin", phase.landingSafetyMargin);
			phase.thinkInterval = j.value("thinkInterval", phase.thinkInterval);
			//動き方は名前で探す。見つからなければ追いかける
			const std::string moveStyleId = j.value("moveStyle", std::string(kBossMoveStyleIds[0]));
			for (int32_t i = 0; i < kBossMoveStyleCount; ++i) {
				if (moveStyleId == kBossMoveStyleIds[i]) {
					phase.moveStyle = static_cast<BossMoveStyle>(i);
				}
			}
			phase.keepDistance = j.value("keepDistance", phase.keepDistance);
			phase.rushFallsIntoHole = j.value("rushFallsIntoHole", phase.rushFallsIntoHole);
			phase.canEvadeCollapse = j.value("canEvadeCollapse", phase.canEvadeCollapse);
			phase.avoidCollapsingCells = j.value("avoidCollapsingCells", phase.avoidCollapsingCells);
			phase.hasPerimeterSpikes = j.value("hasPerimeterSpikes", phase.hasPerimeterSpikes);
			phase.randomness = j.value("randomness", phase.randomness);
			if (j.contains("moves") && j["moves"].is_array()) {
				for (const json& m : j["moves"]) {
					BossMoveEntry move{};
					move.weight = m.value("weight", move.weight);
					if (m.contains("combo")) {
						move.isCombo = true;
						move.comboName = m.value("combo", std::string{});
					} else if (!TryAttackFromId(m.value("attack", std::string{}), move.attack)) {
						//消した攻撃は飛ばす
						continue;
					}
					phase.moves.push_back(move);
				}
			}
			//前の形のファイルにある「使うコンボ」は組み合わせ技として読む
			if (j.contains("combos") && j["combos"].is_array()) {
				for (const json& c : j["combos"]) {
					BossMoveEntry move{};
					move.isCombo = true;
					move.comboName = c.value("combo", std::string{});
					move.weight = c.value("weight", move.weight);
					phase.moves.push_back(move);
				}
			}
			if (j.contains("attacks")) {
				phase.attacks = AttackParamsFromJson(j["attacks"]);
			}
			if (j.contains("atoIchiMasu")) {
				const json& a = j["atoIchiMasu"];
				AtoIchiMasuSettings& s = phase.atoIchiMasu;
				s.isEnabled = a.value("isEnabled", s.isEnabled);
				s.onGapJump = a.value("onGapJump", s.onGapJump);
				s.onRushWindup = a.value("onRushWindup", s.onRushWindup);
				s.onSpike = a.value("onSpike", s.onSpike);
				s.onStampLock = a.value("onStampLock", s.onStampLock);
				//前の名前で保存したJSONも読めるようにする
				s.onSpears = a.value("onCenterSpears", s.onSpears);
				s.onSpears = a.value("onSpears", s.onSpears);
			}
			return phase;
		}

#ifdef NRELEASE
		//std::stringをImGuiで編集する。変わったらtrue
		bool InputString(const char* label, std::string& text) {
			char buffer[64] = {};
			strncpy_s(buffer, text.c_str(), sizeof(buffer) - 1);
			if (ImGui::InputText(label, buffer, sizeof(buffer))) {
				text = buffer;
				return true;
			}
			return false;
		}

		//選ばれる技の名前。単発か組み合わせかが分かるようにする
		std::string MoveLabel(const BossMoveEntry& move) {
			if (move.isCombo) {
				const bool exists = BossPhaseTable::FindCombo(move.comboName) != nullptr;
				return (exists ? "組み合わせ: " : "組み合わせ(なし): ") + move.comboName;
			}
			return std::string("単発: ") + kBossAttackNames[static_cast<int32_t>(move.attack)];
		}
#endif
	}

	BossPhaseTable& BossPhaseTable::GetInstance() {
		static BossPhaseTable instance;
		//形態がないとボスが動けないので、いつも1つは用意する
		if (instance.phases_.empty()) {
			instance.CreateDefault();
		}
		return instance;
	}

	//保存するフォルダを決める
	void BossPhaseTable::SetFolderPath(const std::string& folderPath) {
		GetInstance().folderPath_ = folderPath;
	}

	std::string BossPhaseTable::GetFullPath() const {
		return folderPath_ + kFileName;
	}

	//ファイルがないときの形態を作る
	void BossPhaseTable::CreateDefault() {
		CreateUnityPhases();

		BossPhaseData fourth{};
		fourth.name = "第4形態";
		fourth.maxHp = 1350;
		fourth.attacks.spike.isCross = true;
		fourth.attacks.spike.fillTwoSections = true;
		fourth.attacks.spike.warning = 2.475f;
		fourth.attacks.spike.cooldown = 12.0f;
		BossMoveEntry spike{};
		spike.attack = BossAttackType::Spike;
		spike.weight = 0.5f;
		fourth.moves.push_back(spike);
		phases_.push_back(fourth);

		BossPhaseData fifth{};
		fifth.name = "第5形態";
		fifth.maxHp = 600;
		fifth.isSeated = true;
		fifth.moveSpeed = 0.0f;
		fifth.canJump = false;
		fifth.atoIchiMasu.isEnabled = false;
		phases_.push_back(fifth);
	}

	//Unity版のプロトタイプと同じ3つの形態と組み合わせ技を作る
	void BossPhaseTable::CreateUnityPhases() {
		combos_.clear();
		phases_.clear();

		// 第2形態の組み合わせ技。ロックオン突進を2回してから、中央へ跳んで槍
		// 突進の硬直はコンボの途中で飛ばされるので、Unity版の突進の硬直2秒を間隔にする
		BossCombo lockOn{};
		lockOn.name = "ロックオン突進から槍";
		BossComboStep rushStep{};
		rushStep.attack = BossAttackType::Rush;
		rushStep.repeat = 2;
		rushStep.interval = 2.0f;
		lockOn.steps.push_back(rushStep);
		BossComboStep centerStep{};
		centerStep.attack = BossAttackType::CenterJump;
		lockOn.steps.push_back(centerStep);
		combos_.push_back(lockOn);

		// 第1形態。歩いて近づき、地面パンチだけを6秒おきに出す
		BossPhaseData first{};
		first.name = "第1形態";
		first.maxHp = 1000;
		first.thinkInterval = 6.0f;
		BossMoveEntry groundPunch{};
		groundPunch.attack = BossAttackType::GroundPunch;
		first.moves.push_back(groundPunch);
		//1マス飛び越えの着地地点を落とせると気づかせる
		first.atoIchiMasu.onGapJump = true;
		phases_.push_back(first);

		// 第2形態。プレイヤーを3秒追いかけてから突進する
		BossPhaseData second{};
		second.name = "第2形態";
		second.maxHp = 1000;
		second.attacks.rush.windup = 3.0f;
		second.attacks.rush.recovery = 2.0f;
		BossMoveEntry lockOnMove{};
		lockOnMove.isCombo = true;
		lockOnMove.comboName = lockOn.name;
		second.moves.push_back(lockOnMove);
		//止まっている間に周りを切り離せると気づかせる
		second.atoIchiMasu.onRushWindup = true;
		second.atoIchiMasu.onSpears = true;
		phases_.push_back(second);

		// 第3形態。外周に突起を残し、スタンプをくり返す
		BossPhaseData third{};
		third.name = "第3形態";
		third.maxHp = 1500;
		third.hasPerimeterSpikes = true;
		third.attacks.spike.riseDuration = 0.55f;
		BossMoveEntry stampMove{};
		stampMove.attack = BossAttackType::Stamp;
		third.moves.push_back(stampMove);
		third.atoIchiMasu.onStampLock = true;
		phases_.push_back(third);

		selected_ = 0;
		selectedCombo_ = 0;
	}

	//ファイルから読む
	bool BossPhaseTable::Load() {
		BossPhaseTable& instance = GetInstance();
		std::ifstream file(instance.GetFullPath());
		if (!file.is_open()) {
			instance.CreateDefault();
			instance.isDirty_ = false;
			return false;
		}
		try {
			json j;
			file >> j;
			std::vector<BossCombo> combos;
			if (j.contains("combos") && j["combos"].is_array()) {
				for (const json& combo : j["combos"]) {
					combos.push_back(ComboFromJson(combo));
				}
			}
			std::vector<BossPhaseData> phases;
			if (j.contains("phases") && j["phases"].is_array()) {
				for (const json& phase : j["phases"]) {
					phases.push_back(PhaseFromJson(phase));
				}
			}
			if (phases.empty()) {
				instance.CreateDefault();
			} else {
				instance.combos_ = std::move(combos);
				instance.phases_ = std::move(phases);
			}
			//全部の形態で共通の値。書いていなければ初期値のまま
			if (j.contains("common")) {
				const json& c = j["common"];
				instance.common_.damage = c.value("damage", instance.common_.damage);
				instance.common_.hitHeight = c.value("hitHeight", instance.common_.hitHeight);
				instance.common_.fallDamageRatePerTile = std::clamp(c.value("fallDamageRatePerTile", BossCommonSettings{}.fallDamageRatePerTile), 0.0f, 20.0f);
				instance.common_.maxFallDamageRate = std::clamp(c.value("maxFallDamageRate", BossCommonSettings{}.maxFallDamageRate), 1.0f, 20.0f);
				//怒りの段階。書いていない段階は初期値のまま
				if (c.contains("angerSteps") && c["angerSteps"].is_array()) {
					const json& steps = c["angerSteps"];
					for (size_t i = 0; i < steps.size() && i < instance.common_.angerSteps.size(); ++i) {
						BossAngerStep& step = instance.common_.angerSteps[i];
						step.minBroken = steps[i].value("minBroken", step.minBroken);
						step.moveSpeedRate = steps[i].value("moveSpeedRate", step.moveSpeedRate);
						step.announcementRate = steps[i].value("announcementRate", step.announcementRate);
						step.finalWarningRate = steps[i].value("finalWarningRate", step.finalWarningRate);
						step.attackSpeedRate = steps[i].value("attackSpeedRate", step.attackSpeedRate);
					}
				}
			}
		} catch (const json::exception& e) {
			Logger::LogError("[BossPhaseTable] Load: 読めませんでした: {}\n", e.what());
			instance.CreateDefault();
			instance.isDirty_ = false;
			return false;
		}
		instance.selected_ = std::clamp(instance.selected_, 0, static_cast<int32_t>(instance.phases_.size()) - 1);
		instance.selectedCombo_ = std::clamp(instance.selectedCombo_, 0, std::max(0, static_cast<int32_t>(instance.combos_.size()) - 1));
		instance.isDirty_ = false;
		return true;
	}

	//ファイルに書く
	void BossPhaseTable::Save() {
		BossPhaseTable& instance = GetInstance();
		std::error_code error;
		std::filesystem::create_directories(instance.folderPath_, error);

		json j;
		j["common"] = { { "damage", instance.common_.damage }, { "hitHeight", instance.common_.hitHeight } };
		j["common"]["fallDamageRatePerTile"] = instance.common_.fallDamageRatePerTile;
		j["common"]["maxFallDamageRate"] = instance.common_.maxFallDamageRate;
		j["common"]["angerSteps"] = json::array();
		for (const BossAngerStep& step : instance.common_.angerSteps) {
			j["common"]["angerSteps"].push_back({
				{ "minBroken", step.minBroken },
				{ "moveSpeedRate", step.moveSpeedRate }, { "announcementRate", step.announcementRate },
				{ "finalWarningRate", step.finalWarningRate }, { "attackSpeedRate", step.attackSpeedRate },
			});
		}
		j["combos"] = json::array();
		for (const BossCombo& combo : instance.combos_) {
			j["combos"].push_back(ComboToJson(combo));
		}
		j["phases"] = json::array();
		for (const BossPhaseData& phase : instance.phases_) {
			j["phases"].push_back(PhaseToJson(phase));
		}
		std::ofstream file(instance.GetFullPath());
		if (!file.is_open()) {
			Logger::LogError("[BossPhaseTable] Save: ファイルを開けませんでした: {}\n", instance.GetFullPath());
			return;
		}
		file << j.dump(4);
		instance.isDirty_ = false;
	}

	//全部の形態で共通の値
	const BossCommonSettings& BossPhaseTable::GetCommon() {
		return GetInstance().common_;
	}

	const std::vector<BossPhaseData>& BossPhaseTable::GetPhases() {
		return GetInstance().phases_;
	}

	const std::vector<BossCombo>& BossPhaseTable::GetCombos() {
		return GetInstance().combos_;
	}

	//名前で組み合わせ技を探す
	const BossCombo* BossPhaseTable::FindCombo(const std::string& name) {
		for (const BossCombo& combo : GetInstance().combos_) {
			if (combo.name == name) {
				return &combo;
			}
		}
		return nullptr;
	}

	//ほかの組み合わせ技とかぶらない名前を作る。かぶったら後ろに番号を付ける
	std::string BossPhaseTable::MakeUniqueComboName(const std::string& base) const {
		std::string name = base;
		int32_t number = 2;
		while (std::any_of(combos_.begin(), combos_.end(), [&](const BossCombo& combo) { return combo.name == name; })) {
			name = base + " " + std::to_string(number);
			++number;
		}
		return name;
	}

	// =====================================================================
	// エディタ
	// =====================================================================

	//エディタの画面を出す
	void BossPhaseTable::DrawEditor(Boss* boss) {
#ifdef NRELEASE
		BossPhaseTable& instance = GetInstance();
		//保存していない変更があればタイトルに*を付ける。###の後ろで窓を見分ける
		const char* title = instance.isDirty_ ? "ボス調整 *###BossPhaseEditor" : "ボス調整###BossPhaseEditor";
		if (!ImGui::Begin(title)) {
			ImGui::End();
			return;
		}

		if (ImGui::Button("保存")) {
			Save();
		}
		ImGui::SameLine();
		if (ImGui::Button("ファイルから読み直す")) {
			Load();
		}
		//形態が減っていてもボスの番号を収める
		if (boss != nullptr) {
			boss->GetPhaseController().Sync();
		}
		ImGui::Separator();

		//全部の形態で共通の値
		if (ImGui::CollapsingHeader("全形態共通")) {
			instance.DrawCommon();
		}

		if (ImGui::BeginTabBar("BossPhaseTabs")) {
			if (ImGui::BeginTabItem("技一覧")) {
				instance.DrawMoveListTab(boss);
				ImGui::EndTabItem();
			}
			if (ImGui::BeginTabItem("形態")) {
				instance.DrawPhaseTab(boss);
				ImGui::EndTabItem();
			}
			ImGui::EndTabBar();
		}

		ImGui::End();

		//HPや形態の中身が変わっても収まるように、もう一度合わせる
		if (boss != nullptr) {
			boss->GetPhaseController().Sync();
		}
#else
		(void)boss;
#endif
	}

	// ---------------------------------------------------------------------
	// 技一覧のタブ
	// ---------------------------------------------------------------------

	//上に単発技、下に組み合わせ技
	void BossPhaseTable::DrawMoveListTab(Boss* boss) {
#ifdef NRELEASE
		if (ImGui::CollapsingHeader("単発技  コードで決まる", ImGuiTreeNodeFlags_DefaultOpen)) {
			DrawSingleAttacks(boss);
		}
		if (ImGui::CollapsingHeader("組み合わせ技", ImGuiTreeNodeFlags_DefaultOpen)) {
			ImGui::BeginChild("ComboList", ImVec2(220.0f, 300.0f), ImGuiChildFlags_Border);
			DrawComboList();
			ImGui::EndChild();
			ImGui::SameLine();
			ImGui::BeginChild("ComboDetail", ImVec2(0.0f, 300.0f), ImGuiChildFlags_Border);
			if (combos_.empty()) {
				ImGui::Text("組み合わせ技がありません。左の「追加」で作ってください");
			} else {
				DrawComboDetail(combos_[static_cast<size_t>(selectedCombo_)], boss);
			}
			ImGui::EndChild();
		}
#else
		(void)boss;
#endif
	}

	//単発技の一覧。見るだけで、試しに出すボタンだけ付ける
	void BossPhaseTable::DrawSingleAttacks(Boss* boss) {
#ifdef NRELEASE
		for (int32_t i = 0; i < kBossAttackTypeCount; ++i) {
			ImGui::PushID(i + 3000);
			ImGui::BulletText("%s", kBossAttackNames[i]);
			if (boss != nullptr) {
				ImGui::SameLine(180.0f);
				//1段だけの組み合わせ技として出す
				if (ImGui::SmallButton("今すぐ出す")) {
					BossCombo single{};
					single.steps.push_back(BossComboStep{ static_cast<BossAttackType>(i), 1, 0.0f });
					boss->StartCombo(single);
				}
			}
			ImGui::PopID();
		}
#else
		(void)boss;
#endif
	}

	//組み合わせ技の一覧と、追加・複製・削除・並べ替え
	void BossPhaseTable::DrawComboList() {
#ifdef NRELEASE
		for (size_t i = 0; i < combos_.size(); ++i) {
			ImGui::PushID(static_cast<int>(i));
			if (ImGui::Selectable(combos_[i].name.c_str(), selectedCombo_ == static_cast<int32_t>(i))) {
				selectedCombo_ = static_cast<int32_t>(i);
			}
			ImGui::PopID();
		}
		ImGui::Separator();

		//追加は一番後ろに、突進1回だけの組み合わせ技を足す
		if (ImGui::Button("追加")) {
			BossCombo combo{};
			combo.name = MakeUniqueComboName("組み合わせ技");
			combo.steps.push_back(BossComboStep{});
			combos_.push_back(combo);
			selectedCombo_ = static_cast<int32_t>(combos_.size()) - 1;
			isDirty_ = true;
		}
		if (combos_.empty()) {
			return;
		}
		const size_t selected = static_cast<size_t>(selectedCombo_);
		ImGui::SameLine();
		//複製は選んでいるもののすぐ後ろに入れる。名前はかぶらないようにする
		if (ImGui::Button("複製")) {
			BossCombo copy = combos_[selected];
			copy.name = MakeUniqueComboName(copy.name + " のコピー");
			combos_.insert(combos_.begin() + static_cast<std::ptrdiff_t>(selected) + 1, copy);
			selectedCombo_ += 1;
			isDirty_ = true;
		}
		//消したら、それを選んでいる形態の行も消す
		if (ImGui::Button("削除")) {
			const std::string name = combos_[selected].name;
			combos_.erase(combos_.begin() + static_cast<std::ptrdiff_t>(selected));
			for (BossPhaseData& phase : phases_) {
				std::erase_if(phase.moves, [&](const BossMoveEntry& move) { return move.isCombo && move.comboName == name; });
			}
			selectedCombo_ = std::max(0, std::min(selectedCombo_, static_cast<int32_t>(combos_.size()) - 1));
			isDirty_ = true;
			return;
		}

		//上下に入れかえる
		ImGui::BeginDisabled(selected == 0);
		if (ImGui::ArrowButton("Up", ImGuiDir_Up)) {
			std::swap(combos_[selected], combos_[selected - 1]);
			selectedCombo_ -= 1;
			isDirty_ = true;
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		ImGui::BeginDisabled(selected + 1 >= combos_.size());
		if (ImGui::ArrowButton("Down", ImGuiDir_Down)) {
			std::swap(combos_[selected], combos_[selected + 1]);
			selectedCombo_ += 1;
			isDirty_ = true;
		}
		ImGui::EndDisabled();
#endif
	}

	//選んだ組み合わせ技の名前と段
	void BossPhaseTable::DrawComboDetail(BossCombo& combo, Boss* boss) {
#ifdef NRELEASE
		//名前を変えたら、形態の中の参照も一緒に変える
		const std::string oldName = combo.name;
		if (InputString("名前", combo.name)) {
			for (BossPhaseData& phase : phases_) {
				for (BossMoveEntry& move : phase.moves) {
					if (move.isCombo && move.comboName == oldName) {
						move.comboName = combo.name;
					}
				}
			}
			isDirty_ = true;
		}
		//名前がかぶると形態から選べなくなるので知らせる
		const auto sameNameCount = std::count_if(combos_.begin(), combos_.end(), [&](const BossCombo& other) { return other.name == combo.name; });
		if (sameNameCount > 1) {
			ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "ほかの組み合わせ技と名前がかぶっています");
		}
		ImGui::Separator();

		//段の一覧。消す・動かすのはループが終わってから
		int32_t removeIndex = -1;
		int32_t moveUpIndex = -1;
		for (size_t i = 0; i < combo.steps.size(); ++i) {
			BossComboStep& step = combo.steps[i];
			ImGui::PushID(static_cast<int>(i) + 2000);
			ImGui::Text("%d段目", static_cast<int>(i) + 1);
			ImGui::SameLine();

			int32_t attack = static_cast<int32_t>(step.attack);
			ImGui::SetNextItemWidth(120.0f);
			if (ImGui::Combo("##Attack", &attack, kBossAttackNames, kBossAttackTypeCount)) {
				step.attack = static_cast<BossAttackType>(attack);
				isDirty_ = true;
			}
			ImGui::SameLine();
			ImGui::SetNextItemWidth(80.0f);
			if (ImGui::DragInt("回", &step.repeat, 0.1f, 1, 20)) {
				isDirty_ = true;
			}
			ImGui::SameLine();
			ImGui::SetNextItemWidth(80.0f);
			if (ImGui::DragFloat("秒あけて次へ", &step.interval, 0.01f, 0.0f, 5.0f)) {
				isDirty_ = true;
			}
			ImGui::SameLine();
			ImGui::BeginDisabled(i == 0);
			if (ImGui::ArrowButton("Up", ImGuiDir_Up)) {
				moveUpIndex = static_cast<int32_t>(i);
			}
			ImGui::EndDisabled();
			ImGui::SameLine();
			if (ImGui::SmallButton("×")) {
				removeIndex = static_cast<int32_t>(i);
			}
			ImGui::PopID();
		}
		if (moveUpIndex > 0) {
			std::swap(combo.steps[static_cast<size_t>(moveUpIndex)], combo.steps[static_cast<size_t>(moveUpIndex) - 1]);
			isDirty_ = true;
		}
		if (removeIndex >= 0) {
			combo.steps.erase(combo.steps.begin() + removeIndex);
			isDirty_ = true;
		}
		if (ImGui::Button("段を足す")) {
			combo.steps.push_back(BossComboStep{});
			isDirty_ = true;
		}

		//試しにボスに出させる
		if (boss != nullptr) {
			ImGui::Separator();
			if (ImGui::Button("この組み合わせ技を今すぐ出す")) {
				boss->StartCombo(combo);
			}
			if (boss->IsComboActive()) {
				ImGui::SameLine();
				ImGui::Text("技の途中");
			}
		}
#else
		(void)combo;
		(void)boss;
#endif
	}

	// ---------------------------------------------------------------------
	// 形態のタブ
	// ---------------------------------------------------------------------

	//形態を選んで、その形態の中身を出す
	void BossPhaseTable::DrawPhaseTab(Boss* boss) {
#ifdef NRELEASE
		DrawPhaseSelector();
		//形態が消されたりしても、ボスの番号とHPが範囲に収まるようにする
		if (boss != nullptr) {
			boss->GetPhaseController().Sync();
		}
		ImGui::Separator();

		BossPhaseData& phase = phases_[static_cast<size_t>(selected_)];
		if (ImGui::CollapsingHeader("基本", ImGuiTreeNodeFlags_DefaultOpen)) {
			DrawPhaseBasic(phase);
		}
		if (ImGui::CollapsingHeader("選ばれる技", ImGuiTreeNodeFlags_DefaultOpen)) {
			DrawPhaseMoves(phase);
		}
		if (ImGui::CollapsingHeader("各攻撃の変数")) {
			DrawPhaseAttackParams(phase);
		}
		if (ImGui::CollapsingHeader("アトイチマス")) {
			DrawPhaseAtoIchiMasu(phase);
		}
		if (boss != nullptr) {
			DrawPhaseDebug(*boss);
		}
#else
		(void)boss;
#endif
	}

	//形態のコンボボックスと、追加・複製・削除・並べ替え
	void BossPhaseTable::DrawPhaseSelector() {
#ifdef NRELEASE
		const std::string preview = "第" + std::to_string(selected_ + 1) + "形態: " + phases_[static_cast<size_t>(selected_)].name;
		ImGui::SetNextItemWidth(240.0f);
		if (ImGui::BeginCombo("形態", preview.c_str())) {
			for (size_t i = 0; i < phases_.size(); ++i) {
				ImGui::PushID(static_cast<int>(i));
				const std::string label = "第" + std::to_string(i + 1) + "形態: " + phases_[i].name + "  HP " + std::to_string(phases_[i].maxHp);
				if (ImGui::Selectable(label.c_str(), selected_ == static_cast<int32_t>(i))) {
					selected_ = static_cast<int32_t>(i);
				}
				ImGui::PopID();
			}
			ImGui::EndCombo();
		}

		const size_t selected = static_cast<size_t>(selected_);
		//追加は一番後ろに初期値の形態を足す
		if (ImGui::Button("追加")) {
			BossPhaseData phase{};
			phase.name = "第" + std::to_string(phases_.size() + 1) + "形態";
			phases_.push_back(phase);
			selected_ = static_cast<int32_t>(phases_.size()) - 1;
			isDirty_ = true;
		}
		ImGui::SameLine();
		//複製は選んでいる形態のすぐ後ろに入れる。攻撃の変数もそのままコピーされる
		if (ImGui::Button("複製")) {
			BossPhaseData copy = phases_[selected];
			copy.name += " のコピー";
			phases_.insert(phases_.begin() + static_cast<std::ptrdiff_t>(selected) + 1, copy);
			selected_ += 1;
			isDirty_ = true;
		}
		ImGui::SameLine();
		//最後の1つは消せない
		ImGui::BeginDisabled(phases_.size() <= 1);
		if (ImGui::Button("削除")) {
			phases_.erase(phases_.begin() + static_cast<std::ptrdiff_t>(selected));
			selected_ = std::min(selected_, static_cast<int32_t>(phases_.size()) - 1);
			isDirty_ = true;
		}
		ImGui::EndDisabled();
		ImGui::SameLine();

		//前後に入れかえる
		ImGui::BeginDisabled(selected == 0);
		if (ImGui::ArrowButton("Up", ImGuiDir_Up)) {
			std::swap(phases_[selected], phases_[selected - 1]);
			selected_ -= 1;
			isDirty_ = true;
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		ImGui::BeginDisabled(selected + 1 >= phases_.size());
		if (ImGui::ArrowButton("Down", ImGuiDir_Down)) {
			std::swap(phases_[selected], phases_[selected + 1]);
			selected_ += 1;
			isDirty_ = true;
		}
		ImGui::EndDisabled();

		////今の形態と組み合わせ技を全部消して、Unity版と同じものにする。押しまちがえないように確認を出す
		//if (!isConfirmingUnityReset_) {
		//	if (ImGui::Button("Unity版の形態で作り直す")) {
		//		isConfirmingUnityReset_ = true;
		//	}
		//} else {
		//	ImGui::TextUnformatted("今の形態と組み合わせ技は全部消えます");
		//	if (ImGui::Button("作り直す")) {
		//		CreateUnityPhases();
		//		isConfirmingUnityReset_ = false;
		//		isDirty_ = true;
		//	}
		//	ImGui::SameLine();
		//	if (ImGui::Button("やめる")) {
		//		isConfirmingUnityReset_ = false;
		//	}
		//}
#endif
	}

	//全部の形態で共通の値
	void BossPhaseTable::DrawCommon() {
#ifdef NRELEASE
		bool changed = false;
		changed |= ImGui::DragInt("ダメージ", &common_.damage, 0.1f, 0, 10);
		changed |= ImGui::DragFloat("攻撃が上下に届く距離", &common_.hitHeight, 0.01f, 0.0f, 10.0f);
		if (ImGui::TreeNode("防御低下")) {
			changed |= ImGui::DragFloat("床1枚あたりの落下ダメージ倍率の増加", &common_.fallDamageRatePerTile,
				0.01f, 0.0f, 20.0f, "+%.2f", ImGuiSliderFlags_AlwaysClamp);
			changed |= ImGui::DragFloat("落下ダメージ倍率の上限", &common_.maxFallDamageRate,
				0.01f, 1.0f, 20.0f, "×%.2f", ImGuiSliderFlags_AlwaysClamp);
			ImGui::TreePop();
		}

		//怒りの段階ごとの倍率
		if (ImGui::TreeNode("怒りの段階")) {
			for (size_t i = 0; i < common_.angerSteps.size(); ++i) {
				BossAngerStep& step = common_.angerSteps[i];
				const std::string label = "段階" + std::to_string(i + 1);
				if (ImGui::TreeNode(label.c_str())) {
					changed |= ImGui::DragInt("壊したマスの数", &step.minBroken, 0.1f, 0, 999);
					changed |= ImGui::DragFloat("移動速度倍率", &step.moveSpeedRate, 0.01f, 0.0f, 10.0f);
					changed |= ImGui::DragFloat("攻撃予告倍率", &step.announcementRate, 0.01f, 0.0f, 10.0f);
					changed |= ImGui::DragFloat("直前攻撃予告倍率", &step.finalWarningRate, 0.01f, 0.0f, 10.0f);
					changed |= ImGui::DragFloat("攻撃速度倍率", &step.attackSpeedRate, 0.01f, 0.1f, 10.0f);
					ImGui::TreePop();
				}
			}
			ImGui::TreePop();
		}
		if (changed) {
			isDirty_ = true;
		}
#endif
	}

	//形態の名前・HP・移動と判断
	void BossPhaseTable::DrawPhaseBasic(BossPhaseData& phase) {
#ifdef NRELEASE
		bool changed = false;
		changed |= InputString("名前", phase.name);
		changed |= ImGui::DragInt("HP", &phase.maxHp, 1.0f, 1, 100000);
		changed |= ImGui::Checkbox("尻もちをついてハンマーで攻撃される", &phase.isSeated);
		if (phase.isSeated) {
			changed |= ImGui::DragInt("ハンマー1発のダメージ", &phase.hammerDamage, 1.0f, 1, 100000);
		}
		changed |= ImGui::DragFloat("移動の速さ", &phase.moveSpeed, 0.01f, 0.0f, 20.0f);
		changed |= ImGui::Checkbox("1マス飛び越え", &phase.canJump);
		changed |= ImGui::DragFloat("1マス飛び越えの秒数 0なら速さで決まる", &phase.gapJumpDuration, 0.01f, 0.0f, 10.0f);
		changed |= ImGui::DragFloat("跳ぶ高さ", &phase.jumpHeight, 0.01f, 0.0f, 10.0f);
		changed |= ImGui::DragFloat("どこまで近づいたら止まるか", &phase.approachRange, 0.01f, 0.0f, 20.0f);
		changed |= ImGui::DragFloat("逃げるときに跳ぶ秒数", &phase.evacuateJumpDuration, 0.01f, 0.05f, 5.0f);
		changed |= ImGui::DragFloat("着地の余裕の秒数", &phase.landingSafetyMargin, 0.01f, 0.0f, 5.0f);
		//changed |= ImGui::Checkbox("先回り避難", &phase.evacuateSmallIsland);
		changed |= ImGui::DragFloat("考える間隔の秒数", &phase.thinkInterval, 0.01f, 0.0f, 20.0f);
		changed |= ImGui::DragFloat("迷い", &phase.randomness, 0.01f, 0.0f, 10.0f);
		int32_t moveStyle = static_cast<int32_t>(phase.moveStyle);
		if (ImGui::Combo("動き方", &moveStyle, kBossMoveStyleNames, kBossMoveStyleCount)) {
			phase.moveStyle = static_cast<BossMoveStyle>(moveStyle);
			changed = true;
		}
		changed |= ImGui::DragFloat("距離を保つときのマスの数", &phase.keepDistance, 0.01f, 0.0f, 20.0f);
		changed |= ImGui::Checkbox("突進で穴に落ちる", &phase.rushFallsIntoHole);
		changed |= ImGui::Checkbox("足元が崩れるとき逃げる", &phase.canEvadeCollapse);
		changed |= ImGui::Checkbox("崩れる予定のマスに跳ばない", &phase.avoidCollapsingCells);
		changed |= ImGui::Checkbox("外周に突起を出す", &phase.hasPerimeterSpikes);
		if (changed) {
			isDirty_ = true;
		}
#else
		(void)phase;
#endif
	}

	//選ばれる技。単発技と組み合わせ技を同じコンボボックスから選ぶ
	void BossPhaseTable::DrawPhaseMoves(BossPhaseData& phase) {
#ifdef NRELEASE
		//消すのはループが終わってから
		int32_t removeIndex = -1;
		for (size_t i = 0; i < phase.moves.size(); ++i) {
			BossMoveEntry& move = phase.moves[i];
			ImGui::PushID(static_cast<int>(i) + 1000);

			ImGui::SetNextItemWidth(220.0f);
			if (ImGui::BeginCombo("##Move", MoveLabel(move).c_str())) {
				//上に単発技
				for (int32_t a = 0; a < kBossAttackTypeCount; ++a) {
					const bool isSelected = !move.isCombo && move.attack == static_cast<BossAttackType>(a);
					const std::string label = std::string("単発: ") + kBossAttackNames[a];
					if (ImGui::Selectable(label.c_str(), isSelected)) {
						move.isCombo = false;
						move.attack = static_cast<BossAttackType>(a);
						isDirty_ = true;
					}
				}
				//下に組み合わせ技
				if (!combos_.empty()) {
					ImGui::Separator();
				}
				for (const BossCombo& combo : combos_) {
					const bool isSelected = move.isCombo && move.comboName == combo.name;
					const std::string label = "組み合わせ: " + combo.name;
					if (ImGui::Selectable(label.c_str(), isSelected)) {
						move.isCombo = true;
						move.comboName = combo.name;
						isDirty_ = true;
					}
				}
				ImGui::EndCombo();
			}
			ImGui::SameLine();
			ImGui::SetNextItemWidth(100.0f);
			if (ImGui::DragFloat("重み", &move.weight, 0.01f, 0.0f, 10.0f)) {
				isDirty_ = true;
			}
			ImGui::SameLine();
			if (ImGui::SmallButton("×")) {
				removeIndex = static_cast<int32_t>(i);
			}
			ImGui::PopID();
		}
		if (removeIndex >= 0) {
			phase.moves.erase(phase.moves.begin() + removeIndex);
			isDirty_ = true;
		}
		if (ImGui::Button("技を足す")) {
			phase.moves.push_back(BossMoveEntry{});
			isDirty_ = true;
		}
#else
		(void)phase;
#endif
	}

	//この形態の攻撃の変数。攻撃ごとに折りたたむ
	void BossPhaseTable::DrawPhaseAttackParams(BossPhaseData& phase) {
#ifdef NRELEASE
		bool changed = false;
		BossAttackParams& p = phase.attacks;

		if (ImGui::TreeNode("突進")) {
			changed |= ImGui::DragFloat("ためる秒数", &p.rush.windup, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("速さ", &p.rush.speed, 0.1f, 0.0f, 50.0f);
			changed |= ImGui::DragFloat("硬直の秒数", &p.rush.recovery, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("最大の距離", &p.rush.maxDistance, 0.5f, 0.0f, 200.0f);
			changed |= ImGui::DragFloat("体の半径", &p.rush.bodyRadius, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("当たる距離", &p.rush.hitRadius, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::Checkbox("ためている間プレイヤーを追う", &p.rush.isTracking);
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("地面パンチ")) {
			changed |= ImGui::DragFloat("予備動作の秒数", &p.groundPunch.announcement, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("硬直の秒数", &p.groundPunch.recovery, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragInt("揺らすマスの数", &p.groundPunch.waveMaxSteps, 0.1f, 1, 50);
			changed |= ImGui::DragFloat("1マス伝わる秒数", &p.groundPunch.waveStepDelay, 0.005f, 0.01f, 1.0f);
			changed |= ImGui::DragFloat("跳ねる高さ", &p.groundPunch.bounceHeight, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("跳ねる速さ", &p.groundPunch.bounceSpeed, 0.5f, 0.0f, 100.0f);
			changed |= ImGui::DragFloat("揺れが収まる速さ", &p.groundPunch.bounceDamping, 0.1f, 0.0f, 50.0f);
			changed |= ImGui::DragInt("吹っ飛ばすマスの数", &p.groundPunch.knockbackCells, 0.1f, 0, 10);
			changed |= ImGui::DragFloat("何マス以内に来たら撃つか", &p.groundPunch.useRange, 0.05f, 0.0f, 50.0f);
			changed |= ImGui::DragFloat("吹っ飛ばされている秒数", &p.groundPunch.knockbackDuration, 0.01f, 0.05f, 5.0f);
			changed |= ImGui::DragFloat("吹っ飛ばされるときに浮く速さ", &p.groundPunch.knockbackLiftSpeed, 0.1f, 0.0f, 20.0f);
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("スタンプ")) {
			changed |= ImGui::DragFloat("予告の秒数", &p.stamp.announcement, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("上昇の秒数", &p.stamp.riseDuration, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("滞空の秒数", &p.stamp.hoverDuration, 0.01f, 0.0f, 10.0f);
			changed |= ImGui::DragFloat("直前予告の秒数", &p.stamp.lockDuration, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("落下の秒数", &p.stamp.fallDuration, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("滞空の高さ", &p.stamp.hoverHeight, 0.01f, 0.0f, 20.0f);
			changed |= ImGui::DragFloat("硬直の秒数", &p.stamp.recovery, 0.01f, 0.0f, 5.0f);
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("ミサイル")) {
			changed |= ImGui::DragFloat("発射までの秒数", &p.missile.trackDuration, 0.01f, 0.0f, 10.0f);
			changed |= ImGui::DragFloat("速さ", &p.missile.speed, 0.1f, 0.1f, 100.0f);
			changed |= ImGui::DragInt("何マスおき", &p.missile.spacing, 0.1f, 1, 20);
			//本数は奇数だけ。偶数にされたら1つ足してそろえる
			if (ImGui::DragInt("本数 奇数だけ", &p.missile.count, 0.1f, 1, 21)) {
				if (p.missile.count % 2 == 0) {
					++p.missile.count;
				}
				changed = true;
			}
			changed |= ImGui::DragFloat("硬直の秒数", &p.missile.recovery, 0.01f, 0.0f, 5.0f);
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("中央へ跳んで槍")) {
			changed |= ImGui::DragFloat("跳ぶ秒数", &p.centerJump.jumpDuration, 0.01f, 0.1f, 5.0f);
			changed |= ImGui::DragFloat("跳ぶ高さ", &p.centerJump.jumpHeight, 0.01f, 0.0f, 20.0f);
			changed |= ImGui::DragInt("槍の本数", &p.centerJump.spearCount, 0.1f, 1, 20);
			changed |= ImGui::DragFloat("プレイヤーから何マス離れて回るか", &p.centerJump.spearDistance, 0.01f, 0.5f, 20.0f);
			changed |= ImGui::DragFloat("回る速さ 1秒に何度", &p.centerJump.spearOrbitSpeed, 0.5f, 0.0f, 360.0f);
			changed |= ImGui::DragFloat("1本ずつ撃つ間隔の秒数", &p.centerJump.spearInterval, 0.01f, 0.1f, 5.0f);
			changed |= ImGui::DragFloat("槍の速さ", &p.centerJump.spearSpeed, 0.1f, 0.1f, 100.0f);
			changed |= ImGui::DragFloat("撃つ前に点滅する秒数", &p.centerJump.spearBlinkTime, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("床を崩してから跳ね返せる秒数", &p.centerJump.reflectWindow, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragInt("跳ね返した槍のダメージ", &p.centerJump.reflectDamage, 0.5f, 0, 10000);
			changed |= ImGui::DragFloat("硬直の秒数", &p.centerJump.recovery, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::Checkbox("切り離されるマスには着地しない", &p.centerJump.avoidIsolatedLanding);
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("突起")) {
			changed |= ImGui::DragFloat("予告の秒数", &p.spike.warning, 0.01f, 0.0f, 10.0f);
			changed |= ImGui::DragFloat("せり上がる秒数", &p.spike.riseDuration, 0.01f, 0.01f, 5.0f);
			changed |= ImGui::DragFloat("全部出きってから出続ける秒数", &p.spike.holdDuration, 0.01f, 0.0f, 20.0f);
			changed |= ImGui::DragFloat("沈む秒数", &p.spike.sinkDuration, 0.01f, 0.05f, 5.0f);
			changed |= ImGui::DragInt("何マスおきの列", &p.spike.spacing, 0.1f, 1, 20);
			changed |= ImGui::DragInt("最初の列の番号", &p.spike.offset, 0.1f, 0, 20);
			changed |= ImGui::Checkbox("zの方向に伸びる列", &p.spike.isAlongZ);
			changed |= ImGui::Checkbox("格子にする", &p.spike.isCross);
			changed |= ImGui::Checkbox("田の形に並べて2区画を埋める", &p.spike.fillTwoSections);
			changed |= ImGui::DragFloat("反対向きの列が遅れる秒数", &p.spike.crossDelay, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("高さ", &p.spike.height, 0.01f, 0.1f, 20.0f);
			changed |= ImGui::DragFloat("1マスに対する太さ", &p.spike.width, 0.01f, 0.05f, 1.0f);
			changed |= ImGui::DragFloat("硬直の秒数", &p.spike.recovery, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("次に選べるまでの秒数", &p.spike.cooldown, 0.1f, 0.0f, 60.0f);
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("一斉射撃")) {
			changed |= ImGui::DragInt("槍の本数", &p.volley.spearCount, 0.1f, 1, 20);
			changed |= ImGui::DragFloat("プレイヤーから何マス離れて回るか", &p.volley.spearDistance, 0.01f, 0.5f, 20.0f);
			changed |= ImGui::DragFloat("回る速さ 1秒に何度", &p.volley.orbitSpeed, 0.5f, 0.0f, 360.0f);
			changed |= ImGui::DragFloat("射撃の間隔の秒数", &p.volley.interval, 0.01f, 0.1f, 10.0f);
			changed |= ImGui::DragFloat("槍の速さ", &p.volley.speed, 0.1f, 0.1f, 100.0f);
			changed |= ImGui::DragFloat("撃つ前に点滅する秒数", &p.volley.blinkTime, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragFloat("床を崩してから跳ね返せる秒数", &p.volley.reflectWindow, 0.01f, 0.0f, 5.0f);
			changed |= ImGui::DragInt("跳ね返した槍のダメージ", &p.volley.reflectDamage, 0.5f, 0, 10000);
			changed |= ImGui::DragFloat("次に選べるまでの秒数", &p.volley.cooldown, 0.1f, 0.0f, 60.0f);
			changed |= ImGui::DragFloat("硬直の秒数", &p.volley.recovery, 0.01f, 0.0f, 5.0f);
			ImGui::TreePop();
		}
		if (changed) {
			isDirty_ = true;
		}
#else
		(void)phase;
#endif
	}

	//アトイチマスを出す状況のチェック
	void BossPhaseTable::DrawPhaseAtoIchiMasu(BossPhaseData& phase) {
#ifdef NRELEASE
		bool changed = false;
		AtoIchiMasuSettings& s = phase.atoIchiMasu;
		changed |= ImGui::Checkbox("アトイチマスを出す", &s.isEnabled);
		//全体を出さないときは、状況のチェックを触れないようにする
		ImGui::BeginDisabled(!s.isEnabled);
		ImGui::TextUnformatted("着地地点を光らせる");
		changed |= ImGui::Checkbox("1マス飛び越えのジャンプ", &s.onGapJump);
		changed |= ImGui::Checkbox("スタンプの直前予告", &s.onStampLock);
		ImGui::TextUnformatted("あと1マスで切り離せるマスを光らせる");
		changed |= ImGui::Checkbox("突進の予備動作", &s.onRushWindup);
		changed |= ImGui::Checkbox("突起を出している間", &s.onSpike);
		changed |= ImGui::Checkbox("槍を撃っている間", &s.onSpears);
		ImGui::EndDisabled();
		if (changed) {
			isDirty_ = true;
		}
#else
		(void)phase;
#endif
	}

	//今のボスの形態とHP、切り替えのボタン
	void BossPhaseTable::DrawPhaseDebug(Boss& boss) {
#ifdef NRELEASE
		if (!ImGui::CollapsingHeader("デバッグ", ImGuiTreeNodeFlags_DefaultOpen)) {
			return;
		}
		const BossPhaseController& controller = boss.GetPhaseController();
		ImGui::Text("今の形態: %d / %d  %s", controller.GetIndex() + 1, static_cast<int>(phases_.size()), controller.GetPhase().name.c_str());
		ImGui::Text("残りHP: %d / %d", controller.GetHp(), controller.GetMaxHp());
		if (controller.IsDefeated()) {
			ImGui::Text("撃破済み");
		}
		if (ImGui::Button("選んでいる形態にする")) {
			boss.DebugForcePhase(selected_);
		}
		ImGui::SameLine();
		if (ImGui::Button("今の形態のHPを0にする")) {
			boss.Damage(controller.GetHp());
		}
#else
		(void)boss;
#endif
	}
}
