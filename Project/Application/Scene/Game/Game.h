#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <vector>
#include "BossBattle.h"
#include "BossFallFlow.h"
#include "../../Object/Boss/BossTuning.h"
#include "GamePhase.h"
#include "BossDefeatShow.h"
#include "DefeatSequence.h"
#include "PauseMenu.h"
#include "PlayerAction.h"
#include "PlayerFallFlow.h"
#include "GameOpening.h"
#include "GameTutorial.h"
#include "../../Stage/Floor/LayerFloors.h"
#include "../../Stage/Sky/SkyClouds.h"
#include "../../Stage/Sky/SkyDome.h"
#include "../../Object/Player/PlayerHealth.h"
#include "../../Camera/NearFadeSwitch.h"
#include "../../Direction/Screen/ToneMapSwitch.h"
#include "../../Direction/Transition/BlockTransition.h"
#include "../../Direction/GameDirection.h"
#include "../../Direction/BossFall/BokobokoShine.h"
#include "../../Direction/Boss/AngerSteam.h"
#include "../../Direction/Boss/BossFormShow.h"
#include "../../Direction/Boss/BossCoat.h"
#include "../../Direction/Boss/CoatChips.h"
#include "../../Direction/Boss/PopBurst.h"
#include "BossBeatShow.h"
#include "../../Direction/Talk/StuckTalk.h"
#include "../../Stage/Light/ShadowArea.h"
#include "../../Direction/Talk/BossTalkBubble.h"
#include "../../UI/TutorialGoal.h"
#include "BossAnger.h"
#include "../../UI/GameUi.h"

namespace App
{
	class Player;
	class Boss;
	class StageCamera;

	//ボスと同時に動いて正面の床を崩し、ボスを下の層へ落としていくゲームシーン
	class Game : public RyoEngine::BaseScene
	{
	public:
		//シーンをどこから始めるか
		enum class StartMode
		{
			Battle, //ボス戦の最初から
			Tutorial, //チュートリアルで足場を壊してから、ボスが登場する所から
		};
		//次にゲームシーンを始める所を決める
		static void SetStartMode(StartMode mode) { startMode_ = mode; }

		Game(); //PlayerとBossを作る
		~Game() override;

		Game(const Game&) = delete;
		Game& operator=(const Game&) = delete;

		void Initialize() override; //カメラと床とキャラを用意してゲームを始める
		void Update() override; //ポーズとゲームを進めてクリアかゲームオーバーへ
		void Draw() override; //床とキャラとデバッグ表示を描く
		void Finalize() override; //シーンを出るときにエンジンの設定を戻す

	private:
		//1フレームの流れ
		void UpdatePause(); //ポーズメニューで選んだものに合わせて戻るかシーンを変える
		void UpdateGame(float deltaTime);
		void UpdateBossFall(float deltaTime); //ボスを落とす流れを進める
		void UpdateSeatedBoss(float deltaTime); //座りこんだボスにハンマーで攻撃する
		void HandleBattleEvent(BossBattle::Event event); //戦闘中に起きたことに合わせて場面を変える
		void UpdateVisuals(); //見た目を確定する
		void UpdateUi(float deltaTime); //今の場面に合わせてハートとボスのHPゲージと操作方法を出すか決めて進める

		//床と配置
		void ResetFloor(bool showBelow); //床を元に戻してやり直す
		void PlaceActors(bool keepBossLanding); //プレイヤーとボスを最初の位置に置く
		Cell GetPlayerCell() const; //プレイヤーのいるマス
		BossTuning GetTuning() const; //今の形態のボスの強さ

		//ゲームの始まりと穴に落ちたとき
		void StartOpening(); //見えないボスを置いて、プレイヤーを空から落としてチュートリアルを始める
		void UpdateOpening(float deltaTime); //チュートリアルのあとにボスを登場させ、登場しきったらボス戦を始める
		void BeginEntrance(); //ボスの降りる所からプレイヤーをどかして、ボスの登場を始める
		void UpdateSky(); //空と雲を今のカメラに合わせる。登場の遠近法のカメラの間は空だけ合わせる
		void DrawSky(); //空と、登場の遠近法のカメラでなければ雲を描く
		const RyoEngine::Camera* GetMovieCamera() const; //登場かやられのムービーで使っている遠近法のカメラで、使っていなければnullptr
		void UpdatePlayerFall(float deltaTime); //穴に落ちて下の層へ行く流れを進める

