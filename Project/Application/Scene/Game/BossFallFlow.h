#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <optional>
#include "BossFallCamera.h"
#include "DescentSequence.h"
#include "GamePhase.h"
#include "PlayerSpring.h"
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

	//ボスが落ちて尻もちをつき、プレイヤーがチュートリアルのばねのようにボヨン！と高く飛んで、飛んでいる間に上の層が足元からガラガラ崩れ、下の層の着地点へ尻もちで着いて、ボスが起き上がるまでの流れ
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
		//プレイヤーがボヨン！と飛んで下の層へ向かっている間か
		bool IsPlayerFalling() const { return spring_.IsFlying(); }
		//パーツのボスとダメージの演出を描く
		//isBossVisibleならパーツのボスを描く。isNumberShownがfalseの場面切り替えの間は、ダメージの式と数字を出さない
		void Draw(bool isBossVisible, bool isNumberShown)
		{
			if (isBossVisible)
			{
				show_.Draw();
			}
			damage_.Draw(isNumberShown);
		}
		void HideBoss() { show_.Hide(); } //やられの演出に任せるので、パーツのボスを隠す
		void ClearDamage() { damage_.Clear(); } //ダメージの数字とかけらと星をすぐに消す
		void SetTimerClock(const UiRect& rect) { damage_.SetClockSource(rect); } //上のタイマーが画面のrectの所に出ている
		void SetDefenseShield(const UiRect& rect) { damage_.SetShieldSource(rect); } //右下の防御低下ゲージの盾が画面のrectの所に出ている
		bool ConsumeShieldLaunch() { return damage_.ConsumeShieldLaunch(); } //防御低下ゲージから盾が飛び出したフレームならtrueを返して忘れる
		bool IsTimerHeld() const { return isTimerHeld_; } //上のタイマーを落とし始めの秒数のまま出しておくか
		bool IsBossShown() const { return show_.IsShown(); } //パーツのボスが見えているか
		float GetBossYawDeg() const { return show_.GetYawDeg(); } //パーツのボスの今の向きの度
		void SetSeatedBowed(bool isBowed) { show_.SetBowed(isBowed); } //座りこんだボスを前へうなだれさせるか
		//座りこんだボスの、首の関節から見たlocalの所
		RyoEngine::Vector3 GetSeatedHeadPoint(const RyoEngine::Vector3& local) const { return show_.GetHeadPoint(local); }
		//エディタから直接座りこむ形態にしたときも、同じ尻もちの姿勢を使う
		void BeginSeated(const RyoEngine::Vector3& feet, const StageCamera& camera);
		void UpdateSeated(float deltaTime, const StageCamera& camera);
		void HitSeated(int32_t damage);
		const RyoEngine::Vector3& GetBossFeet() const { return show_.GetFeet(); } //パーツのボスの足元
		//パーツのボスを怒りの強さlevelとプンプンpuffで赤くする
		void SetAnger(float level, float puff) { show_.SetAnger(level, puff); }
		//パーツのボスの体のふちを、形態ごとの強さrimと色rimColorで光らせる
		void SetGlow(float rim, const RyoEngine::Vector3& rimColor) { show_.SetGlow(rim, rimColor); }
		//パーツのボスにつやつやのコーティングの値を渡す
		void SetCoat(float packed) { show_.SetCoat(packed); }
		//座りこんだボスを、squashだけむぎゅっとつぶして白く光らせる。剥がれる演出のピキッやぷるぷるに使う
		void PokeSeated(float squash);
		//座りこんだボスを、ぜぇぜぇとwalkTime秒でgoalまで歩かせて、どすんと座りこませる
		void WalkSeated(const RyoEngine::Vector3& goal, float walkTime) { show_.BeginTrudge(goal, walkTime); }
		bool IsSeatedWalking() const { return show_.IsTrudging(); } //座りこむ所へ歩いているか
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
			Dive, //足場ごとぐっと沈んでボヨン！と高く飛び、上の層が足元から崩れていき、寄ったカメラのまま下の層の着地点へ尻もちで着く
			Land, //尻もちをついたのを少し見せる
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
		void UpdateWiden(LayerFloors& floors, Player& player, StageCamera& camera); //引いてタイルを戻し、引ききったらばねで飛ぶ準備をする
		void FocusPlayer(float deltaTime, const RyoEngine::Vector3& feet, StageCamera& camera); //ためてから飛んでいく間にプレイヤーへ寄る
		void CollapseTop(LayerFloors& floors, const RyoEngine::Vector3& takeoff) const; //上の層の床を全部、飛び立った足場から近い順に崩す予定にする
		void UpdateDive(float deltaTime, LayerFloors& floors, Player& player, const Boss& boss, StageCamera& camera, GameDirection& direction); //ばねで飛んで下の層へ尻もちで着く
		void UpdateLand(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera); //着地を見せながら上の層の崩れを進め、そのあと上の層を消す
		void UpdateGetUp(LayerFloors& floors, Boss& boss, StageCamera& camera, Result& result); //起き上がってカメラを戻す

		GamePhase phase_ = GamePhase::Battle;
		Stage stage_ = Stage::ZoomIn;
		float stageTimer_ = 0.0f; //今の段階に入ってからの秒数
		DescentSequence descent_; //ボスが下の層へ落ちる動き
		PlayerSpring spring_; //プレイヤーがばねで飛んで下の層へ着く動き
		BossFallShow show_; //パーツに分けたボスの動き
		BossDamageShow damage_; //落下ダメージの数字と星と積み木のかけら
		BossFallCamera camera_; //映し方のつなぎ
		RyoEngine::Vector3 bossLanding_{}; //ボスが着く下の層の位置
		RyoEngine::Vector3 playerLanding_{}; //下の層でプレイヤーが着地する位置
		bool avoidPerimeterLanding_ = false; //外周に突起が出る層では真下の外周にも着地しない
		RyoEngine::Vector3 settleFrom_{}; //ボスが落ち始めたときのプレイヤーの位置
		RyoEngine::Vector3 settleTo_{}; //プレイヤーが立って待つ上の層の足場の位置
		int32_t fallDamage_ = 0; //怒りの倍率をかけた今回の落下ダメージで、残り時間のボーナスも入っている
		int32_t timeBonus_ = 0; //今回の落下ダメージのうち、残り時間のボーナスの分
		int32_t rateHundredths_ = 100; //今回の落下ダメージにかけた防御低下の倍率を100倍したもので、式に小数2けたで見せる
		bool isTimerHeld_ = false; //ボーナスの時計が飛び出すまで、上のタイマーを出しておくか
		float upperHeight_ = 0.0f; //ボスが落ちる前の層の高さ
		float lowerHeight_ = 0.0f; //ボスが落ちた先の層の高さ
		bool isAdvanced_ = false; //層を1つ進めたか
		bool isSettled_ = false; //プレイヤーが足場に立ちなおしたか
		bool isGetUpDecided_ = false; //起き上がるか倒れたままか決めたか
		bool isBossStaysDown_ = false; //倒しきったので起き上がらない
		bool isBossRevealed_ = false; //いつものボスに戻したか
		bool isPlayerZoomStarted_ = false; //ためてプレイヤーへ寄り始めたか
		float playerZoomTimer_ = 0.0f; //プレイヤーへ寄り始めてからの秒数
		float hitStop_ = 0.0f; //一瞬止める残りの秒数
		std::optional<float> previousTimeScale_; //止める前の時の速さ
		int32_t seatedHitCount_ = 0; //タコ殴りで叩かれた数で、音を交互にするのに使う
	};
}
