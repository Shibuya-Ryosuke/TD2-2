#pragma once
#include <RyoEngine.h>
#include "../../Direction/BossEntrance/BossEntrance.h"
#include "../../Direction/BossEntrance/BossNameCard.h"
#include "../../Direction/Screen/CloudCover.h"
#include "../../Direction/Screen/SkipGuide.h"
#include "../../Direction/Talk/TalkBubble.h"

namespace App
{
	class Player;
	class Floor;
	class StageCamera;
	class GameDirection;
	class TransitionCamera;

	//チュートリアルのあとのボスの登場。ボスの降りる所にプレイヤーがいたらぴょんとどかし、
	//パーツが降ってきて合体するまではいつものカメラをボスへ少し寄せて見せる
	//合体したら遠近法のカメラに切り替えて、ボスの正面の足元から威嚇を見上げながらゆっくり寄り、名前をドン！と出す
	//威嚇し終わったらプレイヤーを斜め前から映し、じっと呼吸してからファイティングポーズで構え、白く光っていつものカメラに切り替える。Aで飛ばせる
	//最後に、いつものカメラでボスが怒ってしゃべり、プレイヤーのセリフを読んで、Aで戦いを始める
	class GameOpening
	{
	public:
		GameOpening() = default;
		~GameOpening() = default;

		//モデルを持つボスの登場を持つのでコピーとムーブを禁止する
		GameOpening(const GameOpening&) = delete;
		GameOpening& operator=(const GameOpening&) = delete;
		GameOpening(GameOpening&&) = delete;
		GameOpening& operator=(GameOpening&&) = delete;

		//ボスの登場と遠近法のカメラと白い光とスキップの案内とボスの名前を用意する。いつものカメラを作ったあとに呼ぶ
		void Initialize();
		//プレイヤーをlandingへどかしてから、bossFeetでyawDeg度を向いて登場するボスを降らせ始める
		void Begin(const Player& player, const RyoEngine::Vector3& landing, const RyoEngine::Vector3& bossFeet, float yawDeg);
		//1フレーム進めて、いつものカメラに戻りきったらtrue
		bool Update(float deltaTime, Floor& floor, Player& player, StageCamera& camera, GameDirection& direction);
		//遠近法のカメラで映している間はそのカメラで、そうでなければnullptr
		const RyoEngine::Camera* GetPerspective() const;
		void Draw(); //登場するボスを描く
		//登場するボスにつやつやのコーティングの値を渡す
		void SetCoat(float packed) { entrance_.SetCoat(packed); }
		//合体しきって威嚇し始めたフレームだけtrueを返し、そのあとはfalse。コーティングをキラーンと光らせるのに使う
		bool ConsumeRoarStart()
		{
			const bool isStarted = isRoarStarted_;
			isRoarStarted_ = false;
			return isStarted;
		}
		//ボスが降りてきて構えるまでのムービーの間か。ボスとプレイヤーがしゃべる所からはゲームのカメラ
		bool IsEntranceMovie() const { return stage_ == Stage::Clear || stage_ == Stage::Entrance || stage_ == Stage::Player || stage_ == Stage::Flash; }
		//パーツが降って合体するまではプレイヤーも描き、合体しきってカメラがボスへ行って威嚇する間だけ、ボスにかぶらないようにプレイヤーを描かない。構えるカットから描く
		bool IsPlayerHidden() const { return stage_ == Stage::Entrance && isPerspective_; }
		//セリフと白い光とスキップの案内とボスの名前を描く。isUiShownがfalseの場面切り替えの間は、白い光だけ描く
		void DrawScreen(bool isUiShown);
		TalkBubble& GetTalk() { return playerTalk_; } //プレイヤーのセリフのふきだし

	private:
		//今の場面
		enum class Stage
		{
			None, //登場の演出をしていない
			Clear, //ボスの降りる所からプレイヤーがぴょんとどく
			Entrance, //ボスが登場する
			Player, //プレイヤーが呼吸して、ファイティングポーズで構える
			Flash, //白く光っていつものカメラに切り替える
			BossTalk, //いつものカメラで、ボスがセリフに合わせて動きながらしゃべる
			Talk, //戦い始める前のプレイヤーのセリフを読む
			BossLook, //ボスをまん中に映してからプレイヤー側へ戻る
			LastTalk, //ボスを見たあとのプレイヤーのセリフを読む
		};

		void SetStage(Stage stage); //場面を変える
		void BeginEntrance(Player& player); //ボスの方を向いて、胴体を降らせ始める
		void ApplyStageShot(float deltaTime, const Player& player, StageCamera& camera); //いつものカメラをボスの方へ少し寄せる
		void ApplyTalkShot(float deltaTime, const Player& player, StageCamera& camera); //会話の間、話す人へ少し寄せて、2人を上寄りに映す
		bool ApplyBossLook(StageCamera& camera); //ボスに寄り、プレイヤー側へ戻りきったらtrue
		bool ApplyTalkBack(float deltaTime, StageCamera& camera); //会話のあと、寄せたカメラをいつもの映し方へ戻す。戻しきったらtrue
		void BeginPerspective(); //遠近法のカメラに切り替える
		void Finish(Player& player, StageCamera& camera); //登場しきって立ち、いつものカメラにして、ボスのセリフを読み始める
		bool UpdateTalk(float deltaTime, Floor& floor, GameDirection& direction); //ボスとプレイヤーのセリフを読み、読み終えたらtrue
		//今の場面で遠近法のカメラを置く所と見る所
		void MakeShot(const Player& player, RyoEngine::Vector3& eye, RyoEngine::Vector3& target) const;
		//遠近法のカメラを目当てへなめらかに寄せて、揺れを足す
		void ApplyPerspective(float deltaTime, const Player& player, const GameDirection& direction);

		BossEntrance entrance_; //ボスの登場
		BossNameCard nameCard_; //ボスの名前
		CloudCover cover_; //カメラを切り替える一瞬の白い光
		SkipGuide skipGuide_; //「Aボタンでスキップ」
		TalkBubble playerTalk_; //プレイヤーのセリフのふきだしで、チュートリアルの最初にも使う
		TalkBubble bossTalk_; //ボスのセリフのとげとげのふきだし
		TransitionCamera* perspective_ = nullptr; //登場の間だけ使う遠近法のカメラで、持ち主はCameraManager
		uint32_t perspectiveIndex_ = 0; //遠近法のカメラの番号
		uint32_t stageIndex_ = 0; //いつものカメラの番号
		bool isPerspective_ = false; //遠近法のカメラで映しているか
		bool isRoarStarted_ = false; //合体しきって威嚇し始めたのを、まだ知らせていないか
		Stage stage_ = Stage::None;
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		RyoEngine::Vector3 from_{}; //ぴょんとどく前のプレイヤーの位置
		RyoEngine::Vector3 landing_{}; //プレイヤーが立って登場を見る所
		RyoEngine::Vector3 bossFeet_{}; //ボスが登場する所
		float yawDeg_ = 0.0f; //登場するボスが向く度数
		float floorHeight_ = 0.0f; //床の高さ
		RyoEngine::Vector3 focus_{}; //いつものカメラの今の寄せ
		float zoom_ = 0.0f; //いつものカメラの今の映す大きさ
		float talkBackTimer_ = -1.0f; //会話を終えてカメラを戻し始めてからの秒数で、まだ戻していなければ負
		RyoEngine::Vector3 eye_{}; //遠近法のカメラの今の位置
		RyoEngine::Vector3 target_{}; //遠近法のカメラが今見ている所
	};
}
