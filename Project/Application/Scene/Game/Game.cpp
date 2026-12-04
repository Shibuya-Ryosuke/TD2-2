#include "Game.h"
#include "../../Config/SoundConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include "../Clear/Clear.h"
#include "../GameOver/GameOver.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossConfig.h"
#include "../../Config/LayerConfig.h"
#include "../../Config/PlayerConfig.h"
#include "../../Input/GameInput.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Boss/Phase/BossPhaseTable.h"
#include "TimeLimitTable.h"
#include "../../Object/Player/Player.h"
#include "../../Stage/Light/SunLight.h"
#include "BossContact.h"
#include "GameHud.h"
#include "SpawnPlanner.h"
#include <algorithm>
#include <imgui.h>

using namespace RyoEngine;

namespace App
{
	//ヘッダーで前方宣言だけしているのでここで作って消す
	Game::Game() = default;
	Game::~Game() = default;

	void Game::Initialize()
	{
		//最初に作ったカメラが自動でアクティブになる
		const uint32_t cameraIndex = CameraManager::CreateCamera<StageCamera>("Stage");
		camera_ = CameraManager::GetCamera<StageCamera>(cameraIndex);

		//平行投影だと全部網目に消えてしまうのでNearFadeを切る
		nearFade_.Disable();
		//空の画像の色がそのまま出るようにゲーム中だけACESを切って、太陽の光をそろえる
		toneMap_.Apply();
		SunLight::Apply();

		//プレイヤーとボスを作る
		player_ = std::make_unique<Player>();
		player_->Initialize();
		boss_ = std::make_unique<Boss>();
		boss_->Initialize();
		bossFall_.Initialize(); //ボスが落ちる間だけ見せるパーツのボスを用意する
		opening_.Initialize(); //ゲームの始まりのボスの登場を用意する
		bossDefeat_.Initialize(); //ボスのやられ演出を用意する
		direction_.Initialize(camera_); //UpdateVisualsより先に画面の演出とお城のがれきを用意する
		sky_.Initialize(); //UpdateVisualsより先に背景の天球を用意する
		clouds_.Initialize(); //背景に浮かぶ雲を用意する
		steam_.Initialize(); //ボスの怒りの湯気を用意する
		gameUi_.Initialize(); //ハートとボスのHPゲージを読み込んで、調整をParamEditorに出す
		pauseMenu_.Initialize(); //ポーズの絵を読み込んで、調整をParamEditorに出す
		anger_.Reset();

		//タイトルから来たらチュートリアルから、リトライならボス戦の最初から
		health_.Reset();
		boss_->ResetHealth();
		Audio::PlayBGM(SoundConfig::kGameScene, SoundConfig::kBgmVolume);
		if (startMode_ == StartMode::Tutorial)
		{
			StartOpening();
		}
		else
		{
			floors_.Start(0);
			ResetFloor(true);
		}
		//次にこのシーンを開き直したらボス戦の最初から
		startMode_ = StartMode::Battle;
		//ボスが起きる所から始めるときはHP類を出さないので、フェードせずに今の場面に合わせておく
		UpdateUi(0.0f);
		gameUi_.FinishFade();
		UpdateVisuals();
		//前のシーンから画面を覆っていた積み木を落とす
		transition_.Initialize(camera_);
	}

	//シーンを出るとき
	void Game::Finalize()
	{
		Audio::StopBGM(SoundConfig::kGameScene);
		//ほかのシーンのために元に戻す
		defeatSequence_.RestoreTime();
		bossFall_.RestoreTime();
		nearFade_.Restore();
		toneMap_.Restore();
	}