		//ダメージ
		void FailFall(bool hasDamage = true); //穴に落ちた。hasDamageがfalseならハートは減らない
		void DamageBoss(int32_t amount); //ボスのダメージ
		void Defeat(); //HPが0になってゲームオーバー
		void UpdateDefeat(); //やられ演出を進めて、終わったらゲームオーバーへ

		//場面の切り替え
		void StartBattle(); //すぐに戦闘を始めて、新しい層なので怒りを0に戻す
		void BeginStuckFall(StuckTalk::Line line); //詰みの理由に合うセリフを出し、プレイヤーの島を揺らす
		void UpdateStuckFall(float deltaTime); //揺らし終えたら島ごと落とす
		bool UpdateTimeLimit(float deltaTime); //層ごとの制限時間を進める。時間切れになったらtrue
		void BeginTimeUpFall(); //時間切れなのでその層の床を全部揺らし始める
		void BeginBossDrop(); //ボスが落ち始める
		void OnArrivedBelow(); //下の層に着いた
		void FinishBossFall(); //ボスが起き上がりきった
		void BeginSeatedBoss(bool keepFallPose); //尻もちのボスに攻撃できるようにする
		void BeginBossDefeat(const RyoEngine::Vector3& feet); //ボスの撃破演出へ進む
		void LandPlayer(); //演出の始まりで、跳んでいる途中でも床の上に立たせる
		//ボスの形態
		bool CheckFormChange(); //戦闘中にボスの形態が進んでいたら、形態が変わる演出を始めてtrue
		void UpdateBossForm(float deltaTime); //形態が変わる演出を進めて、ボヨン！で床を跳ねさせ、終わったら戦闘へ戻る
		void ApplyFormLook(); //形態が変わる演出の見た目をボスと落ちる間のパーツのボスに渡し、HPゲージを待たせるか決める
		void DrawFormEditor(); //押したらすぐボスの形態が変わる演出を見せるエディタで、デバッグのときだけ出る
		//つやつやのコーティングとタコ殴り
		void ApplyCoatLook(); //コーティングの値をボスたちに渡して、かけらと粒とフラッシュを進める
		int32_t BurstCount(int32_t count) const; //今の1発の盛り上がりの分だけ増やした粒の数
		void OnFallKakiin(int32_t phaseIndex); //落下ダメージでコーティングがカキーンと光り、形態phaseIndexが進むほどかけらを多く散らす
		void BeginCoatBreak(); //座りこんだボスのコーティングが剥がれる演出を始める
		void UpdateCoatBreak(float deltaTime); //ひび、パリーン、ぷるぷるを進めて、終わったらタコ殴りへ
		void BeginBokobokoTalk(); //プレイヤーの正面へカメラを回し始める
		void UpdateBokobokoTalk(float deltaTime); //正面でセリフを出してから、カメラを戦闘へ戻す
		void EndBokobokoTalk(); //カメラとプレイヤーを戦闘の状態へ戻す
		void OnSeatedHit(); //タコ殴りの1発で、星とハートとキラキラをはじけさせて揺らす
		void BeginBeatFinish(); //最後の1発で、スローとズームと白いフラッシュのフィニッシュを始める
		void UpdateBeatFinish(float deltaTime); //フィニッシュを進めて、終わったらボスのやられ演出へ
		RyoEngine::Vector3 GetSeatedFocus(float height) const; //座りこんだボスの足元からheightだけ上の所
		RyoEngine::Vector3 GetSeatCenter() const; //座りこむボスがやられまでいる、床のまん中の足元
		std::vector<Cell> GetSeatPath(const RyoEngine::Vector3& from) const; //fromから床のまん中まで歩くときに通るマス
		void StartSeatWalk(); //コーティングが剥がれたら、まん中へ歩かせてから座りこませる
		void DrawDefeatEditor(); //押したらすぐボスのやられ演出を始めるエディタで、デバッグのときだけ出る。クリアタイムとランキングを消すボタンもここに出す
		bool IsCountingClearTime() const; //クリアタイムを数える場面か

