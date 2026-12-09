#include "BossView.h"
#include "../../Config/WarningConfig.h"
#include "Boss.h"
#include "../../Config/GameConfig.h"
#include "BossDetail.h"
#include "../../Config/BossClipConfig.h"
#include "../../Config/StageCastleConfig.h"
#include "../../Config/DirectionConfig.h"
#include "../../Config/TalkConfig.h"
#include "../Tsumiki/Tsumiki.h"
#include "../../../Engine/Core/Math/Quaternion.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

using namespace RyoEngine;
using namespace App::BossDetail;

namespace App
{

	namespace
	{
		constexpr std::array<const char*, 6> kSpikeBodyTexturePaths = {
			"Resources/ApplicationResources/Model/stageCastle/textures/mint.png",
			"Resources/ApplicationResources/Model/stageCastle/textures/blue.png",
			"Resources/ApplicationResources/Model/stageCastle/textures/green.png",
			"Resources/ApplicationResources/Model/stageCastle/textures/yellow.png",
			"Resources/ApplicationResources/Model/stageCastle/textures/purple.png",
			"Resources/ApplicationResources/Model/stageCastle/textures/pink.png",
		};
		constexpr char kSpikeRoofTexture[] = "Model/Tsumiki/red.png";
		constexpr char kSpikeBodyModel[] = "Model/Tsumiki/sikaku2.obj";
		constexpr char kSpikeRoofModel[] = "Model/Tsumiki/sankaku.obj";
		constexpr Vector3 kSpikeBodyModelSize = { 1.239450f, 3.002772f, 1.639820f };
		constexpr float kSpikeBodyModelBottom = -0.042249f;
		// sankaku.objはXが厚み、Zが三角形の幅。原点は底面より下にある
		constexpr Vector3 kSpikeRoofModelSize = { 0.961068f, 1.723748f, 3.514028f };
		constexpr float kSpikeRoofModelBottom = 0.696364f;
		constexpr float kSpikeRoofWidthRate = 1.15f;
		constexpr Vector4 kSpearTipColor = { 1.0f, 1.0f, 1.0f, 1.0f };
		constexpr Vector3 kSpearTipSize = { 0.34f, 0.60f, 0.82f }; //三角のモデルで、厚み・先端までの長さ・幅
		constexpr float kSpearTipSpinSpeed = 540.0f; //1秒に回る度数
		constexpr float kSpearTipOverlap = 0.08f; //柄と先端の継ぎ目を少し重ねる長さ

		//プレイヤーの体の前に、突起の体かてっぺんがあるか
		bool CoversPlayer(const Vector3& center, const Vector3& bodySize, const Vector3& roofSize,
			float roofYaw, const std::array<Ray, 9>& rays)
		{
			const Vector3 bodyHalfWidth = { bodySize.x * 0.5f, 0.0f, bodySize.z * 0.5f };
			const Vector3 roofBottom = center + Vector3{ 0.0f, bodySize.y, 0.0f };
			const AABB body = { center - bodyHalfWidth, roofBottom + bodyHalfWidth };
			const AABB roof = { { -roofSize.x * 0.5f, 0.0f, -roofSize.z * 0.5f }, { roofSize.x * 0.5f, roofSize.y, roofSize.z * 0.5f } };
			const Matrix4x4 toRoof = MakeRotateMatrix({ 0.0f, -roofYaw, 0.0f });
			return std::any_of(rays.begin(), rays.end(), [&](const Ray& ray) {
				const Ray roofRay = { TransformVector3(ray.origin - roofBottom, toRoof), TransformVector3(ray.diff, toRoof) };
				return IsCollision(body, ray) || IsCollision(roof, roofRay);
			});
		}

		//予告の残りが短いほど1に近づく、打つ直前の近さ。予告が終わったら1
		float Urgency(const AttackBase& attack) {
			if (!attack.IsAnnouncing()) {
				return 1.0f;
			}
			return 1.0f - std::clamp(attack.GetAnnouncementRemaining() / WarningConfig::kRippleRampTime, 0.0f, 1.0f);
		}