	void Game::Update()
	{
#ifdef NRELEASE
		//試し用: 押すたびに一時停止と再開を切り替える
		ImGui::Begin("デバッグ用一時停止(Pキーでもできるよ)");
		if (ImGui::Button(isStoped_ ? "再開" : "一時停止")) {
			isStoped_ = !isStoped_;
			RyoEngine::SetTimeScale(isStoped_ ? 0.0f : 1.0f);
		}

		if (Input::TriggerKey(DIK_P)) {
			isStoped_ = !isStoped_;
			RyoEngine::SetTimeScale(isStoped_ ? 0.0f : 1.0f);
		}
		ImGui::End();
#endif
		//入力を読まなかったフレームは、操作方法のラベルを押していないことにする
		uiCommand_ = {};

		if (isGameOver_)
		{
			UpdateDefeat();
			return;
		}
		//ボスの形態エディタ。デバッグのときだけ出る
		BossPhaseTable::DrawEditor(boss_.get());
		//制限時間のエディタ。デバッグのときだけ出る
		TimeLimitTable::DrawEditor(floors_.GetLayer(), timeLeft_, timeLimit_);
		//ボスのやられ演出を試すエディタ。デバッグのときだけ出る
		DrawDefeatEditor();

		//場面切り替えの間は操作もゲームも止める
		if (transition_.Update())
		{
			UpdateVisuals();
			return;
		}
		//ポーズ中はメニューだけ動かして、閉じたフレームも決定のAで床を崩さないようにゲームを止める
		if (pauseMenu_.IsOpen())
		{
			UpdatePause();
			UpdateVisuals();
			return;
		}
		if (GameInput::IsPauseTriggered())
		{
			pauseMenu_.Open();
			Audio::SetBGMVolume(SoundConfig::kGameScene, SoundConfig::kPausedBgmVolume);
			UpdateVisuals();
			return;
		}
		UpdateGame(GetDeltaTime());
		UpdateVisuals();
		if (isGameOver_)
		{
			defeatSequence_.Begin(floors_.GetCurrent(), floors_.GetBelow(), *camera_, *player_, *boss_);
			sky_.Update(*camera_, 0.0f);
			clouds_.Update(*camera_, 0.0f);
			return;
		}
		//クリアはボスのやられを見せてから
		if (isCleared_ && bossDefeat_.Update(GetDeltaTime(), floors_, *player_, *camera_, direction_))
		{
			transition_.Start<Clear>();
		}
	}

	//場面ごとにゲームを1フレーム進める
	void Game::UpdateGame(float deltaTime)
	{
		if (isGameOver_ || isCleared_)
		{
			return;
		}

		//無敵のタイマーを進める
		health_.Update(deltaTime);
		player_->SetVisible(health_.IsVisible());

		//ゲームの始まりと穴に落ちた流れはそれぞれで動かす
		if (phase_ == GamePhase::Opening)
		{
			UpdateOpening(deltaTime);
			return;
		}
		if (phase_ == GamePhase::PlayerFall)
		{
			UpdatePlayerFall(deltaTime);
			return;
		}

		//詰んで島が揺れている間はプレイヤーもボスも動かさない
		if (phase_ == GamePhase::StuckShake)
		{
			UpdateStuckFall(deltaTime);
			return;
		}

		//ボスが落ちてプレイヤーが追いかける間はプレイヤーは動かせない
		if (BossFallFlow::IsLockedPhase(phase_))
		{
			UpdateBossFall(deltaTime);
			return;
		}

		//プレイヤーとボスは時間の速さをかけた時間で動かす。ボス停止で時間の速さを0にすると止まる
		const float scaledDeltaTime = GetScaleTime();

		//入力を読んで、向きの入力か進む方を向く
		const PlayerCommand command = GameInput::ReadCommand();
		uiCommand_ = command;
		action_.ApplyLook(command, *player_);

		//ボスと同時に正面の床を崩して移動する
		Floor& floor = floors_.GetCurrent();
		//ボスの突起が出ているマスへは跳べない
		player_->SetBlockedCells(boss_->GetSpike().GetBlockingCells());
		if (action_.Apply(command, *player_, floor, scaledDeltaTime))
		{
			FailFall();
			return;
		}
		//ハンマーで壊せたらボスが怒り、怒りの段階が上がったらお城のがれきが降る
		if (action_.WasBreakSucceeded())
		{
			anger_.AddBroken(1);
			direction_.OnFloorBroken(anger_.GetLevel());
		}
		//床を崩したらボスに知らせる。崩した直後は槍を跳ね返せる
		const Cell facing = player_->GetFacing();
		boss_->SetPlayerSwing(action_.WasBreakSucceeded(), { static_cast<float>(facing.x), 0.0f, static_cast<float>(facing.z) });

		//崩す予定のタイルの時間を進める
		const bool isFloorChanged = floor.Tick(deltaTime);
		const Cell bossCell = floor.GetCellAt(boss_->GetPosition());

		if (phase_ == GamePhase::Battle)
		{
			//時間切れになったら、その層の床を全部揺らして落とす
			if (UpdateTimeLimit(scaledDeltaTime))
			{
				BeginTimeUpFall();
				return;
			}
			//ボスの足元が崩れて逃げられなければ落ちる
			if (battle_.CheckBossFooting(floor, *boss_, GetTuning(), isFloorChanged, bossCell) == BossBattle::Event::BossFell)
			{
				BeginBossDrop();
				return;
			}
			HandleBattleEvent(battle_.Update(floor, *player_, *boss_, health_, GetTuning(), isFloorChanged, scaledDeltaTime));
		}
	}

