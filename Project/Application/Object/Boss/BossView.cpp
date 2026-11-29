#include "BossView.h"
#include "Boss.h"
#include "../../Config/GameConfig.h"
#include "BossDetail.h"
#include "../ModelColor.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;
using namespace App::BossDetail;

namespace App
{
	namespace
	{
		//予告の大きさと位置
		constexpr float kMeleeTellHeight = 0.025f; //近接攻撃の予告の厚さ
		constexpr float kMeleeTellY = 0.035f;
		constexpr float kPunchTellHeight = 0.035f; //パンチの予告の厚さ
		constexpr float kPunchTellY = 0.05f;

		//1辺2のcube.objを1辺sizeの箱にする大きさ
		Vector3 CubeScale(const Vector3& size)
		{
			return size * (1.0f / GameConfig::kCubeModelSize);
		}
	}

	//モデルを作る
	void BossView::Initialize()
	{
		//mtlの色のままのボスのモデル
		body_ = Model::Create(GameConfig::kBossModel);
		ModelColor::Apply(*body_, GameConfig::kBossModel);
		//透かしたあとに戻せるように、塗った色と混ぜ方を覚えておく
		for (size_t i = 0; i < body_->GetMeshCount(); ++i)
		{
			bodyColors_.push_back(body_->GetColor(i));
			bodyBlends_.push_back(body_->GetBlendMode(i));
		}

		//モデルの手と同じ緑の箱の拳
		fist_ = Model::Create(GameConfig::kCubeModel);
		fist_->SetColor(GameConfig::kBossFistColor);

		//足元の板の近接攻撃の予告
		meleeTell_ = Model::Create(GameConfig::kCubeModel);
		meleeTell_->SetColor(GameConfig::kAttackColor);
		meleeTell_->SetCastShadow(false);

		//前にのびる板のパンチの予告
		punchTell_ = Model::Create(GameConfig::kCubeModel);
		punchTell_->SetColor(GameConfig::kWarningColor);
		punchTell_->SetCastShadow(false);
	}

	//立っているか仰向けに寝ているかで体の行列を確定する
	void BossView::UpdateBody(const Boss& boss)
	{
		//寝ている間はすうすう息をして、足場が当たるとむぎゅっとつぶれる
		breath_ += GetDeltaTime();
		const float sleep = boss.GetSleep();
		const float breath = 1.0f + std::sin(breath_ * GameConfig::kBossSleepBreathSpeed) * GameConfig::kBossSleepBreath * sleep;
		const float squash = 1.0f - GameConfig::kBossFlinchSquash * boss.GetFlinch();
		const float widen = 1.0f + GameConfig::kBossFlinchSquash * 0.5f * boss.GetFlinch();
		const Vector3& modelScale = GameConfig::kBossModelScale;
		if (sleep < 0.5f)
		{
			body_->SetScale({ modelScale.x * widen, modelScale.y * squash, modelScale.z * widen });
			body_->SetRotate({ 0.0f, boss.GetYawDeg() + GameConfig::kBossModelYaw, 0.0f });
			body_->SetTranslate(boss.GetPosition());
			body_->TransferMatrix();
			return;
		}

		//仰向けは正面を上へ倒して、頭を向いていた方の反対へ寝かせ、体のまん中をマスに合わせる
		const Vector3 forward = boss.GetForward();
		const Vector3 head = { -forward.x, 0.0f, -forward.z };
		const float headDeg = std::atan2(head.z, head.x) * 180.0f / std::numbers::pi_v<float>;
		body_->SetScale({ modelScale.x * breath * squash, modelScale.y * widen, modelScale.z * breath * widen });
		body_->SetRotate({ headDeg, 0.0f, -90.0f });
		const float center = GameConfig::kBossSleepCenter * modelScale.y;
		body_->SetTranslate(boss.GetPosition() + Vector3{ -head.x * center, GameConfig::kBossSleepLift * modelScale.x, -head.z * center });
		body_->TransferMatrix();
	}

