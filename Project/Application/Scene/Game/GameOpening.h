#pragma once
#include <RyoEngine.h>
#include "../../Direction/BossEntrance/BossEntrance.h"
#include "../../Direction/Screen/CloudCover.h"
#include "../../Direction/Screen/SkipGuide.h"

namespace App
{
	class Player;
	class Floor;
	class StageCamera;
	class GameDirection;

	//ゲームの始まり。チュートリアルから雲を抜けて落ちてきたプレイヤーが尻もちで着地し、ボスが登場して威嚇、
	//プレイヤーがビクッと驚いて構え、いつものカメラに戻る。ボスの登場からはAで飛ばせる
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

		void Initialize(); //ボスの登場と雲の白とスキップの案内を用意する
		//landingの上からプレイヤーを落とし始め、bossFeetでyawDeg度を向いて登場するボスを用意する
		void Begin(Player& player, const RyoEngine::Vector3& landing, const RyoEngine::Vector3& bossFeet, float yawDeg, StageCamera& camera);
		//1フレーム進めて、いつものカメラに戻りきったらtrue
		bool Update(float deltaTime, Floor& floor, Player& player, StageCamera& camera, GameDirection& direction);
		bool IsFalling() const { return stage_ == Stage::FallIn; } //雲を抜けて落ちているか
		void Draw(); //登場するボスを描く
		void DrawScreen(); //雲の白とスキップの案内を描く

	private:
		//今の場面
		enum class Stage
		{
			None, //始まりの演出をしていない
			FallIn, //雲を抜けて落ちてくる
			Sit, //尻もちをついている
			Entrance, //ボスが登場する
			Startle, //プレイヤーが驚いて構える
			Return, //いつものカメラに戻る
		};

		void SetStage(Stage stage); //場面を変える
		void Finish(Player& player, StageCamera& camera); //登場しきって立ち、いつものカメラにする
		//今の場面で映したい所と広さと傾き
		void MakeShot(const Player& player, RyoEngine::Vector3& target, float& ortho, float& pitch, float& speed) const;
		void ApplyCamera(float deltaTime, const Player& player, StageCamera& camera); //映し方を目当てへ寄せる

		BossEntrance entrance_; //ボスの登場
		CloudCover cover_; //雲を抜ける白
		SkipGuide skipGuide_; //「Aボタンでスキップ」
		Stage stage_ = Stage::None;
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		float spin_ = 0.0f; //じたばた落ちながら回った度
		RyoEngine::Vector3 landing_{}; //プレイヤーが着地する所
		RyoEngine::Vector3 bossFeet_{}; //ボスが登場する所
		float yawDeg_ = 0.0f; //登場するボスが向く度数
		float floorHeight_ = 0.0f; //床の高さ
		RyoEngine::Vector3 focus_{}; //今映しているまん中
		float ortho_ = 0.0f; //今の映す広さ
		float pitch_ = 0.0f; //今の縦の傾き
	};
}