	//戦闘中に起きたことに合わせて場面を変える
	void Game::HandleBattleEvent(BossBattle::Event event)
	{
		if (event == BossBattle::Event::BossFell)
		{
			BeginBossDrop();
		}
		else if (event == BossBattle::Event::Stuck)
		{
			BeginStuckFall();
		}
		else if (event == BossBattle::Event::PlayerDefeated)
		{
			Defeat();
		}
	}

	//見た目を確定する
	void Game::UpdateVisuals()
	{
		//層を降りる間は落ちる線を出し、揺れはカメラに渡す
		const bool isFalling = playerFall_.IsFalling() || bossFall_.IsPlayerFalling();
		direction_.Update(health_, isFalling, *player_, *boss_, floors_.GetCurrent());
		camera_->SetShakeOffset(direction_.GetShakeOffset());

		//戦闘中とチュートリアルで動かせる間だけ床に正面の1マスの予告を出す
		action_.UpdatePreview(floors_.GetCurrent(), *player_, phase_ == GamePhase::Battle || tutorial_.IsPlayable());
		floors_.UpdateVisuals();
		floors_.UpdateCastles(player_->GetPosition(), boss_->GetPosition(), GetDeltaTime());
		player_->UpdateVisuals();
		boss_->UpdateVisuals();
		//怒りの赤さを近づけ、戦っている間だけ頭の上に湯気を出して、普段のボスにも落ちていくパーツのボスにも渡す
		const bool isSteamVisible = phase_ == GamePhase::Battle || phase_ == GamePhase::StuckShake;
		steam_.Update(anger_.GetLevel(), anger_.ConsumeRise(), boss_->GetPosition(), isSteamVisible, GetDeltaTime());
		boss_->SetAnger(steam_.GetLevel(), steam_.GetPuff());
		bossFall_.SetAnger(steam_.GetLevel(), steam_.GetPuff());
		//ハートとボスのHPゲージと操作方法
		UpdateUi(GetDeltaTime());
		UpdateSky();
	}

	void Game::Draw()
	{
		//背景の天球、床とキャラと落ちている間のパーツのボスと積み木の順に描く
		DrawSky();
		direction_.DrawBackground();
		floors_.Draw();
		player_->Draw();
		boss_->Draw();
		if (!isGameOver_)
		{
			steam_.Draw();
		}
		bossFall_.Draw();
		bossDefeat_.Draw();
		opening_.Draw();
		//いちばん手前に場面切り替えの積み木と、雲を抜ける白とスキップの案内
		transition_.Draw();
		opening_.DrawScreen();
		bossDefeat_.DrawScreen();
		//ハートとボスのHPゲージと操作方法。スプライトは3Dのあとに描かれるので積み木よりも手前に出る
		gameUi_.Draw();
		if (!transition_.IsBusy() && !isGameOver_)
		{
			//GameHud::Draw(GameHud::MakeInfo(health_, floors_, *boss_, phase_, pauseMenu_.IsOpen(), bossFall_, stuckTimer_));
			pauseMenu_.Draw();
		}
	}

	//床を元に戻して最初の位置からすぐに戦闘を始める
	void Game::ResetFloor(bool showBelow)
	{
		//床を戻して下の層を作り、キャラを置いてカメラを合わせる
		floors_.GetCurrent().Reset();
		if (showBelow)
		{
			floors_.EnsureBelow();
		}
		PlaceActors(false);
		camera_->SetFloorHeight(floors_.GetCurrent().GetHeight());
		health_.ClearInvincible();
		player_->SetVisible(true);

		StartBattle();
	}

