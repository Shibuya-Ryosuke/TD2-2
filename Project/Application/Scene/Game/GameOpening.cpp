#include "GameOpening.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/EntranceConfig.h"
#include "../../Config/OpeningConfig.h"
#include "../../Config/TalkConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Direction/Transition/TransitionCamera.h"
#include "../../Input/GameInput.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Floor/Floor.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//0から1を、はじめと終わりがゆっくりになるように変える
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}
	}

	//ボスの登場と遠近法のカメラと白い光とスキップの案内とボスの名前を用意する
	void GameOpening::Initialize()
	{
		entrance_.Initialize();
		playerTalk_.Initialize(TalkConfig::kPlayerStyle);
		bossTalk_.Initialize(TalkConfig::kBossStyle);
		nameCard_.Initialize();
		cover_.Initialize(0.0f);
		skipGuide_.Initialize();
		perspectiveIndex_ = CameraManager::CreateCamera<TransitionCamera>("Entrance");
		perspective_ = CameraManager::GetCamera<TransitionCamera>(perspectiveIndex_);
		perspective_->SetFovY(OpeningConfig::kFovY);
		isPerspective_ = false;
		isRoarStarted_ = false;
		stage_ = Stage::None;
	}

	//プレイヤーがlandingにいなければぴょんとどかしてから、ボスの胴体を降らせる
	void GameOpening::Begin(const Player& player, const Vector3& landing, const Vector3& bossFeet, float yawDeg)
	{
		from_ = player.GetPosition();
		landing_ = landing;
		bossFeet_ = bossFeet;
		yawDeg_ = yawDeg;
		floorHeight_ = landing.y;
		focus_ = { 0.0f, 0.0f, 0.0f };
		zoom_ = 0.0f;
		cover_.Initialize(0.0f);
		SetStage(Stage::Clear);
	}

	//ボスの方を向いて、胴体を降らせ始める
	void GameOpening::BeginEntrance(Player& player)
	{
		player.Place(landing_);
		player.SetFacingDirection(bossFeet_ - landing_);
		entrance_.Begin(bossFeet_, yawDeg_);
		SetStage(Stage::Entrance);
	}

	//場面を変える
	void GameOpening::SetStage(Stage stage)
	{
		stage_ = stage;
		timer_ = 0.0f;
	}

	//遠近法のカメラで映している間はそのカメラ
	const Camera* GameOpening::GetPerspective() const
	{
		if (isPerspective_)
		{
			return perspective_;
		}
		return nullptr;
	}

	//今のいつものカメラの番号を覚えて遠近法のカメラに切り替え、最初の映し方にすぐ合わせる
	void GameOpening::BeginPerspective()
	{
		stageIndex_ = CameraManager::GetActiveIndex();
		CameraManager::SetActive(perspectiveIndex_);
		isPerspective_ = true;
	}

	//登場しきって立ち、ボスの方を向いて、いつものカメラに戻し、ボスのセリフを読み始める
	void GameOpening::Finish(Player& player, StageCamera& camera)
	{
		entrance_.Skip();
		nameCard_.HideNow();
		player.Place(landing_);
		player.SetPose(PlayerPose::Kind::Normal);
		player.SetFacingDirection(bossFeet_ - landing_);
		if (isPerspective_)
		{
			CameraManager::SetActive(stageIndex_);
			isPerspective_ = false;
		}
		camera.SetFloorHeight(floorHeight_);
		camera.ResetShot();
		talkBackTimer_ = -1.0f;
		skipGuide_.Hide();
		bossTalk_.Begin(0, TalkConfig::kBossLines.size());
		entrance_.BeginTalk();
		SetStage(Stage::BossTalk);
	}

	//今の場面で遠近法のカメラを置く所と見る所。威嚇はボスの正面の足元から見上げてゆっくり寄り、指さしたらぐっと寄る
	//プレイヤーは斜め前の少し低い所から上半身を映し、構えたら少し寄る
	void GameOpening::MakeShot(const Player& player, Vector3& eye, Vector3& target) const
	{
		using namespace OpeningConfig;
		Vector3 forward = landing_ - bossFeet_;
		forward.y = 0.0f;
		forward = Normalize(forward);
		const Vector3 side = { forward.z, 0.0f, -forward.x };
		const Vector3 up = { 0.0f, 1.0f, 0.0f };
		if (stage_ == Stage::Player || stage_ == Stage::Flash)
		{
			const Vector3 feet = player.GetPosition();
			const float push = Smooth((timer_ - kBreatheTime) / kPlayerShotPushTime) * kPlayerShotPush;
			eye = feet - forward * (kPlayerShotFront - push) + side * kPlayerShotSide + up * kPlayerShotHeight;
			target = feet + up * kPlayerShotLook;
			return;
		}
		const float threatTime = EntranceConfig::kRoarTime + EntranceConfig::kStompTime + EntranceConfig::kPointTime;
		const float pointStart = EntranceConfig::kRoarTime + EntranceConfig::kStompTime;
		const float push = Smooth(timer_ / threatTime) * kBossShotPush + Smooth((timer_ - pointStart) / kPointPushTime) * kPointPush;
		eye = bossFeet_ + forward * (kBossShotDistance - push) + side * kBossShotSide + up * kBossShotHeight;
		target = bossFeet_ + up * kBossShotTarget;
	}

	//遠近法のカメラを目当てへなめらかに寄せて、画面の揺れを足して見る所を向く
	void GameOpening::ApplyPerspective(float deltaTime, const Player& player, const GameDirection& direction)
	{
		Vector3 eye{};
		Vector3 target{};
		MakeShot(player, eye, target);
		const float rate = 1.0f - std::exp(-OpeningConfig::kShotSpeed * deltaTime);
		eye_ = eye_ + (eye - eye_) * rate;
		target_ = target_ + (target - target_) * rate;
		const Vector3 shaken = eye_ + direction.GetShakeOffset();
		const Vector3 to = target_ - shaken;
		const float flat = std::sqrt(to.x * to.x + to.z * to.z);
		perspective_->SetTranslate(shaken);
		perspective_->SetRotate({ std::atan2(-to.y, flat), std::atan2(to.x, to.z), 0.0f });
		perspective_->Update();
	}

	//どく、ボスの登場と威嚇、プレイヤーが構える、白く光っていつものカメラに切り替えるの順に進め、Aで飛ばせる
	bool GameOpening::Update(float deltaTime, Floor& floor, Player& player, StageCamera& camera, GameDirection& direction)
	{
		using namespace OpeningConfig;
		if (stage_ == Stage::None)
		{
			return true;
		}
		timer_ += deltaTime;
		cover_.Update(deltaTime);
		nameCard_.Update(deltaTime);
		if (stage_ == Stage::BossLook)
		{
			floor.Tick(deltaTime);
			entrance_.Update(deltaTime, floor, direction);
			if (ApplyBossLook(camera))
			{
				playerTalk_.Begin(TalkConfig::kBattleLast, 1);
				SetStage(Stage::LastTalk);
			}
			return false;
		}
		//ボスとプレイヤーのセリフを読み終えたら終わる
		if (stage_ == Stage::BossTalk || stage_ == Stage::Talk || stage_ == Stage::LastTalk)
		{
			//話す人へ少しカメラを寄せ、ふきだしは2人の下に、2人にかからないように出す
			const TalkTarget playerTarget = { player.GetPosition(), TalkConfig::kPlayerBody };
			const TalkTarget bossTarget = { bossFeet_, TalkConfig::kBossTalkBody };
			playerTalk_.Follow(camera, playerTarget, &bossTarget, true, deltaTime);
			bossTalk_.Follow(camera, bossTarget, &playerTarget, true, deltaTime);
			if (talkBackTimer_ < 0.0f)
			{
				ApplyTalkShot(deltaTime, player, camera);
				if (!UpdateTalk(deltaTime, floor, direction))
				{
					return false;
				}
				if (stage_ == Stage::Talk)
				{
					SetStage(Stage::BossLook);
					return false;
				}
				talkBackTimer_ = 0.0f;
			}
			//しゃべり終えたら、寄せたカメラをいつもの映し方へなめらかに戻してから戦いを始める
			floor.Tick(deltaTime);
			entrance_.Update(deltaTime, floor, direction);
			if (!ApplyTalkBack(deltaTime, camera))
			{
				return false;
			}
			stage_ = Stage::None;
			return true;
		}
		const bool canSkip = stage_ != Stage::Flash;
		if (canSkip)
		{
			skipGuide_.Show();
		}
		skipGuide_.Update(deltaTime);
		if (canSkip && GameInput::IsEnterTriggered())
		{
			Finish(player, camera);
			return false;
		}
		floor.Tick(deltaTime);

		//ボスの降りる所にいたら、ぴょんと跳んでどく
		if (stage_ == Stage::Clear)
		{
			const Vector3 move = landing_ - from_;
			if (std::sqrt(move.x * move.x + move.z * move.z) < 0.01f)
			{
				BeginEntrance(player);
			}
			else
			{
				if (timer_ - deltaTime <= 0.0f)
				{
					player.SetFacingDirection(move);
					player.PlayHopAnimation();
				}
				const float hop = std::clamp(timer_ / kClearHopTime, 0.0f, 1.0f);
				player.SetPosition(from_ + move * hop + Vector3{ 0.0f, 4.0f * kClearHopHeight * hop * (1.0f - hop), 0.0f });
				if (hop >= 1.0f)
				{
					player.PlayLandingParticles();
					floor.Jiggle(floor.GetCellAt(landing_), kClearLandJiggle);
					BeginEntrance(player);
				}
			}
		}
		if (stage_ == Stage::Entrance)
		{
			const BossEntrance::Stage before = entrance_.GetStage();
			entrance_.Update(deltaTime, floor, direction);
			//合体しきって威嚇し始めたら、遠近法のカメラで肩ごしに見上げて名前をドン！と出す
			if (before != BossEntrance::Stage::Roar && entrance_.GetStage() == BossEntrance::Stage::Roar)
			{
				timer_ = 0.0f;
				isRoarStarted_ = true;
				nameCard_.Show();
				BeginPerspective();
				MakeShot(player, eye_, target_);
			}
			//威嚇し終わったら名前を消して、プレイヤーを映す所へ切り替え、じっと呼吸させる
			if (entrance_.GetStage() == BossEntrance::Stage::Done)
			{
				nameCard_.Hide();
				player.Place(landing_);
				player.SetFacingDirection(bossFeet_ - landing_);
				player.SetPose(PlayerPose::Kind::Breathe);
				SetStage(Stage::Player);
				MakeShot(player, eye_, target_);
			}
		}
		else if (stage_ == Stage::Player)
		{
			//呼吸し終わったら、ぴょこっと小さく跳ねてファイティングポーズで構える
			if (timer_ - deltaTime < kBreatheTime && timer_ >= kBreatheTime)
			{
				player.SetPose(PlayerPose::Kind::Fight);
			}
			const float hop = std::clamp((timer_ - kBreatheTime) / kFightHopTime, 0.0f, 1.0f);
			player.SetPosition(landing_ + Vector3{ 0.0f, 4.0f * kFightHopHeight * hop * (1.0f - hop), 0.0f });
			if (timer_ >= kBreatheTime + kFightTime)
			{
				SetStage(Stage::Flash);
			}
		}
		else if (stage_ == Stage::Flash)
		{
			//白くなりきったらいつものカメラに切り替え、白を晴らしきったら終わる
			if (timer_ < kFlashInTime)
			{
				cover_.SetAlpha(timer_ / kFlashInTime);
			}
			else
			{
				if (isPerspective_)
				{
					CameraManager::SetActive(stageIndex_);
					isPerspective_ = false;
					camera.SetFloorHeight(floorHeight_);
					camera.ResetShot();
					player.SetPose(PlayerPose::Kind::Normal);
				}
				cover_.SetAlpha(1.0f - (timer_ - kFlashInTime) / kFlashOutTime);
				if (timer_ >= kFlashInTime + kFlashOutTime)
				{
					Finish(player, camera);
					return false;
				}
			}
		}
		if (isPerspective_)
		{
			ApplyPerspective(deltaTime, player, direction);
		}
		else if (stage_ == Stage::Clear || stage_ == Stage::Entrance)
		{
			ApplyStageShot(deltaTime, player, camera);
		}
		return false;
	}

	//ボスがセリフに合わせて動きながらしゃべり、読み終えたらプレイヤーのセリフへ。プレイヤーも読み終えたらtrue
	bool GameOpening::UpdateTalk(float deltaTime, Floor& floor, GameDirection& direction)
	{
		floor.Tick(deltaTime);
		if (stage_ == Stage::BossTalk)
		{
			const bool isDone = bossTalk_.Update(deltaTime);
			entrance_.SetTalk(bossTalk_.GetLine(), bossTalk_.GetLineTime());
			entrance_.Update(deltaTime, floor, direction);
			if (isDone)
			{
				entrance_.EndTalk();
				playerTalk_.Begin(TalkConfig::kBattleFirst, TalkConfig::kBattleCount);
				SetStage(Stage::Talk);
			}
			return false;
		}
		entrance_.Update(deltaTime, floor, direction);
		return playerTalk_.Update(deltaTime);
	}

	//登場するボスを描く。登場が終わったらゲームのボスに任せる
	void GameOpening::Draw()
	{
		if (stage_ != Stage::None && stage_ != Stage::Clear)
		{
			entrance_.Draw();
		}
	}

	//登場の間だけ、ボスの名前と白い光とスキップの案内を描く。場面切り替えの積み木の間は、ふきだしと文字を積み木の上に出さない
	void GameOpening::DrawScreen(bool isUiShown)
	{
		if (isUiShown)
		{
			playerTalk_.Draw();
			bossTalk_.Draw();
		}
		if (!IsEntranceMovie())
		{
			return;
		}
		if (isUiShown)
		{
			nameCard_.Draw();
		}
		cover_.Draw();
		if (isUiShown)
		{
			skipGuide_.Draw();
		}
	}
}