		//pointを中心にhalfSizeの広さのものが、ボスの体をかこむ箱に入っているか
		bool TouchesBoss(const Vector3& point, float halfSize, const Vector3& bossFeet) {
			const auto& bossBody = TalkConfig::kBossBody;
			const float reach = bossBody.halfWidth + halfSize;
			return std::abs(point.x - bossFeet.x) < reach && std::abs(point.z - bossFeet.z) < reach &&
				point.y > bossFeet.y - halfSize && point.y < bossFeet.y + bossBody.height + halfSize;
		}

		//ボスか、マップの柵やお城の壁に当たっている間だけ、ミサイルや槍を手前の壁と同じ濃さにする
		void SeeThroughOnBoss(Model& model, Vector4 color, bool isTouching) {
			BlendMode blendMode = BlendMode::None;
			if (isTouching) {
				color.w *= StageCastleConfig::kNearAlpha;
				blendMode = BlendMode::Normal;
			}
			model.SetColor(color);
			model.SetBlendMode(blendMode);
		}
	}

	//パーツのボスを作って待機の立ち姿にする
	void BossView::Initialize()
	{
		rig_.Initialize();
		motion_.Reset();
		shotTrail_.Initialize();
		spikeBodyTextures_.clear();
		for (const char* path : kSpikeBodyTexturePaths) {
			spikeBodyTextures_.push_back(TextureManager::Load(path));
		}
		if constexpr (BossClipConfig::kEnabled)
		{
			clipBody_.Initialize();
			clipMotion_.Reset();
		}
	}

	//動きに合わせた姿勢と足元に、ひるんだときのつぶれを足してパーツのボスの行列を確定する
	void BossView::UpdateBody(const Boss& boss)
	{
		//ひるんだときと形態が変わるときのつぶれを足し、形態が変わるときの震えで足元をずらす
		const float flinch = GameConfig::kBossFlinchSquash * boss.GetFlinch() + formLook_.squash;
		//スタンプや槍や待機の間はプレイヤーの方へくるっと回した向きで描く
		facing_.Update(boss, GetDeltaTime(), fade_ <= 0.0f);
		const float yawDeg = facing_.GetYawDeg();
		//glbのボスを使うときは、ボスの動きに合わせたアニメーションの姿勢にする
		if constexpr (BossClipConfig::kEnabled)
		{
			clipMotion_.Update(boss, GetDeltaTime());
			clipBody_.Apply(clipMotion_.GetClip(), clipMotion_.GetClipTime(), clipMotion_.GetCycle(), clipMotion_.GetFeet() + formLook_.offset, yawDeg, clipMotion_.GetSquash() + flinch);
		}
		else
		{
			motion_.Update(boss, GetDeltaTime());
			rig_.Apply(motion_.GetPose(), motion_.GetFeet() + formLook_.offset, yawDeg, motion_.GetSquash() + flinch);
		}
	}