	//ボスを落ちてきた所か最初のマスの近くに置き、プレイヤーをその反対側の離れた所に置く
	void Game::PlaceActors(bool keepBossLanding)
	{
		const Floor& floor = floors_.GetCurrent();
		Vector3 fallingFrom = boss_->GetPosition();
		if (!keepBossLanding)
		{
			fallingFrom = LayerFloors::GetSpawnPosition(floor, LayerConfig::kBossSpawnX, LayerConfig::kBossSpawnZ);
		}
		const Vector3 bossPosition = SpawnPlanner::FindBossPosition(floor, fallingFrom);
		player_->Place(SpawnPlanner::FindPlayerPosition(floor, bossPosition));
		battle_.Reset();
		boss_->SetActive(true);
		boss_->Place(floor, bossPosition);
	}

	//プレイヤーのいるマス
	Cell Game::GetPlayerCell() const
	{
		return floors_.GetCurrent().GetCellAt(player_->GetPosition());
	}

	//穴に落ちたらハートを減らして、じたばた下の層へ落ちる
	void Game::FailFall(bool hasDamage)
	{
		health_.ClearInvincible();
		if (hasDamage)
		{
			health_.Damage(PlayerConfig::kFallDamage);
		}
		if (health_.IsDead())
		{
			//HPが尽きるとじたばた姿勢へ進まないので、ここで落下音を鳴らす
			Audio::PlaySE(SoundConfig::kPlayerFall, SoundConfig::kSeVolume);
			Defeat();
			return;
		}
		playerFall_.Begin(floors_, *player_, *boss_);
		phase_ = GamePhase::PlayerFall;
	}

	//HPがなくなったら進行をやられ演出へ切り替える
	void Game::Defeat()
	{
		isGameOver_ = true;
	}

	//ボスや床を止めたまま倒れる姿を映し、最後に積み木で画面を覆う
	void Game::UpdateDefeat()
	{
		if (!transition_.Update() && defeatSequence_.Update(GetDeltaTime(), *camera_, *player_, *boss_))
		{
			transition_.Start<GameOver>();
		}
		sky_.Update(*camera_, 0.0f);
		clouds_.Update(*camera_, 0.0f);
		//やられたあともUIのフェードアウトを進める
		UpdateUi(GetDeltaTime());
	}

	//今の場面に合わせてハートとボスのHPゲージと操作方法を出すか決めて進める
	void Game::UpdateUi(float deltaTime) {
		//プレイヤーかボスがやられたら全部消す
		const bool isDown = isGameOver_ || boss_->IsDefeated();
		//ゲームの始まりの間は、チュートリアルで動かせる間の操作方法だけ出し、決まった数を壊すまで「おとす」を光らせる
		gameUi_.SetShowControls(!isDown && (phase_ != GamePhase::Opening || tutorial_.IsPlayable()));
		gameUi_.SetBreakHint(tutorial_.IsHinting());
		gameUi_.SetShowStatus(!isDown && phase_ != GamePhase::Opening);
		//制限時間がある層の戦闘中だけ、時計と残り時間を出す。場面切り替えの間は出さない
		//時間切れで揺れて落ちていく間も、0のまま次の層が来るまで出しておく
		const bool isTimerPhase = phase_ == GamePhase::Battle || phase_ == GamePhase::StuckShake || phase_ == GamePhase::PlayerFall;
		const bool isTimerShown = isTimerPhase && timeLimit_ > 0.0f && !transition_.IsBusy();
		gameUi_.SetTimer(isTimerShown, timeLeft_);
		gameUi_.SetAngerStage(anger_.GetStage());
		gameUi_.SetInput(uiCommand_);
		gameUi_.Update(health_, *boss_, deltaTime);
	}

	//今の形態のボスの強さ。速さや攻撃の変数は全部形態から入れる
	BossTuning Game::GetTuning() const {
		BossTuning tuning{};
		boss_->ApplyPhaseTuning(tuning);
		//怒りの段階の倍率をかける
		anger_.ApplyRates(tuning);
		return tuning;
	}

	//ボスのダメージ
	void Game::DamageBoss(int32_t amount)
	{
		boss_->Damage(amount);
	}

	//すぐに戦闘を始めて、新しい層なので怒りを0に戻す
	void Game::StartBattle()
	{
		battle_.ClearSeparationCheck();
		anger_.Reset();
		phase_ = GamePhase::Battle;
	}
}
