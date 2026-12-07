#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <optional>
#include "BossFallCamera.h"
#include "DescentSequence.h"
#include "GamePhase.h"
#include "PlayerDive.h"
#include "PlayerEdgeHop.h"
#include "../../Direction/BossFall/BossFallShow.h"
#include "../../Direction/BossFall/BossDamageShow.h"
#include "../../Stage/Grid/Cell.h"

namespace App
{
	class Floor;
	class LayerFloors;
	class Player;
	class Boss;
	class StageCamera;
	class GameDirection;

	//ボスが落ちて尻もちをつき、プレイヤーが下の層の着地点の真上までぴょこぴょこ追いかけて、穴へ飛びこむか足元をハンマーで壊して落ち、上の層が消えて着地し、ボスが起き上がるまでの流れ
	class BossFallFlow
	{
	public:
		BossFallFlow() = default;
		~BossFallFlow() = default;

		//モデルを持つパーツのボスを持つのでコピーとムーブを禁止する
		BossFallFlow(const BossFallFlow&) = delete;
		BossFallFlow& operator=(const BossFallFlow&) = delete;
		BossFallFlow(BossFallFlow&&) = delete;
		BossFallFlow& operator=(BossFallFlow&&) = delete;

		//このフレームで起きたこと
		struct Result
		{
			int32_t bossDamage = 0; //怒りの倍率をかけた落下のボスへのダメージ
			bool isDropStarted = false; //ボスが落ち始めた
			bool isArrived = false; //ボスが下の層に着いて層を進めた
			bool isFinished = false; //ボスが起き上がってカメラが戻った
		};

		//パーツのボスとダメージの演出を用意する
		void Initialize() { show_.Initialize(); damage_.Initialize(); }
		//ボスが下の層へ落ち始め、怒りの倍率と残り時間の加算を落下ダメージに反映する
		void BeginDrop(LayerFloors& floors, Player& player, Boss& boss, const StageCamera& camera, float damageRate, int32_t timeDamageBonus);
		//下の層でプレイヤーが着地する位置を決める
		void SetPlayerLanding(const RyoEngine::Vector3& landing, bool avoidPerimeter)
		{
			playerLanding_ = landing;
			avoidPerimeterLanding_ = avoidPerimeter;
		}

		//1フレーム進める
		Result Update(float deltaTime, LayerFloors& floors, Player& player, Boss& boss, StageCamera& camera, GameDirection& direction);
		//プレイヤーが穴へ飛びこんで落ちている間か
		bool IsPlayerFalling() const { return dive_.IsActive(); }
		//パーツのボスとダメージの演出を描く
		void Draw() { show_.Draw(); damage_.Draw(); }
		void HideBoss() { show_.Hide(); } //やられの演出に任せるので、パーツのボスを隠す
		//エディタから直接座りこむ形態にしたときも、同じ尻もちの姿勢を使う
		void BeginSeated(const RyoEngine::Vector3& feet, const StageCamera& camera);
		void UpdateSeated(float deltaTime, const StageCamera& camera);
		void HitSeated(int32_t damage);
		const RyoEngine::Vector3& GetBossFeet() const { return show_.GetFeet(); } //パーツのボスの足元
		//パーツのボスを怒りの強さlevelとプンプンpuffで赤くする
		void SetAnger(float level, float puff) { show_.SetAnger(level, puff); }
		//一瞬止めていた時の速さを元に戻す
		void RestoreTime();

		//落下中と着地の待ちと足場を飛ばす間はプレイヤーを動かせない
		static bool IsLockedPhase(GamePhase phase);

		//今の場面
		GamePhase GetPhase() const { return phase_; }
		//怒りの倍率をかけた今回の落下ダメージ
		int32_t GetFallDamage() const { return fallDamage_; }

	private:
		//ボスが落ちてからの細かい段階
		enum class Stage
		{
			ZoomIn, //カメラがボスへ寄って今の層のタイルが透ける
			Drop, //ボスがじたばた落ちる
			Slam, //ドスンと座りこむのを寄ったまま見せる
			Widen, //両方の層を映す所まで引いてタイルが戻る
			Hop, //プレイヤーが下の層の着地点の真上か、その穴のとなりまでぴょこぴょこ進む
			Smash, //真上に穴がなければ、足元をハンマーで壊す
			Dive, //えいっと飛びこんで、上の層が透けて消えていき、寄ったカメラのまま下の層へ落ちる
			Land, //きれいに着地したのを少し見せる
			GetUp, //ボスが起き上がってカメラが戻る
		};

