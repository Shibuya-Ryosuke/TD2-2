#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include "../../Config/StageCastleConfig.h"

namespace App
{
	//お城の奥の左右の角の旗。お城の中の旗は最初から隠して、かわりにボスの顔の旗を2本立てる
	//ボスをやっつけたら、棒のまわりにくるっと回しながらぽんと大きくして、プレイヤーの顔の旗に変える
	class CastleFlags
	{
	public:
		CastleFlags() = default;
		~CastleFlags() = default;

		//モデルと親子のつながりを持つのでコピーとムーブを禁止する
		CastleFlags(const CastleFlags&) = delete;
		CastleFlags& operator=(const CastleFlags&) = delete;
		CastleFlags(CastleFlags&&) = delete;
		CastleFlags& operator=(CastleFlags&&) = delete;

		//castleの中の旗を隠し、ボスとプレイヤーの旗を2本ずつ、お城のモデルの中のpolesの棒の根もとに作る
		//お城が親につながっているときは、その親parentを渡す
		void Initialize(RyoEngine::Model& castle, RyoEngine::WorldTransform* parent = nullptr, const std::array<RyoEngine::Vector3, 2>& poles = StageCastleConfig::kFlagPoles);
		//プレイヤーの旗にするか。spinDeg度だけ棒のまわりに回して、scaleの大きさにする
		void Set(bool isPlayer, float spinDeg, float scale);
		void Place(const RyoEngine::Model& castle); //お城の置き方に合わせて旗の行列を確定する
		//index本目の旗の布のまん中のワールドの位置
		RyoEngine::Vector3 GetClothPosition(const RyoEngine::Model& castle, size_t index) const;
		//index本目の旗の顔がついている面が向いている水平のワールドの向き。顔は表と裏の両方にある
		RyoEngine::Vector3 GetClothFace(const RyoEngine::Model& castle, size_t index) const;
		void Draw();

	private:
		static constexpr size_t kFlagCount = 2; //旗の数

		RyoEngine::WorldTransform castle_; //お城と同じ置き方
		std::array<RyoEngine::Vector3, kFlagCount> polePositions_ = StageCastleConfig::kFlagPoles; //お城のモデルの中の、旗の棒の根もと
		std::array<RyoEngine::WorldTransform, kFlagCount> poles_; //旗の棒のまわりに回す所
		std::array<std::unique_ptr<RyoEngine::Model>, kFlagCount> bossFlags_; //ボスの旗
		std::array<std::unique_ptr<RyoEngine::Model>, kFlagCount> playerFlags_; //プレイヤーの旗
		bool isPlayer_ = false; //プレイヤーの旗にしているか
		float spinDeg_ = 0.0f; //棒のまわりに回した度
		float scale_ = 1.0f; //旗の大きさ
	};
}
