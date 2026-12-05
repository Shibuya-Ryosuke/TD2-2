#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <vector>
#include "PlayerLaunch.h"
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Player;
	class Floor;
	class StageCamera;
	class GameDirection;
	class PlayerAction;
	class TalkBubble;
	struct PlayerCommand;

	//ゲームシーンの最初のチュートリアル
	//空から落ちてきて尻もち、立ち上がってセリフを読み、足場を決まった数だけ壊し、着地したら足場がばねのようにボヨンと降ってきた所へ飛ばし、
	//決まった数を壊す前に動けなくなったときも、同じボヨンで降ってきた所へ飛ばして続けさせ、
	//壊した足場が落ちきったら、壊した順にぽぽぽっと元に戻す
	class GameTutorial
	{
	public:
		//今の場面
		enum class Stage
		{
			None, //チュートリアルをしていない
			FallIn, //空からじたばた落ちてきて尻もち
			Talk, //立ち上がって、寄ったカメラのままセリフを読む
			PullBack, //読み終えて、いつもの映し方へ戻る
			Play, //動いて足場を壊す
			Rescue, //穴に落ちたので下からはね返されて戻る
			Settle, //操作を止めて着地を待ち、ボヨンと飛ばして戻したあとは壊した足場が落ちきるのを待つ
			Spring, //足場がばねのようにボヨンとなって、降ってきた所へ飛ばされて尻もちで戻る
			Regrow, //壊した足場を壊した順にぽっと戻す
			Done, //戻しきって、このフレームで終わる
		};

		//床の決まったマスの上の空から、プレイヤーを落とし始める。立ち上がったらtalkでセリフを読む
		void Begin(Player& player, const Floor& floor, StageCamera& camera, TalkBubble& talk);
		//1フレーム進めて、壊した足場を戻しきったフレームだけtrue。入力を読んだらcommandに入れる
		bool Update(float deltaTime, Floor& floor, Player& player, PlayerAction& action, StageCamera& camera, GameDirection& direction, PlayerCommand& command);

		bool IsActive() const { return stage_ != Stage::None; } //チュートリアルの途中か
		bool IsPlayable() const { return stage_ == Stage::Play || stage_ == Stage::Rescue; } //動かせる間か
		bool IsHinting() const; //まだ決まった数を壊していないので「おとす」を光らせるか
		bool IsGoalShown() const; //まだ決まった数を壊していないので、穴や詰みから戻る間も含めて画面の上にめあてを出すか
		int32_t GetBreakCount() const { return breakCount_; } //壊した足場の数

	private:
		void UpdateFallIn(float deltaTime, Floor& floor, Player& player, StageCamera& camera, GameDirection& direction); //空から落ちて尻もち
		void UpdateTalk(float deltaTime, Floor& floor, const Player& player, StageCamera& camera); //セリフを読んで、読み終えたら引く
		void ApplyIntroCamera(const Player& player, StageCamera& camera, float pullBack) const; //落ちてくるプレイヤーを近くで追う
		void UpdatePlay(float deltaTime, Floor& floor, Player& player, PlayerAction& action, GameDirection& direction, PlayerCommand& command); //動いて足場を壊す
		void UpdateSettle(float deltaTime, Floor& floor, Player& player, PlayerAction& action); //着地したら飛ばし、戻ったら落ちきるのを待つ
		void UpdateRegrow(Floor& floor); //壊した足場を順にぽっと戻す
		void RecordBroken(const Floor& floor); //崩れ始めたマスを壊した順に覚える
		bool IsStanding(const Floor& floor, const Player& player) const; //足場の上に立ってハンマーをしまったか
		bool IsSettled(const Floor& floor, const Player& player) const; //立っていて、壊した足場が落ちきったか
		bool IsLasting(const Floor& floor, const Cell& cell) const; //今床があって崩れる予定もないか
		bool HasLastingNeighbor(const Floor& floor, const Cell& cell) const; //上下左右のとなりに残る床があるか
		bool IsTrapped(const Floor& floor, const Player& player) const; //決まった数を壊す前に、どこにも動けず壊せなくなったか
		bool CanKeepBreaking(const Floor& floor) const; //となりに床がある床が残っていて、飛ばせばまだ壊せるか
		RyoEngine::Vector3 FindRescueTarget(const Floor& floor) const; //穴に落ちたときや動けなくなったときに戻す、降ってきた所にいちばん近い、となりに床がある床
		void SetStage(Stage stage); //場面を変える

		PlayerLaunch launch_; //穴に落ちたときに下からはね返して戻す
		TalkBubble* talk_ = nullptr; //セリフのふきだしで、持ち主はGameOpening
		std::vector<Cell> broken_; //壊した順のマス
		Stage stage_ = Stage::None;
		Stage beforeRescue_ = Stage::Play; //穴に落ちる前の場面で、戻ったらここへ
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		int32_t breakCount_ = 0; //壊した足場の数
		float trappedTimer_ = 0.0f; //動けなくなってからの秒数
		bool isSprung_ = false; //決まった数を壊したあと、降ってきた所へ飛ばして戻したか
		size_t poppedCount_ = 0; //戻し始めた足場の数
		RyoEngine::Vector3 start_{}; //降ってくる所
	};
}