		//持ち物
		LayerFloors floors_; //今いる層と下の層と上の層
		std::unique_ptr<Player> player_{};
		std::unique_ptr<Boss> boss_{};
		StageCamera* camera_ = nullptr; //持ち主はCameraManager
		SkyDome sky_; //背景の天球
		SkyClouds clouds_; //背景に浮かぶ雲
		PlayerAction action_; //プレイヤーの向きと正面の1マスを崩すと移動
		PlayerHealth health_; //プレイヤーのHPと無敵
		bool isSitDefeat_ = false; //穴に落ちた尻もちでHPがなくなり、その場でばたんと倒れるか
		BossBattle battle_; //戦闘中のボスとのやりとり
		BossFallFlow bossFall_; //ボスを落とす流れ
		BokobokoShine bokobokoShine_; //ぼこぼこたーいむのセリフで、顔へ寄るのと両目のキラン
		PlayerFallFlow playerFall_; //プレイヤーが穴に落ちて下の層へ行く流れ
		GameTutorial tutorial_; //ゲームの最初に足場を壊してみるチュートリアル
		GameOpening opening_; //チュートリアルのあとにボスが登場する
		BossAnger anger_; //その層で壊した数で決まるボスの怒りの段階
		AngerSteam steam_; //怒りの赤さの強さと頭の上の湯気
		BossFormShow formShow_; //ボスの形態が変わるときのぷるぷるボヨン！とオーラと、形態ごとのふちの光
		int32_t knownPhase_ = 0; //形態が変わる演出を見せ終わったボスの形態
		BossCoat coat_; //ボスのつやつやのコーティングの、つやとひびとピカッ
		CoatChips coatChips_; //コーティングのかけらと火花
		PopBurst pops_; //タコ殴りではじける星とハートとキラキラ
		BossBeatShow beatShow_; //コーティングが剥がれる演出と最後の1発のフィニッシュの、時間とカメラとフラッシュ
		float bokobokoTalkTimer_ = 0.0f; //プレイヤーの正面を映す演出の秒数
		bool isBokobokoTalkShown_ = false; //ギャルピースが決まり、セリフを出したか
		RyoEngine::Vector3 bokobokoShotTurn_{}; //戦闘視点からプレイヤーの正面まで回る角度
		float stuckTimer_ = 0.0f; //詰んだプレイヤーの島が落ちるまでの残り秒数
		RyoEngine::Vector3 stuckBossFrom_{}; //詰んだときにボスが跳びのき始める足元
		RyoEngine::Vector3 stuckBossTo_{}; //詰んだときにボスが跳びのく先の足元
		float stuckBossHopTimer_ = -1.0f; //ボスが跳びのき始めてからの秒数で、マイナスなら跳ばない
		StuckTalk stuckTalk_; //プレイヤーの頭の上に出すひとりごと
		BossTalkBubble bossTalk_; //戦っている間にボスの頭の上へ時々出すふきだし
		TutorialGoal tutorialGoal_; //チュートリアルで動かせる間に画面の上に出す、ゆかをハンマーでたたこう
		std::vector<UiRect> uiRects_; //今見えているUIの四角で、ひとりごとをかぶせないために使う
		bool isTimeUpFall_ = false; //揺れているのが時間切れのせいか。それならダメージなしで落ちる

		//制限時間
		float timeLeft_ = 0.0f; //この層の残り秒数
		float timeLimit_ = 0.0f; //この層の制限時間の秒数。0なら制限時間なし
		int32_t timerLayer_ = -100; //制限時間を数えている層。変わったら数え直す
		float clearTime_ = 0.0f; //会話のあとにボスが動き出してからの、操作できる間だけ数えるクリアタイムの秒数

		GameUi gameUi_; //ハートとボスのHPゲージと操作方法
		PlayerCommand uiCommand_{}; //このフレームのプレイヤーの入力。操作方法のラベルに使う

		//状態
		GamePhase phase_ = GamePhase::Battle;
		PauseMenu pauseMenu_; //TABかメニューボタンで開くポーズメニュー
		bool isGameOver_ = false;
		bool isCleared_ = false;
		DefeatSequence defeatSequence_; //やられ演出でカメラとプレイヤーだけ進める
		BossDefeatShow bossDefeat_; //最後の形態を倒したときのボスのやられ演出

		NearFadeSwitch nearFade_; //ゲーム中だけNearFadeを切る
		ShadowArea shadowArea_; //影を今の層の床のまわりにしぼって細かくする
		ToneMapSwitch toneMap_; //ゲーム中だけACESを切り替える
		BlockTransition transition_; //場面切り替えの積み木
		GameDirection direction_; //画面の演出と揺れと着地のぷるるん

		static inline StartMode startMode_ = StartMode::Battle; //タイトルから来たときだけチュートリアルから

		bool isStoped_ = false; //試し用: 一時停止しているか
	};
}
