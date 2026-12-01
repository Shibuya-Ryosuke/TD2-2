#pragma once
#include <RyoEngine.h>
#include "../../Object/Player/Rig/PlayerRig.h"

namespace App
{
	//タイトルで呼吸して待ち、スタートで雲の道をスキップして、つまずいてうつ伏せにばたっとこけ、足元の雲が薄れて落ちるプレイヤー
	class TitleDrop
	{
	public:
		TitleDrop() = default;
		~TitleDrop() = default;

		//モデルを持つのでコピーを禁止する
		TitleDrop(const TitleDrop&) = delete;
		TitleDrop& operator=(const TitleDrop&) = delete;
		TitleDrop(TitleDrop&&) = delete;
		TitleDrop& operator=(TitleDrop&&) = delete;

		void Initialize(); //プレイヤーを作って、雲の道の先へ歩く向きを決める
		void Update(float deltaTime); //呼吸か、スタートしてから落ちるまでを1フレーム進める
		void Draw();

		//雲の道を歩き始める
		void Start();
		bool IsStarted() const { return isStarted_; }
		//スタートしてからの秒数
		float GetStartTime() const { return startTimer_; }
		//雲が薄れ始める秒数
		static float GetFadeStartTime();
		//落ち始める秒数
		static float GetFallStartTime();
		//プレイヤーの足元のワールドの位置
		const RyoEngine::Vector3& GetFeet() const { return feet_; }
		//雲の道を歩く水平な向き
		const RyoEngine::Vector3& GetWalkDirection() const { return walkDirection_; }
		//ばたっと倒れて雲に穴があく所
		RyoEngine::Vector3 GetHoleCenter() const;
		//今の雲の穴の半径
		float GetHoleRadius() const;

	private:
		RigPose MakePose(float& yaw) const; //今の流れの姿勢と向き
		void UpdateFeet(float deltaTime); //歩く、つんのめる、落ちる足元

		PlayerRig rig_; //プレイヤー
		RyoEngine::Vector3 feet_{}; //プレイヤーの足元
		RyoEngine::Vector3 walkDirection_ = { 0.0f, 0.0f, 1.0f }; //雲の道を歩く水平な向き
		float idleYaw_ = 0.0f; //待っているときに向く度
		float walkYaw_ = 0.0f; //歩く向きの度
		float playerVelocityY_ = 0.0f;
		float timer_ = 0.0f; //始まってからの秒数
		float startTimer_ = 0.0f; //スタートしてからの秒数
		bool isStarted_ = false;
	};
}
