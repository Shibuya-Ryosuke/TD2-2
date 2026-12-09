#pragma once
#include <RyoEngine.h>
#include <memory>
#include "ClearBoss.h"
#include "../../Config/ClearConfig.h"
#include "../../Direction/Showcase/BlastRings.h"
#include "../../Direction/Showcase/CastleDebris.h"
#include "../../Direction/Showcase/FlatShadow.h"
#include "../../Direction/Showcase/HeartBlast.h"
#include "../../Direction/Showcase/ScreenFlash.h"
#include "../../Object/Player/Player.h"
#include "../../Object/Player/Rig/PlayerRig.h"

namespace App
{
	class FloatingCastle;

	//クリアでプレイヤーが倒れたボスをゴルフスイングでお城へかっ飛ばし、くるっと回ってギャルピースを決めた瞬間にボスがお城に当たって、炎のハートの大爆発と積み木が飛び散り、お城が消える流れ
	class ClearShow
	{
	public:
		ClearShow() = default;
		~ClearShow() = default;

		//モデルを持つのでコピーを禁止する
		ClearShow(const ClearShow&) = delete;
		ClearShow& operator=(const ClearShow&) = delete;
		ClearShow(ClearShow&&) = delete;
		ClearShow& operator=(ClearShow&&) = delete;

		//パーツとglbのプレイヤーとハンマーとボスと爆発を作って、ボスを飛ばす先のお城をつなぐ
		void Initialize(FloatingCastle& castle);
		void Update(float deltaTime); //流れを1フレーム進める
		void Draw();

		//今の映し方のカメラの位置と見る所
		void GetShot(RyoEngine::Vector3& eye, RyoEngine::Vector3& target) const;
		//爆発が落ち着いてタイトルへ戻るメニューを出せるか
		bool IsFinished() const;
		bool HasBlasted() const { return blastTime_ >= 0.0f; }

	private:
		//流れの区切りの秒数
		static constexpr float kAddressStart = ClearConfig::kWalkTime;
		static constexpr float kBackswingStart = kAddressStart + ClearConfig::kAddressTime;
		static constexpr float kDownswingStart = kBackswingStart + ClearConfig::kBackswingTime;
		static constexpr float kImpact = kDownswingStart + ClearConfig::kDownswingTime;
		static constexpr float kSpinStart = kImpact + ClearConfig::kSlowTime + ClearConfig::kFollowHoldTime;
		static constexpr float kPoseStart = kSpinStart + ClearConfig::kSpinTime;
		static constexpr float kArrive = kPoseStart + ClearConfig::kPoseDuration;

		RigPose MakePose(float& yaw, RyoEngine::Vector3& feet) const; //今の流れのパーツの姿勢と向きと足元
		void UpdateHammer(); //右手のハンマーの行列を確定する
		void UpdateEvents(float before); //当たる、入れかえる、ポーズ、爆発、お城が消えるを起こす
		void Hit(); //カキーンで止めて揺らし、ボスをかっ飛ばす
		void Blast(); //ポーズが決まった瞬間にボスがお城に当たって、ハートの大爆発と積み木
		void StartShake(float power, float time); //カメラを揺らし始める
		RyoEngine::Vector3 GetAddressForward() const; //ボスの方を向いた水平な向き
		float GetSpinRatio() const; //くるっと回る向きの進み具合
		float GetSwapRatio() const; //カメラに背中を向けた向きの進み具合
		float GetGalYaw() const; //ギャルピースでカメラの方を向く度
		float GetWalkYaw() const; //スキップで来るときに向く度

		PlayerRig rig_; //ゴルフスイングまでのパーツのプレイヤー
		std::unique_ptr<RyoEngine::Model> hammer_{}; //右手に持つハンマー
		Player player_; //ギャルピースをするglbのプレイヤー
		FlatShadow flatShadow_; //プレイヤーの体の形の影を、床にだけ落とす
		ClearBoss boss_; //倒れていて、お城へ飛んでいくボス
		HeartBlast blast_; //お城のハートの大爆発
		BlastRings rings_; //カキーンの金の輪と爆発の虹の輪
		ScreenFlash flash_; //爆発の瞬間の白いフラッシュ
		CastleDebris debris_; //爆発でお城から飛び散る積み木
		FloatingCastle* castle_ = nullptr; //持ち主はClear
		float timer_ = 0.0f; //当たって止まる間は進まず、ゆっくりの間はゆっくり進む流れの秒数
		float hitStop_ = 0.0f; //当たって止まる残り
		float shake_ = 0.0f; //カメラの揺れの残り
		float shakeTime_ = 1.0f; //今の揺れの長さ
		float shakePower_ = 0.0f; //今の揺れの強さ
		float blastTime_ = -1.0f; //爆発した流れの秒数で、マイナスはまだ
		bool isSwapped_ = false; //glbのプレイヤーに入れかえたか
		bool isPosing_ = false; //ギャルピースを始めたか
	};
}