		static float ToYawDeg(const RyoEngine::Vector3& direction); //水平な向きをパーツのボスの向きの度数にする
		Floor* GetTopFloor(LayerFloors& floors) const; //ボスが落ちる前に立っていた層
		void SetTopFade(LayerFloors& floors, float alpha) const; //ボスが落ちる前に立っていた層のタイルを透かす
		void SetStage(Stage stage); //段階を変えて、その段階の場面にする
		void StartHitStop(float duration); //ドスンなどの大事な瞬間に、エンジンの時を止めて一瞬止める
		void UpdateZoomIn(LayerFloors& floors, Player& player, Boss& boss, StageCamera& camera); //ボスへ寄って足元が消える
		void UpdateDrop(float deltaTime, LayerFloors& floors, Boss& boss, StageCamera& camera, GameDirection& direction, Result& result); //じたばた落ちてドスン
		void UpdateSlam(StageCamera& camera); //座りこむのを見せる
		void UpdateWiden(LayerFloors& floors, Player& player, StageCamera& camera); //引いてタイルを戻す
		void FocusPlayer(float deltaTime, const RyoEngine::Vector3& feet, StageCamera& camera); //ためる間から飛びこむまででプレイヤーへ寄る
		void UpdateHop(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera); //着地点の真上まで追いかける
		void UpdateSmash(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera); //足元をハンマーで壊して穴があいたら落ちる
		void BeginDive(LayerFloors& floors, Player& player); //今の足元から穴の上へ飛んで、真下の着地点へ落ち始める
		void UpdateDive(float deltaTime, LayerFloors& floors, Player& player, const Boss& boss, StageCamera& camera, GameDirection& direction); //飛びこんで落ちる
		void UpdateLand(LayerFloors& floors, Player& player, StageCamera& camera); //着地を見せてから上の層を消す
		void UpdateGetUp(LayerFloors& floors, Boss& boss, StageCamera& camera, Result& result); //起き上がってカメラを戻す

		GamePhase phase_ = GamePhase::Battle;
		Stage stage_ = Stage::ZoomIn;
		float stageTimer_ = 0.0f; //今の段階に入ってからの秒数
		DescentSequence descent_; //ボスが下の層へ落ちる動き
		PlayerEdgeHop hop_; //プレイヤーが穴のふちまで跳ぶ動き
		PlayerDive dive_; //プレイヤーが穴へ飛びこんで落ちる動き
		BossFallShow show_; //パーツに分けたボスの動き
		BossDamageShow damage_; //落下ダメージの数字と星と積み木のかけら
		BossFallCamera camera_; //映し方のつなぎ
		RyoEngine::Vector3 bossLanding_{}; //ボスが着く下の層の位置
		RyoEngine::Vector3 playerLanding_{}; //下の層でプレイヤーが着地する位置
		bool avoidPerimeterLanding_ = false; //外周に突起が出る層では真下の外周にも着地しない
		RyoEngine::Vector3 settleFrom_{}; //ボスが落ち始めたときのプレイヤーの位置
		RyoEngine::Vector3 settleTo_{}; //プレイヤーが立って待つ上の層の足場の位置
		RyoEngine::Vector3 diveHole_{}; //プレイヤーが飛びこむ穴の上
		Cell smashCell_{}; //ハンマーで壊すマス
		bool isSmash_ = false; //真上に穴がなくて足元をハンマーで壊すか
		float smashHoleTimer_ = -1.0f; //足元に穴があいてからの秒数で、まだならマイナス
		int32_t fallDamage_ = 0; //怒りと残り時間を反映した今回の落下ダメージ
		float upperHeight_ = 0.0f; //ボスが落ちる前の層の高さ
		float lowerHeight_ = 0.0f; //ボスが落ちた先の層の高さ
		bool isAdvanced_ = false; //層を1つ進めたか
		bool isSettled_ = false; //プレイヤーが足場に立ちなおしたか
		bool isGetUpDecided_ = false; //起き上がるか倒れたままか決めたか
		bool isBossStaysDown_ = false; //倒しきったので起き上がらない
		bool isBossRevealed_ = false; //いつものボスに戻したか
		bool isPlayerZoomStarted_ = false; //穴のふちでためてプレイヤーへ寄り始めたか
		float playerZoomTimer_ = 0.0f; //プレイヤーへ寄り始めてからの秒数
		float hitStop_ = 0.0f; //一瞬止める残りの秒数
		std::optional<float> previousTimeScale_; //止める前の時の速さ
	};
}