	//調整する値をParamEditorに登録する
	void BossView::RegisterParams() {
		ParamEditor::BeginGroup("警告の板");
		ParamEditor::RegisterValue("床からの高さ", &rushTellY_, 0.005f, 0.0f, 2.0f);
		ParamEditor::RegisterValue("板の厚さ", &rushTellHeight_, 0.005f, 0.001f, 1.0f);
		ParamEditor::RegisterValue("1マスに対する大きさ", &rushTellScale_, 0.01f, 0.1f, 1.0f);
		ParamEditor::RegisterColor("スタンプの直前予告の色", &lockedTellColor_);
		ParamEditor::RegisterValue("突進のためが残り何秒で点滅させるか", &rushFinalWarningTime_, 0.01f, 0.0f, 10.0f);
		ParamEditor::EndGroup();
		warningMarks_.RegisterParams();

		ParamEditor::BeginGroup("ミサイル");
		ParamEditor::RegisterValue("1マスに対する大きさ", &missileSize_, 0.01f, 0.05f, 2.0f);
		ParamEditor::RegisterColor("色", &missileColor_);
		ParamEditor::EndGroup();

		ParamEditor::BeginGroup("中央へ跳んで槍");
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

		//槍。中央へ跳んで槍と一斉射撃の槍をまとめて描く
		std::vector<LockOnSpears::Spear> spears = centerJump.GetSpears().GetSpears();
		for (const LockOnSpears::Spear& spear : boss.GetSpearVolley().GetSpears().GetSpears()) {
			spears.push_back(spear);
		}
		//向きに合わせて縦と横に回す
		spearCount_ = static_cast<int32_t>(spears.size());
		EnsureTells(spears_, spears.size(), spearColor_);
		EnsureTells(spearTips_, spears.size(), kSpearTipColor, kSpikeRoofTexture, kSpikeRoofModel);
		spearTipRoll_ = std::fmod(spearTipRoll_ + kSpearTipSpinSpeed * GetScaleTime(), 360.0f);
		//三角の上向きの頂点を槍の前に向けて、槍の軸を中心に回す
		const Quaternion tipSpin = MakeRotateAxisAngleQuaternion({ 0.0f, 0.0f, 1.0f }, spearTipRoll_) *
			MakeRotateAxisAngleQuaternion({ 1.0f, 0.0f, 0.0f }, 90.0f);
		const Vector3 tipScale = { kSpearTipSize.x / kSpikeRoofModelSize.x, kSpearTipSize.y / kSpikeRoofModelSize.y, kSpearTipSize.z / kSpikeRoofModelSize.z };
		const float tipOrigin = spearSize_.z * 0.5f - kSpearTipOverlap - kSpikeRoofModelBottom * tipScale.y;
		spearBaseColors_.resize(spears.size());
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
			spearBaseColors_[i] = color;
			//撃って飛んでいる槍だけ、後ろに光の尾を引く
			if (spear.isFired) {
				shotTrail_.Emit(spear.position);
			}
			const bool touchesBoss = TouchesBoss(spear.position, spearSize_.z * 0.5f, boss.GetPosition()) ||
				TouchesFence(spear.position, spearSize_.z * 0.5f);
			SeeThroughOnBoss(model, color, touchesBoss);
			const Vector3& direction = spear.direction;
			const float yawDeg = std::atan2(direction.x, direction.z) * radToDeg;
			const float pitchDeg = -std::asin(std::clamp(direction.y, -1.0f, 1.0f)) * radToDeg;
			Tsumiki::Place(model, spear.position, spearSize_, { pitchDeg, yawDeg, 0.0f });
			model.TransferMatrix();
			Model& tip = *spearTips_[i];
			tip.SetScale(tipScale);
			tip.SetRotate(QuaternionToEuler(MakeQuaternionFromEuler({ pitchDeg, yawDeg, 0.0f }) * tipSpin));
			tip.SetTranslate(spear.position + direction * tipOrigin);
			SeeThroughOnBoss(tip, kSpearTipColor, touchesBoss);
			tip.TransferMatrix();
			//撃つ前の点滅の間は、槍の上にビックリマークを点滅させる
			if (spear.isBlinking && !spear.isReflected) {
				warningMarks_.AddAt(spear.position, true);
			}
		}
	}

	//突起の予告の板と突起の行列を確定する
	void BossView::UpdateSpike(const Boss& boss, const Vector3& playerFeet, const Vector3& viewForward) {
		const Spike& spike = boss.GetFloorSpikes();
		const Vector2& tileSize = spike.GetTileSize();
		const std::vector<Spike::Tower>& towers = spike.GetTowers();
		const bool canFade = spike.IsPerimeter() && !towers.empty();
		std::array<Ray, 9> playerRays{};
		if (canFade) {
			//平行投影なので、プレイヤーの脚・体・頭からカメラ側へ平行な線を伸ばす
			const Vector3 right = Normalize(Vector3{ viewForward.z, 0.0f, -viewForward.x });
			const Vector3 towardCamera = viewForward * -1.0f;
			const auto& playerBody = TalkConfig::kPlayerBody;
			size_t rayIndex = 0;
			for (const float heightRate : { 0.2f, 0.5f, 0.85f }) {
				const Vector3 atHeight = playerFeet + Vector3{ 0.0f, playerBody.height * heightRate, 0.0f };
				for (const float sideRate : { -0.75f, 0.0f, 0.75f }) {
					playerRays[rayIndex++] = { atHeight + right * (playerBody.halfWidth * sideRate), towardCamera };
				}
			}
		}
		if (towers.empty()) {
			spikeAlphas_.clear();
		}
		//プレイヤーがやられたら、突起をすっと床へひっこめる
		if (isSpikeSinking_) {
			spikeSink_ = std::min(spikeSink_ + GetDeltaTime() / DirectionConfig::kSpikeSinkTime, 1.0f);
		} else {
			spikeSink_ = 0.0f;
		}
		const float standRate = (1.0f - spikeSink_) * (1.0f - spikeSink_);
		const Vector3 bossPosition = boss.GetPosition();
		const float fadeStep = std::min(StageCastleConfig::kNearFadeSpeed * GetDeltaTime(), 1.0f);
		//外周の突起の輪のまん中。手前と右の辺かどうかを、まん中からどちらの辺にあるかで見分ける
		Vector3 ringCenter{};
		if (canFade) {
			for (const Spike::Tower& tower : towers) {
				ringCenter = ringCenter + tower.center;
			}
			ringCenter = ringCenter * (1.0f / static_cast<float>(towers.size()));
		}
		const Vector3 towardCameraFlat = Normalize(Vector3{ -viewForward.x, 0.0f, -viewForward.z });

		//予告。出す突起のマスだけを警告の範囲にする。ひっこめている間は出さない
		if (!isSpikeSinking_) {
			std::vector<Vector3> tellCenters;
			for (const Spike::Tower& tower : towers) {
				if (tower.isWarningVisible) {
					tellCenters.push_back(tower.center);
				}
			}
			float spikeUrgency = Urgency(spike);
			if (spike.IsFinalWarning()) {
				spikeUrgency = 1.0f;
			}
			warnings_.Add(tellCenters, tileSize, rushTellY_, spikeTellColor_, {}, false, spikeUrgency);
			//出る直前はビックリマークを点滅させる
			warningMarks_.Add(tellCenters, tileSize, spike.IsFinalWarning());
		}

		//突起。突起ごとに出ている割合だけ床から上に伸ばす
		spikeCount_ = 0;
		EnsureTells(spikeBodies_, towers.size(), spikeBodyColor_, nullptr, kSpikeBodyModel);
		EnsureTells(spikeRoofs_, towers.size(), spikeRoofColor_, kSpikeRoofTexture, kSpikeRoofModel);
		const float width = spike.GetWidth();
		const float bodyWidthScale = width / kSpikeBodyModelSize.z;
		const float roofWidth = width * kSpikeRoofWidthRate;
		const float roofThickness = roofWidth * kSpikeRoofModelSize.x / kSpikeRoofModelSize.z;
		const float cameraYaw = std::atan2(viewForward.x, viewForward.z);
		for (const Spike::Tower& tower : towers) {
			const float height = spike.GetHeight() * tower.rise * standRate;
			if (height <= 0.001f) {
				continue;
			}
			const float roofHeight = height * spikeRoofRate_;
			const float bodyHeight = std::max(0.001f, height - roofHeight);
			const Vector3& center = tower.center;
			const Vector3 bodySize = { kSpikeBodyModelSize.x * bodyWidthScale, bodyHeight, width };
			const Vector3 roofSize = { roofThickness, std::max(0.001f, roofHeight), roofWidth };
			// 三角形の面をカメラ側へ向け、一部はマスごとに90度ずらす
			const bool isSideways = (tower.cell.x * 3 + tower.cell.z * 7) % 11 == 0;
			const float roofYaw = cameraYaw + (isSideways ? std::numbers::pi_v<float> : std::numbers::pi_v<float> * 0.5f);
			//ボスの真下に出た突起は、ボスが埋まって見えないように薄くする
			float goal = 1.0f;
			if (std::abs(center.x - bossPosition.x) < tileSize.x * 0.5f && std::abs(center.z - bossPosition.z) < tileSize.y * 0.5f) {
				goal = StageCastleConfig::kNearAlpha;
			}
			//出たばかりの突起は、最初から目指す濃さにして、ボスの真下でも一瞬濃く見えないようにする
			auto fade = spikeAlphas_.try_emplace({ tower.cell.x, tower.cell.z }, goal).first;
			if (canFade) {
				//手前と右の辺の突起は、床と手前の列が見えるように手前の壁と同じくいつも薄くする
				const Vector3 offset = center - ringCenter;
				Vector3 edgeNormal = { 0.0f, 0.0f, 1.0f };
				if (offset.z < 0.0f) {
					edgeNormal.z = -1.0f;
				}
				if (std::abs(offset.x) > std::abs(offset.z)) {
					edgeNormal = { 1.0f, 0.0f, 0.0f };
					if (offset.x < 0.0f) {
						edgeNormal.x = -1.0f;
					}
				}
				const bool isNearEdge = Dot(edgeNormal, towardCameraFlat) > 0.1f;
				if (isNearEdge || CoversPlayer(center, bodySize, roofSize, roofYaw, playerRays)) {
					goal = StageCastleConfig::kNearAlpha;
				}
			}
			fade->second += (goal - fade->second) * fadeStep;
			const float alpha = fade->second;
			const BlendMode blendMode = alpha < 0.999f ? BlendMode::Normal : BlendMode::None;
			const size_t i = static_cast<size_t>(spikeCount_);
			++spikeCount_;
			Model& body = *spikeBodies_[i];
			body.SetTex(spikeBodyTextures_[tower.colorRoll % spikeBodyTextures_.size()]);
			Vector4 bodyColor = spikeBodyColor_;
			bodyColor.w *= alpha;
			body.SetColor(bodyColor);
			body.SetBlendMode(blendMode);
			const float bodyHeightScale = bodyHeight / kSpikeBodyModelSize.y;
			body.SetScale({ bodyWidthScale, bodyHeightScale, bodyWidthScale });
			body.SetTranslate(center - Vector3{ 0.0f, kSpikeBodyModelBottom * bodyHeightScale, 0.0f });
			body.TransferMatrix();

			//三角形の底を体の上に合わせる
			Model& roof = *spikeRoofs_[i];
			Vector4 roofColor = spikeRoofColor_;
			roofColor.w *= alpha;
			roof.SetColor(roofColor);
			roof.SetBlendMode(blendMode);
			const Vector3 roofScale = { roofSize.x / kSpikeRoofModelSize.x, roofSize.y / kSpikeRoofModelSize.y, roofSize.z / kSpikeRoofModelSize.z };
			roof.SetScale(roofScale);
			roof.SetRotateY(roofYaw * 180.0f / std::numbers::pi_v<float>);
			roof.SetTranslate(center + Vector3{ 0.0f, bodyHeight - kSpikeRoofModelBottom * roofScale.y, 0.0f });
			roof.TransferMatrix();
		}
	}

	//やられ演出の間は、突起をひっこめ、ひっこむのと同じ速さでミサイルと槍をうすくして消す
	void BossView::UpdateSpikeSink(const Boss& boss, const Vector3& playerFeet, const Vector3& viewForward) {
		UpdateSpike(boss, playerFeet, viewForward);
		const float alpha = 1.0f - spikeSink_;
		for (int32_t i = 0; i < missileCount_; ++i) {
			Model& model = *missiles_[static_cast<size_t>(i)];
			Vector4 color = missileColor_;
			color.w *= alpha;
			model.SetColor(color);
			model.SetBlendMode(BlendMode::Normal);
		}
		for (int32_t i = 0; i < spearCount_; ++i) {
			Model& model = *spears_[static_cast<size_t>(i)];
			Vector4 color = spearBaseColors_[static_cast<size_t>(i)];
			color.w *= alpha;
			model.SetColor(color);
			model.SetBlendMode(BlendMode::Normal);
			Model& tip = *spearTips_[static_cast<size_t>(i)];
			tip.SetColor({ kSpearTipColor.x, kSpearTipColor.y, kSpearTipColor.z, alpha });
			tip.SetBlendMode(BlendMode::Normal);
		}
	}

	//警告の板の数をcount個以上にする。足りない分だけ作る
	void BossView::EnsureTells(std::vector<std::unique_ptr<Model>>& tells, size_t count, const Vector4& color,
		const char* texturePath, const char* modelPath) {
		while (tells.size() < count) {
			std::unique_ptr<Model> tell = modelPath != nullptr ? Model::Create(modelPath) : Tsumiki::Create();
			if (texturePath != nullptr) {
				tell->SetTex(texturePath);
			}
			tell->SetColor(color);
			tell->SetCastShadow(false);
			tells.push_back(std::move(tell));
		}
	}

	//ボスの位置と向きと攻撃に合わせて行列を確定する
	void BossView::Update(const Boss& boss, const Vector3& playerFeet, const Vector3& viewForward)
	{
		UpdateBody(boss);

		//突進のルートと地面パンチの十字とスタンプの9マスとミサイルの行を、攻撃ごとにまとめた警告の範囲にする
		const Rush& rush = boss.GetRush();
		const GroundPunch& groundPunch = boss.GetGroundPunch();
		const Stamp& stamp = boss.GetStamp();
		const Missile& missile = boss.GetMissile();
		warnings_.Begin();
		warnings_.Add(rush.GetRouteCenters(), rush.GetTileSize(), rushTellY_, WarningConfig::kColor, rush.GetForward());
		warnings_.Add(groundPunch.GetWarningCenters(), groundPunch.GetTileSize(), rushTellY_, WarningConfig::kColor, {}, false, Urgency(groundPunch));
		//スタンプは落ちる場所が決まったら濃い色にして、速く脈打たせる
		Vector4 stampColor = WarningConfig::kColor;
		if (stamp.IsLocked()) {
			stampColor = WarningConfig::kLockedColor;
		}
		warnings_.Add(stamp.GetWarningCenters(), stamp.GetTileSize(), rushTellY_, stampColor, {}, stamp.IsLocked());
		warnings_.Add(missile.GetWarningCenters(), missile.GetTileSize(), rushTellY_, WarningConfig::kColor, {}, false, Urgency(missile));

		//警告のマスごとにビックリマークを床に重ねる。直前の警告のときは点滅させる
		warningMarks_.Begin(GetDeltaTime());
		//突進はためが残り少ないときと、突っ込んでいる間
		const bool isRushFinal = (rush.IsAnnouncing() && rush.GetAnnouncementRemaining() <= rushFinalWarningTime_) || (rush.IsActive() && !rush.IsAnnouncing());
		warningMarks_.Add(rush.GetRouteCenters(), rush.GetTileSize(), isRushFinal);
		warningMarks_.Add(groundPunch.GetWarningCenters(), groundPunch.GetTileSize(), false);
		//スタンプは落ちる場所が決まったあと
		warningMarks_.Add(stamp.GetWarningCenters(), stamp.GetTileSize(), stamp.IsLocked());
		warningMarks_.Add(missile.GetWarningCenters(), missile.GetTileSize(), false);

		//ミサイルの大きさに使うマスの大きさ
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

		//飛んでいるミサイルと槍の光の尾を進めて、このあとミサイルと槍の所に新しい粒を置く
		shotTrail_.Advance(GetScaleTime());

		//飛んでいるミサイル
		const std::vector<Vector3>& missilePositions = missile.GetMissilePositions();
		missileCount_ = static_cast<int32_t>(missilePositions.size());
		EnsureTells(missiles_, missilePositions.size(), missileColor_);
		const float missileSize = std::min(tileSize.x, tileSize.y) * missileSize_;
		for (size_t i = 0; i < missilePositions.size(); ++i) {
			Model& model = *missiles_[i];
			const bool touches = TouchesBoss(missilePositions[i], missileSize * 0.75f, boss.GetPosition()) ||
				TouchesFence(missilePositions[i], missileSize * 0.75f);
			SeeThroughOnBoss(model, missileColor_, touches);
			shotTrail_.Emit(missilePositions[i]);
			Tsumiki::Place(model, missilePositions[i], { missileSize * 1.5f, missileSize, missileSize }, { 0.0f, 0.0f, 0.0f });
			model.TransferMatrix();
		}

		//中央へ跳んで槍と、突起
		UpdateCenterJump(boss);
		UpdateSpike(boss, playerFeet, viewForward);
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
		if constexpr (BossClipConfig::kEnabled)
		{
			clipBody_.Draw();
		}
		else
		{
			rig_.Draw();
		}
		//透けている間は床の予告を出さない
		if (fade_ < 1.0f)
		{
			return;
		}
		//攻撃の警告の範囲と、その上のビックリマーク。プレイヤーがやられたら出さない
		if (!isSpikeSinking_) {
			warnings_.Draw();
			warningMarks_.Draw();
		}
		//ミサイル
		for (int32_t i = 0; i < missileCount_; ++i) {
			missiles_[static_cast<size_t>(i)]->Draw();
		}
		//中央で光らせるマスと槍
		for (int32_t i = 0; i < spearCount_; ++i) {
			spears_[static_cast<size_t>(i)]->Draw();
			spearTips_[static_cast<size_t>(i)]->Draw();
		}
		//ミサイルと槍の光の尾。プレイヤーがやられたら出さない
		if (!isSpikeSinking_) {
			shotTrail_.Draw();
		}
		//突起
		for (int32_t i = 0; i < spikeCount_; ++i) {
			spikeBodies_[static_cast<size_t>(i)]->Draw();
			spikeRoofs_[static_cast<size_t>(i)]->Draw();
		}
	}

	//体をalphaの濃さに透かして、透けている間は影も落とさない
	void BossView::SetFade(float alpha)
	{
		fade_ = std::clamp(alpha, 0.0f, 1.0f);
		rig_.SetFade(fade_);
		if constexpr (BossClipConfig::kEnabled)
		{
			clipBody_.SetFade(fade_);
		}
	}

	//怒りの強さをパーツに渡す
	void BossView::SetAnger(float level, float puff)
	{
		rig_.SetAnger(level, puff);
		if constexpr (BossClipConfig::kEnabled)
		{
			clipBody_.SetAnger(level, puff);
		}
	}

	//形態が変わる演出の見た目を覚えて、白さとふちの光をパーツとglbのボスに渡す
	void BossView::SetFormLook(const BossFormLook& look)
	{
		formLook_ = look;
		rig_.SetGlow(look.flash, look.rim, look.rimColor);
		if constexpr (BossClipConfig::kEnabled)
		{
			clipBody_.SetGlow(look.flash, look.rim, look.rimColor);
		}
	}

	//つやつやのコーティングの値をパーツとglbのボスに渡す
	void BossView::SetCoat(float packed)
	{
		rig_.SetCoat(packed);
		if constexpr (BossClipConfig::kEnabled)
		{
			clipBody_.SetCoat(packed);
		}
	}
}
