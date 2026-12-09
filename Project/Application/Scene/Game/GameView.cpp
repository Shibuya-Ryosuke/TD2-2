#include "Game.h"
#include "../../Camera/StageCamera.h"
#include "../../Config/BossBeatConfig.h"
#include "../../Config/TalkConfig.h"
#include "../../Object/Boss/Boss.h"
#include "../../Object/Player/Player.h"

using namespace RyoEngine;

//Gameのうち見た目を確定してから描くまでと、ハートやボスのHPゲージの出し方
namespace App
{
	//見た目を確定する
	void Game::UpdateVisuals()
	{
		//層を降りる間は落ちる線を出し、揺れはカメラに渡す
		const bool isFalling = playerFall_.IsFalling() || bossFall_.IsPlayerFalling();
		direction_.SetDiving(bossFall_.IsPlayerFalling());
		direction_.Update(health_, isFalling, *player_, *boss_, floors_.GetCurrent());
		camera_->SetShakeOffset(phase_ == GamePhase::BokobokoTalk ? Vector3{} : direction_.GetShakeOffset());
		//影は、カメラが映している今の層の床のまわりだけに落とす
		shadowArea_.ApplyFromCamera(*camera_, camera_->GetFloorHeight());

		//戦闘中とチュートリアルで動かせる間だけ床に正面の1マスの予告を出す
		Floor& floor = floors_.GetCurrent();
		const Cell bossCell = floor.GetCellAt(boss_->GetPosition());
		const bool isSeated = phase_ == GamePhase::SeatedBoss && !bossFall_.IsSeatedWalking();
		action_.UpdatePreview(floor, *player_, !isCleared_ && (phase_ == GamePhase::Battle || isSeated || tutorial_.IsPlayable()),
			isSeated ? &bossCell : nullptr);
		floors_.UpdateVisuals();
		//ボスの登場とやられのムービーの間は手前の壁を透かさない
		floors_.SetNearSeeThrough(!isCleared_ && !opening_.IsEntranceMovie());
		floors_.UpdateCastles(GetDeltaTime());
		player_->UpdateVisuals();
		boss_->SetLookTarget(player_->GetPosition());
		//HPが0になったら、倒れた姿が見えるように突起を床へひっこめる
		boss_->SetSpikeSink(isGameOver_ || health_.IsDead());
		boss_->UpdateVisuals(player_->GetPosition(), camera_->GetViewForward());
		//怒りの赤さを近づけ、戦っている間だけ頭の上に湯気を出して、普段のボスにも落ちていくパーツのボスにも渡す
		const bool isSteamVisible = phase_ == GamePhase::Battle || phase_ == GamePhase::StuckShake || phase_ == GamePhase::BossTransform;
		steam_.Update(anger_.GetLevel(), anger_.ConsumeRise(), boss_->GetPosition(), boss_->GetShownYawDeg(), isSteamVisible, GetDeltaTime());
		boss_->SetAnger(steam_.GetLevel(), steam_.GetPuff());
		bossFall_.SetAnger(steam_.GetLevel(), steam_.GetPuff());
		//形態が変わる演出の見た目と、形態ごとの体のふちの光
		ApplyFormLook();
		//つやつやのコーティングと、そのかけらとタコ殴りの粒
		ApplyCoatLook();
		//ハートとボスのHPゲージと操作方法
		UpdateUi(GetDeltaTime());
		//ひとりごとを、プレイヤーの頭の上へボスとUIにかからないように寄せる
		const TalkTarget playerTarget = { player_->GetPosition(), TalkConfig::kPlayerBody };
		const TalkTarget bossTarget = { boss_->GetPosition(), TalkConfig::kBossBody };
		gameUi_.CollectScreenRects(uiRects_);
		if (phase_ == GamePhase::BokobokoTalk)
		{
			camera_->Update(); //今のカメラに合わせて頭上のふきだしを置く
		}
		stuckTalk_.Update(GetDeltaTime(), *camera_, playerTarget, bossTarget, uiRects_);
		//戦っている間だけ、ボスの頭の上へ時々ふきだしを出す
		const bool isBossTalkActive = phase_ == GamePhase::Battle && !isGameOver_ && !boss_->IsDefeated() && !transition_.IsBusy();
		bossTalk_.Update(GetDeltaTime(), isBossTalkActive, *camera_, boss_->GetPosition(), player_->GetPosition(), uiRects_);
		UpdateSky();
	}