	//調整する値をParamEditorに登録する
	void BossView::RegisterParams() {
		ParamEditor::BeginGroup("警告の板");
		ParamEditor::RegisterValue("床からの高さ", &rushTellY_, 0.005f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("板の厚さ", &rushTellHeight_, 0.005f, 0.001f, 1.0f);
		ParamEditor::RegisterValue("1マスに対する大きさ", &rushTellScale_, 0.01f, 0.1f, 1.0f);
		ParamEditor::RegisterColor("スタンプの直前予告の色", &lockedTellColor_);
		ParamEditor::EndGroup();

		ParamEditor::BeginGroup("ミサイル");
		ParamEditor::RegisterValue("1マスに対する大きさ", &missileSize_, 0.01f, 0.05f, 2.0f);
		ParamEditor::RegisterColor("色", &missileColor_);
		ParamEditor::EndGroup();

		ParamEditor::BeginGroup("中央へ跳んで槍");
		ParamEditor::RegisterColor("光らせるマスの色", &hintColor_);
		ParamEditor::RegisterValue("槍の大きさ", &spearSize_, 0.01f, 0.01f, 5.0f);
		ParamEditor::RegisterColor("槍の色", &spearColor_);
		ParamEditor::RegisterColor("撃つ前の点滅の色", &spearBlinkColor_);
		ParamEditor::RegisterColor("跳ね返した槍の色", &spearReflectColor_);
		ParamEditor::EndGroup();

		ParamEditor::BeginGroup("突起");
		ParamEditor::RegisterValue("高さに対するてっぺんの割合", &spikeRoofRate_, 0.01f, 0.0f, 1.0f);
		ParamEditor::RegisterColor("予告の色", &spikeTellColor_);
		ParamEditor::RegisterColor("体の色", &spikeBodyColor_);
		ParamEditor::RegisterColor("てっぺんの色", &spikeRoofColor_);
		ParamEditor::EndGroup();
	}

	//中央の光るマスと槍の行列を確定する
	void BossView::UpdateCenterJump(const Boss& boss) {
		const CenterJump& centerJump = boss.GetCenterJump();
		const Vector2& tileSize = centerJump.GetTileSize();

		//光らせるマス
		const std::vector<Vector3>& hints = centerJump.GetHintCenters();
		hintTellCount_ = static_cast<int32_t>(hints.size());
		EnsureTells(hintTells_, hints.size(), hintColor_);
		for (size_t i = 0; i < hints.size(); ++i) {
			Model& tell = *hintTells_[i];
			tell.SetColor(hintColor_);
			tell.SetScale(CubeScale({ tileSize.x * rushTellScale_, rushTellHeight_, tileSize.y * rushTellScale_ }));
			tell.SetRotate({ 0.0f, 0.0f, 0.0f });
			tell.SetTranslate(hints[i] + Vector3{ 0.0f, rushTellY_, 0.0f });
			tell.TransferMatrix();
		}

		//槍。向きに合わせて縦と横に回す
		const std::vector<LockOnSpears::Spear>& spears = centerJump.GetSpears().GetSpears();
		spearCount_ = static_cast<int32_t>(spears.size());
		EnsureTells(spears_, spears.size(), spearColor_);
		const float radToDeg = 180.0f / std::numbers::pi_v<float>;
		for (size_t i = 0; i < spears.size(); ++i) {
			const LockOnSpears::Spear& spear = spears[i];
			Model& model = *spears_[i];
			//跳ね返したか、撃つ前の点滅かで色を変える
			Vector4 color = spearColor_;
			if (spear.isReflected) {
				color = spearReflectColor_;
			} else if (spear.isBlinking) {
				color = spearBlinkColor_;
			}
			model.SetColor(color);
			const Vector3& direction = spear.direction;
			const float yawDeg = std::atan2(direction.x, direction.z) * radToDeg;
			const float pitchDeg = -std::asin(std::clamp(direction.y, -1.0f, 1.0f)) * radToDeg;
			model.SetScale(CubeScale(spearSize_));
			model.SetRotate({ pitchDeg, yawDeg, 0.0f });
			model.SetTranslate(spear.position);
			model.TransferMatrix();
		}
	}

	//突起の予告の板と突起の行列を確定する
	void BossView::UpdateSpike(const Boss& boss) {
		const Spike& spike = boss.GetSpike();
		const Vector2& tileSize = spike.GetTileSize();
		const std::vector<Spike::Tower>& towers = spike.GetTowers();

		//予告の板
		spikeTellCount_ = spike.IsWarningVisible() ? static_cast<int32_t>(towers.size()) : 0;
		EnsureTells(spikeTells_, towers.size(), spikeTellColor_);
		for (size_t i = 0; i < towers.size(); ++i) {
			Model& tell = *spikeTells_[i];
			tell.SetColor(spikeTellColor_);
			tell.SetScale(CubeScale({ tileSize.x * rushTellScale_, rushTellHeight_, tileSize.y * rushTellScale_ }));
			tell.SetRotate({ 0.0f, 0.0f, 0.0f });
			tell.SetTranslate(towers[i].center + Vector3{ 0.0f, rushTellY_, 0.0f });
			tell.TransferMatrix();
		}

		//突起。出ている割合だけ床から上に伸ばす
		const float height = spike.GetHeight() * spike.GetRise();
		spikeCount_ = (height > 0.001f) ? static_cast<int32_t>(towers.size()) : 0;
		EnsureTells(spikeBodies_, towers.size(), spikeBodyColor_);
		EnsureTells(spikeRoofs_, towers.size(), spikeRoofColor_);
		const float width = spike.GetWidth();
		const float roofHeight = height * spikeRoofRate_;
		const float bodyHeight = height - roofHeight;
		for (size_t i = 0; i < towers.size(); ++i) {
			const Vector3& center = towers[i].center;
			Model& body = *spikeBodies_[i];
			body.SetColor(spikeBodyColor_);
			body.SetScale(CubeScale({ width, std::max(0.001f, bodyHeight), width }));
			body.SetRotate({ 0.0f, 0.0f, 0.0f });
			body.SetTranslate(center + Vector3{ 0.0f, bodyHeight * 0.5f, 0.0f });
			body.TransferMatrix();

			//てっぺんは体より少し太くする
			Model& roof = *spikeRoofs_[i];
			roof.SetColor(spikeRoofColor_);
			roof.SetScale(CubeScale({ width * 1.15f, std::max(0.001f, roofHeight), width * 1.15f }));
			roof.SetRotate({ 0.0f, 0.0f, 0.0f });
			roof.SetTranslate(center + Vector3{ 0.0f, bodyHeight + roofHeight * 0.5f, 0.0f });
			roof.TransferMatrix();
		}
	}

	//警告の板の数をcount個以上にする。足りない分だけ作る
	void BossView::EnsureTells(std::vector<std::unique_ptr<Model>>& tells, size_t count, const Vector4& color) {
		while (tells.size() < count) {
			std::unique_ptr<Model> tell = Model::Create(GameConfig::kCubeModel);
			tell->SetColor(color);
			tell->SetCastShadow(false);
			tells.push_back(std::move(tell));
		}
	}

	//ボスの位置と向きと攻撃に合わせて行列を確定する
	void BossView::Update(const Boss& boss)
	{
		//Y軸だけ回すボスの向き
		const Vector3 rotate = { 0.0f, boss.GetYawDeg(), 0.0f };

		UpdateBody(boss);

		//拳
		fist_->SetScale(CubeScale(kFistSize));
		fist_->SetRotate(rotate);
		fist_->SetTranslate(boss.ToWorld(boss.GetFistLocal()));
		fist_->TransferMatrix();

		//近接攻撃の予告
		const float meleeSize = boss.GetMeleeTellSize();
		meleeTell_->SetScale(CubeScale({ meleeSize, kMeleeTellHeight, meleeSize }));
		meleeTell_->SetRotate(rotate);
		meleeTell_->SetTranslate(boss.ToWorld({ 0.0f, kMeleeTellY, 0.0f }));
		meleeTell_->TransferMatrix();

		//パンチの予告
		const float punchRange = boss.GetPunchTellRange();
		punchTell_->SetScale(CubeScale({ boss.GetPunchTellWidth(), kPunchTellHeight, punchRange }));
		punchTell_->SetRotate(rotate);
		punchTell_->SetTranslate(boss.ToWorld({ 0.0f, kPunchTellY, punchRange * 0.5f }));
		punchTell_->TransferMatrix();


		//突進のルートと地面パンチの十字とスタンプの9マスとミサイルの行に警告の板を置く
		const Rush& rush = boss.GetRush();
		const GroundPunch& groundPunch = boss.GetGroundPunch();
		const Stamp& stamp = boss.GetStamp();
		const Missile& missile = boss.GetMissile();
		std::vector<Vector3> centers = rush.GetRouteCenters();
		const std::vector<Vector3>& punchCenters = groundPunch.GetWarningCenters();
		centers.insert(centers.end(), punchCenters.begin(), punchCenters.end());
		//スタンプは落ちる場所が決まったら色の違う板に出す
		const std::vector<Vector3>& stampCenters = stamp.GetWarningCenters();
		std::vector<Vector3> lockedCenters;
		if (stamp.IsLocked()) {
			lockedCenters = stampCenters;
		} else {
			centers.insert(centers.end(), stampCenters.begin(), stampCenters.end());
		}
		const std::vector<Vector3>& missileCenters = missile.GetWarningCenters();
		centers.insert(centers.end(), missileCenters.begin(), missileCenters.end());
		rushTellCount_ = static_cast<int32_t>(centers.size());
		lockedTellCount_ = static_cast<int32_t>(lockedCenters.size());

		//足りない分だけ板を作る
		while (rushTells_.size() < centers.size()) {
			std::unique_ptr<Model> tell = Model::Create(GameConfig::kCubeModel);
			tell->SetColor(GameConfig::kWarningColor);
			tell->SetCastShadow(false);
			rushTells_.push_back(std::move(tell));
		}

		//動いている攻撃のマスの大きさを使う
		Vector2 tileSize = rush.GetTileSize();
		if (!rush.IsActive()) {
			tileSize = groundPunch.GetTileSize();
		}
		if (stamp.IsActive()) {
			tileSize = stamp.GetTileSize();
		}
		if (missile.IsActive()) {
			tileSize = missile.GetTileSize();
		}
		for (size_t i = 0; i < centers.size(); ++i) {
			Model& tell = *rushTells_[i];
			tell.SetScale(CubeScale({ tileSize.x * rushTellScale_, rushTellHeight_, tileSize.y * rushTellScale_ }));
			tell.SetRotate({ 0.0f, 0.0f, 0.0f });
			tell.SetTranslate(centers[i] + Vector3{ 0.0f, rushTellY_, 0.0f });
			tell.TransferMatrix();
		}

		//スタンプの落ちる場所が決まったあとの警告の板
		EnsureTells(lockedTells_, lockedCenters.size(), lockedTellColor_);
		for (size_t i = 0; i < lockedCenters.size(); ++i) {
			Model& tell = *lockedTells_[i];
			//ParamEditorで変えた色をすぐ映す
			tell.SetColor(lockedTellColor_);
			tell.SetScale(CubeScale({ tileSize.x * rushTellScale_, rushTellHeight_, tileSize.y * rushTellScale_ }));
			tell.SetRotate({ 0.0f, 0.0f, 0.0f });
			tell.SetTranslate(lockedCenters[i] + Vector3{ 0.0f, rushTellY_, 0.0f });
			tell.TransferMatrix();
		}

		//飛んでいるミサイル
		const std::vector<Vector3>& missilePositions = missile.GetMissilePositions();
		missileCount_ = static_cast<int32_t>(missilePositions.size());
		EnsureTells(missiles_, missilePositions.size(), missileColor_);
		const float missileSize = std::min(tileSize.x, tileSize.y) * missileSize_;
		for (size_t i = 0; i < missilePositions.size(); ++i) {
			Model& model = *missiles_[i];
			model.SetColor(missileColor_);
			model.SetScale(CubeScale({ missileSize * 1.5f, missileSize, missileSize }));
			model.SetRotate({ 0.0f, 0.0f, 0.0f });
			model.SetTranslate(missilePositions[i]);
			model.TransferMatrix();
		}

		//中央へ跳んで槍と、突起
		UpdateCenterJump(boss);
		UpdateSpike(boss);
	}

	//体と拳と攻撃の予告を描く
	void BossView::Draw(const Boss& boss)
	{
		if (!boss.IsActive())
		{
			return;
		}
		//透けきったら何も描かない
		if (fade_ <= 0.0f)
		{
			return;
		}
		body_->Draw();
		if (boss.IsPunching())
		{
			fist_->Draw();
		}
		//透けている間は床の予告を出さない
		if (fade_ < 1.0f)
		{
			return;
		}
		if (boss.IsMeleeTellVisible())
		{
			meleeTell_->Draw();
		}
		if (boss.IsPunchTellVisible())
		{
			punchTell_->Draw();
		}
		//突進の警告
		for (int32_t i = 0; i < rushTellCount_; ++i) {
			rushTells_[static_cast<size_t>(i)]->Draw();
		}
		for (int32_t i = 0; i < lockedTellCount_; ++i) {
			lockedTells_[static_cast<size_t>(i)]->Draw();
		}
		//ミサイル
		for (int32_t i = 0; i < missileCount_; ++i) {
			missiles_[static_cast<size_t>(i)]->Draw();
		}
		//中央で光らせるマスと槍
		for (int32_t i = 0; i < hintTellCount_; ++i) {
			hintTells_[static_cast<size_t>(i)]->Draw();
		}
		for (int32_t i = 0; i < spearCount_; ++i) {
			spears_[static_cast<size_t>(i)]->Draw();
		}
		//突起の予告と突起
		for (int32_t i = 0; i < spikeTellCount_; ++i) {
			spikeTells_[static_cast<size_t>(i)]->Draw();
		}
		for (int32_t i = 0; i < spikeCount_; ++i) {
			spikeBodies_[static_cast<size_t>(i)]->Draw();
			spikeRoofs_[static_cast<size_t>(i)]->Draw();
		}
	}

	//体と拳をalphaの濃さに透かして、透けている間は影も落とさない
	void BossView::SetFade(float alpha)
	{
		fade_ = std::clamp(alpha, 0.0f, 1.0f);
		const bool isOpaque = fade_ >= 1.0f;
		for (size_t i = 0; i < bodyColors_.size(); ++i)
		{
			Vector4 color = bodyColors_[i];
			color.w *= fade_;
			BlendMode blend = bodyBlends_[i];
			if (!isOpaque)
			{
				blend = BlendMode::Normal;
			}
			body_->SetColor(color, static_cast<int32_t>(i));
			body_->SetBlendMode(blend, static_cast<int32_t>(i));
		}
		body_->SetCastShadow(isOpaque);

		Vector4 fistColor = GameConfig::kBossFistColor;
		fistColor.w *= fade_;
		fist_->SetColor(fistColor);
		BlendMode fistBlend = BlendMode::None;
		if (!isOpaque)
		{
			fistBlend = BlendMode::Normal;
		}
		fist_->SetBlendMode(fistBlend);
		fist_->SetCastShadow(isOpaque);
	}
}
