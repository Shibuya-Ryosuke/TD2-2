#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "../../Direction/Boss/BossRig.h"
#include "../../Direction/BossDefeat/DefeatEffects.h"
#include "../../Direction/BossDefeat/DizzyStars.h"
#include "../../Direction/Screen/SkipGuide.h"
#include "../../Direction/Talk/TalkBubble.h"
#include "../../Direction/Transition/TransitionCamera.h"

namespace App
{
	class Player;
	class LayerFloors;
	class Floor;
	class StageCamera;
	class GameDirection;

	//第四形態のHPが0になったボスのやられ演出
	//タコ殴りのあと座ったまま頭の上を星が回ってくらくら、ふらふら立って、体ごと旗の方を向いて見上げ、カメラは旗へパッと切り替わる、
	//ハートがたくさんはじけて旗がくるっとプレイヤーの顔に変わる、プレイヤーがわーいわーい、
	//ボスが真っ青になってセリフを言い、棒みたいに後ろへバターン、で終わる。Aで進める
	class BossDefeatShow
	{
	public:
		void Initialize(); //パーツのボスと遠近法のカメラと演出を用意する。いつものカメラを作ったあとに呼ぶ
		//feetでyawDeg度を向いて座りこんでいるボスのやられを、正面から映して始める。ボスは旗を見上げるときだけ体ごと旗の方を向く
		void Start(const RyoEngine::Vector3& feet, float yawDeg, Player& player, LayerFloors& floors);
		//1フレーム進めて、終わったらいつものカメラに戻してtrue
		bool Update(float deltaTime, LayerFloors& floors, Player& player, StageCamera& camera, GameDirection& direction);
		//やられの間に使っている遠近法のカメラで、使っていなければnullptr
		const RyoEngine::Camera* GetPerspective() const;
		void Draw(); //パーツのボスとハートを描く
		void DrawScreen(); //セリフかスキップの案内を描く

	private:
		//今の場面
		enum class Stage
		{
			None, //やられの演出をしていない
			Dizzy, //座ったまま頭の上を星が回ってくらくら
			GetUp, //ふらふら立ち上がる
			LookUp, //旗を見上げる
			Flag, //ハートがはじけて旗が変わる
			Cheer, //プレイヤーがわーいわーい
			Shock, //ほっぺに手を当ててガーン
			Fall, //棒みたいに後ろへ倒れる
			Rest, //倒れたまま見せる
		};

		void SetStage(Stage stage); //場面を変えて、カメラを切り替える場面ならすぐ合わせる
		void UpdateBoss(float deltaTime, LayerFloors& floors, GameDirection& direction); //場面ごとのボスの姿勢とシェーダー
		void UpdateFlag(LayerFloors& floors, GameDirection& direction); //ハートと旗の入れかわり
		void UpdatePlayer(Player& player); //わーいわーいと跳ねる
		void MakeShot(const Player& player, RyoEngine::Vector3& eye, RyoEngine::Vector3& target) const; //今の場面のカメラ
		void ApplyCamera(float deltaTime, const Player& player, const GameDirection& direction); //カメラを目当てへ寄せる
		RyoEngine::Vector3 GetBossShotEye() const; //ボスを正面から映すカメラの位置
		void SetCameraBounds(const Floor& floor); //カメラを寄せておく、床のふちより少し内側の範囲を決める
		RyoEngine::Vector3 ClampEye(const RyoEngine::Vector3& eye) const; //旗の場面でなければ、柵が間に入らないようにカメラを床の内側へ寄せる
		void ChooseFlag(LayerFloors& floors); //カメラから近い方の旗と、その顔の面の向きを選ぶ
		void Finish(LayerFloors& floors, Player& player, StageCamera& camera); //旗を変えきり、いつものカメラに戻す

		BossRig rig_; //やられるパーツのボス
		DefeatEffects effects_; //火花と煙とハートとキラキラと画面
		DizzyStars stars_; //くらくらの間に頭の上を回る星
		SkipGuide skipGuide_; //「Aボタンでスキップ」
		TalkBubble bossTalk_; //真っ青になったボスのセリフ
		TransitionCamera* perspective_ = nullptr; //やられの間だけ使う遠近法のカメラで、持ち主はCameraManager
		uint32_t perspectiveIndex_ = 0; //遠近法のカメラの番号
		uint32_t stageIndex_ = 0; //いつものカメラの番号
		Stage stage_ = Stage::None;
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		float time_ = 0.0f; //やられが始まってからの秒数
		bool isChimePlaying_ = false; //チーンを鳴らしていて、まだ止めていないか
		RyoEngine::Vector3 feet_{}; //ボスの足元
		RyoEngine::Vector3 forward_{}; //ボスの正面で、プレイヤーの方
		float yawDeg_ = 0.0f; //ボスの今の向きの度
		float faceYawDeg_ = 0.0f; //座りこんでいた向きの度で、旗を見上げるとき以外はこの向き
		float flagYawDeg_ = 0.0f; //見上げる旗の方の向きの度
		RyoEngine::Vector3 playerFeet_{}; //プレイヤーの足元
		RyoEngine::Vector3 flag_{}; //見上げる旗の布のまん中
		RyoEngine::Vector3 flagFace_{}; //見る旗の顔の面が向いている水平の向き
		RyoEngine::Vector3 eye_{}; //カメラの今の位置
		RyoEngine::Vector3 target_{}; //カメラの今の見る所
		RyoEngine::Vector3 eyeMin_{}; //カメラを寄せておく範囲の小さい方の角
		RyoEngine::Vector3 eyeMax_{}; //カメラを寄せておく範囲の大きい方の角
		BossPose pose_{}; //今のボスの姿勢
		BossPose from_{}; //場面が変わったときのボスの姿勢
		float pale_ = 0.0f; //真っ青の割合
		int32_t heartCount_ = 0; //旗の場面ではじけさせたハートの回数
		bool isSwapped_ = false; //旗を変え始めたか
		int32_t jumpCount_ = 0; //わーいで跳ね始めた回数
		bool isLanded_ = false; //倒れて床に当たったか
		bool isStarted_ = false; //やられが始まったか
	};
}
