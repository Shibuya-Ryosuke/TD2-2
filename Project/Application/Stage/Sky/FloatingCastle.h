#pragma once
#include <RyoEngine.h>
#include <memory>
#include <span>
#include <vector>
#include "../../Config/CastleConfig.h"
#include "../Floor/CastleFlags.h"

namespace App
{
	//奥の空に雲をまとってふわふわ浮かぶ積み木のお城で、クリアでは爆発の光の中で消える
	//お城の中の旗はボスの顔の旗にして、クリアのときだけプレイヤーの顔の旗に変える
	class FloatingCastle
	{
	public:
		FloatingCastle() = default;
		~FloatingCastle() = default;

		//モデルと親子のつながりを持つのでコピーを禁止する
		FloatingCastle(const FloatingCastle&) = delete;
		FloatingCastle& operator=(const FloatingCastle&) = delete;
		FloatingCastle(FloatingCastle&&) = delete;
		FloatingCastle& operator=(FloatingCastle&&) = delete;

		//お城とcloudsの雲のモデルを作って置き方の位置につなぎ、最初の位置で行列を確定する
		void Initialize(const CastleConfig::Placement& placement, std::span<const CastleConfig::CastleCloud> clouds = CastleConfig::kClouds);
		//お城と雲をふわふわ上下させて、消えたら雲を外へ流す
		void Update(float deltaTime);
		//お城と雲を描く
		void Draw();

		//お城を消して、下の雲を外へ流し始める
		void Vanish();
		//消えたか
		bool IsVanished() const { return vanishTime_ >= 0.0f; }
		//お城のまん中のワールドの位置
		RyoEngine::Vector3 GetCenter() const;
		//プレイヤーの顔の旗にするか。クリアのときだけtrueにする
		void SetPlayerFlag(bool isPlayer) { flags_.Set(isPlayer, 0.0f, 1.0f); }
		//お城の高さのワールドの長さ
		float GetHeight() const { return CastleConfig::kHeight * placement_.scale; }

	private:
		CastleConfig::Placement placement_{}; //置き方
		RyoEngine::WorldTransform group_; //お城と雲をまとめてふわふわさせる親
		RyoEngine::WorldTransform scaled_; //お城と雲の大きさ
		RyoEngine::WorldTransform turn_; //お城の向き
		std::unique_ptr<RyoEngine::Model> castle_{}; //積み木のお城
		CastleFlags flags_; //お城の奥の左右の角の旗で、ふだんはボスの顔、クリアのときはプレイヤーの顔
		std::vector<CastleConfig::CastleCloud> spots_; //お城の下の雲の置き方
		std::vector<std::unique_ptr<RyoEngine::Model>> clouds_; //お城の下の雲
		float time_ = 0.0f; //ふわふわの時間
		float vanishTime_ = -1.0f; //消えてからの秒数で、マイナスは消えていない
	};
}
