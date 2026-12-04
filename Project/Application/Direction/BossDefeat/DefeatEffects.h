#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "../Player/HeartBurst.h"

namespace App
{
	//ボスのやられ演出の湯気と土ぼこりとキラキラとたくさんのハートと、画面のピンクのふんわりと白い光
	class DefeatEffects
	{
	public:
		void Initialize(); //パーティクルとハートと画面のポストエフェクトを用意する
		void Steam(const RyoEngine::Vector3& position); //ぜぇぜぇ吐いたときに頭からうすい湯気
		void Dust(const RyoEngine::Vector3& position); //倒れて床に当たった所から土ぼこり
		void Hearts(const RyoEngine::Vector3& position); //ハートをたくさんはじけさせる
		void Sparkle(const RyoEngine::Vector3& position); //キラキラをはじけさせる
		void Flash(float power) { flash_ = std::max(flash_, power); } //画面を白く光らせて、だんだん消す
		void SetPink(bool isPink) { isPink_ = isPink; } //画面のまわりをピンクにふんわりさせるか
		void Update(float deltaTime); //ハートと画面を進める
		void End(); //画面のポストエフェクトを止める
		void Draw(); //ハートを描く

	private:
		HeartBurst hearts_; //はじけるハート
		uint32_t screen_ = 0; //画面のポストエフェクトの番号
		bool isPink_ = false; //ピンクのふんわりを出すか
		float pink_ = 0.0f; //今のピンクの強さ
		float flash_ = 0.0f; //今の白い光の強さ
	};
}