	//天球から順に描き、最後に画面の上のふきだしやUIを描く
	void Game::Draw()
	{
		constexpr float closeUpStart = BossBeatConfig::kPlayerShotCloseUpStart;
		constexpr float closeUpEnd = closeUpStart + TalkConfig::kBokobokoTalkTime + TalkConfig::kStuckBurstTime;
		const bool isPlayerCloseUp = phase_ == GamePhase::BokobokoTalk &&
			bokobokoTalkTimer_ >= closeUpStart && bokobokoTalkTimer_ < closeUpEnd;
		//背景の天球、床とキャラと落ちている間のパーツのボスと積み木の順に描く
		DrawSky();
		direction_.DrawBackground();
		floors_.Draw();
		//ボスの登場でプレイヤーがどいてボスが降りてくるまでは、プレイヤーを描かない
		if (!opening_.IsPlayerHidden())
		{
			player_->Draw();
		}
		if (!isPlayerCloseUp)
		{
			boss_->Draw();
		}
		if (!isGameOver_)
		{
			steam_.Draw();
			direction_.DrawFront();
		}
		//場面切り替えの積み木の間は、ダメージの式と数字を積み木の上に出さない
		bossFall_.Draw(!isPlayerCloseUp, !transition_.IsBusy());
		bokobokoShine_.Draw();
		coatChips_.Draw();
		pops_.Draw();
		bossDefeat_.Draw();
		opening_.Draw();
		//いちばん手前に場面切り替えの積み木と、雲を抜ける白とスキップの案内
		//スプライトは3Dのあとに描かれて積み木よりも手前に出てしまうので、場面切り替えの間はUIとふきだしとその文字を描かない
		const bool isUiShown = !transition_.IsBusy();
		transition_.Draw();
		opening_.DrawScreen(isUiShown);
		//ボスのやられ演出の間はセリフか「Aでスキップ」を出す
		if (isUiShown)
		{
			bossDefeat_.DrawScreen();
		}
		if (!isCleared_ && isUiShown)
		{
			stuckTalk_.Draw();
			bossTalk_.Draw();
			//ハートとボスのHPゲージと操作方法。スプライトは3Dのあとに描かれるので積み木よりも手前に出る
			gameUi_.Draw();
			tutorialGoal_.Draw();
		}
		if (isUiShown && !isGameOver_)
		{
			//GameHud::Draw(GameHud::MakeInfo(health_, floors_, *boss_, phase_, pauseMenu_.IsOpen(), bossFall_, stuckTimer_));
			pauseMenu_.Draw();
		}
	}

	//今の場面に合わせてハートとボスのHPゲージと操作方法を出すか決めて進める
	void Game::UpdateUi(float deltaTime)
	{
		//プレイヤーかボスがやられたら全部消す
		const bool isDown = isGameOver_ || boss_->IsDefeated();
		//ゲームの始まりの間は、チュートリアルで動かせる間の操作方法だけ出し、決まった数を壊すまで「おとす」を光らせる
		//場面切り替えの積み木の間は消しておき、積み木がどいてからフェードで出す
		const bool isBusy = transition_.IsBusy();
		gameUi_.SetShowControls(!isDown && !isBusy && (phase_ != GamePhase::Opening || tutorial_.IsPlayable()));
		gameUi_.SetBreakHint(tutorial_.IsHinting() || phase_ == GamePhase::SeatedBoss);
		gameUi_.SetShowStatus(!isDown && !isBusy && phase_ != GamePhase::Opening);
		//制限時間がある層の戦闘中だけ、時計と残り時間を出す。場面切り替えの間は出さない
		//時間切れで揺れて落ちていく間も、0のまま次の層が来るまで出しておく
		//ボスが落ちる間は、落とし始めの秒数で止めて、ボーナスの時計が飛び出すまで出しておく
		const bool isTimerHeld = BossFallFlow::IsLockedPhase(phase_) && bossFall_.IsTimerHeld();
		const bool isTimerPhase = phase_ == GamePhase::Battle || phase_ == GamePhase::StuckShake || phase_ == GamePhase::PlayerFall || phase_ == GamePhase::BossTransform || isTimerHeld;
		const bool isTimerShown = isTimerPhase && timeLimit_ > 0.0f && !transition_.IsBusy();
		gameUi_.SetTimer(isTimerShown, timeLeft_);
		gameUi_.SetAngerStage(anger_.GetStage());
		const bool isDefensePhase = phase_ == GamePhase::Battle || phase_ == GamePhase::BossTransform || BossFallFlow::IsLockedPhase(phase_);
		gameUi_.SetDefenseRate(!isDown && !isBusy && isDefensePhase, anger_.GetDamageRate(), anger_.GetMaxDamageRate());
		gameUi_.SetInput(uiCommand_);
		gameUi_.Update(health_, *boss_, deltaTime);
		//ボーナスの時計は、上の時計の所から飛び出す
		UiRect timerRect{};
		if (gameUi_.GetTimerRect(timerRect))
		{
			bossFall_.SetTimerClock(timerRect);
		}
		//ダメージの計算の盾は、右下の防御低下ゲージの盾の所から飛び出し、飛び出したらゲージを光らせる
		UiRect shieldRect{};
		if (gameUi_.GetDefenseShieldRect(shieldRect))
		{
			bossFall_.SetDefenseShield(shieldRect);
		}
		if (bossFall_.ConsumeShieldLaunch())
		{
			gameUi_.FlashDefense();
		}
		//チュートリアルで決まった数を壊すまで、画面の上にめあてを出す
		tutorialGoal_.Update(tutorial_.IsGoalShown() && !isGameOver_ && !isBusy, tutorial_.GetBreakCount(), deltaTime);
	}
}
