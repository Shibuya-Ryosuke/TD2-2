#pragma once
#include <RyoEngine.h>
#include <functional>
#include <map>
#include <memory>
#include <utility>
#include <vector>
#include "../../Direction/Boss/BossMotion.h"
#include "../../Direction/Boss/BossClipBody.h"
#include "../../Direction/Boss/BossClipMotion.h"
#include "../../Direction/Boss/BossFormLook.h"
#include "../../Direction/Boss/BossFacing.h"
#include "../../Direction/Boss/BossRig.h"
#include "../../Direction/Boss/WarningArea.h"
#include "../../Direction/Boss/WarningMark.h"
#include "../../Direction/Boss/ShotTrail.h"

namespace App
{
	class Boss;

	//ボスの体と拳と攻撃の予告のモデルをボスの状態に合わせて置く
	class BossView
	{
	public:
		BossView() = default;
		~BossView() = default;

		BossView(const BossView&) = delete;
		BossView& operator=(const BossView&) = delete;

		//mtlの色のままのボスのモデルと拳と予告を作る
		void Initialize();
		//調整する値をParamEditorに登録する
		void RegisterParams();
		//ボスの位置と向きと攻撃に合わせて行列を確定する
		void Update(const Boss& boss, const RyoEngine::Vector3& playerFeet, const RyoEngine::Vector3& viewForward);
		//倒したボス以外の体と、パンチ中の拳と予告を描く
		void Draw(const Boss& boss);
		//体と拳をalphaの濃さに透かして、0なら描かない
		void SetFade(float alpha);
		//怒りの強さlevelとプンプンpuffで体を赤くする
		void SetAnger(float level, float puff);
		//形態が変わる演出で体に足す、つぶれと震えと白さとふちの光
		void SetFormLook(const BossFormLook& look);
		//攻撃や待機のときに体を向けるプレイヤーの足元
		void SetLookTarget(const RyoEngine::Vector3& target) { facing_.SetTarget(target); }
		float GetShownYawDeg() const { return facing_.GetYawDeg(); } //今描いている体の向き
		//つやつやのコーティングの値をパーツとglbのボスに渡す
		void SetCoat(float packed);
		void SetSpikeSink(bool isSinking) { isSpikeSinking_ = isSinking; } //trueのあいだ突起を床へひっこめる
		//点を中心にした広さのものがマップの柵やお城の壁に重なっているかを調べる関数で、重なった槍やミサイルを透かす
		void SetFenceCheck(std::function<bool(const RyoEngine::Vector3&, float)> check) { fenceCheck_ = std::move(check); }
		//やられ演出でほかの見た目を止めている間も、突起をひっこめ、ミサイルと槍をうすくして消していく
		void UpdateSpikeSink(const Boss& boss, const RyoEngine::Vector3& playerFeet, const RyoEngine::Vector3& viewForward);

	private:
		void UpdateBody(const Boss& boss); //動きに合わせてパーツのボスの行列を確定する
		BossRig rig_{}; //6つのパーツに分けたボス
		BossMotion motion_{}; //パーツのボスの動き
		BossClipBody clipBody_{}; //アニメーションつきのglbのボスで、BossClipConfig::kEnabledなら戦闘中はこちらを描く
		BossClipMotion clipMotion_{}; //glbのボスで見せるアニメーションと秒
		WarningArea warnings_{}; //床に描く攻撃の警告の範囲
		WarningMark warningMarks_{}; //警告の範囲の上に浮かべるビックリマーク
		ShotTrail shotTrail_; //飛んでいるミサイルと槍の後ろの光の尾
		float rushFinalWarningTime_ = 0.6f; //突進のためが残りこの秒数になったらビックリマークを点滅させる
		float fade_ = 1.0f; //体と拳の濃さで、1で透けていない
		BossFormLook formLook_{}; //形態が変わる演出で体に足す見た目
		BossFacing facing_{}; //攻撃や待機のときにプレイヤーの方へくるっと回す見た目の向き

		//突進の警告の板
		float rushTellY_ = 0.05f;       //床からの高さ
		float rushTellHeight_ = 0.035f; //板の厚さ
		float rushTellScale_ = 0.9f;    //1マスに対する板の大きさ

		//スタンプの落ちる場所が決まったあとの警告
		RyoEngine::Vector4 lockedTellColor_ = { 1.0f, 0.25f, 0.25f, 1.0f }; //決まったあとの警告の色

		//飛んでいるミサイル
		std::vector<std::unique_ptr<RyoEngine::Model>> missiles_{};
		int32_t missileCount_ = 0; //今描くミサイルの数
		float missileSize_ = 0.6f; //1マスに対するミサイルの大きさ
		RyoEngine::Vector4 missileColor_ = { 1.0f, 0.45f, 0.1f, 1.0f }; //ミサイルの色で、こいオレンジ

		//槍
		std::vector<std::unique_ptr<RyoEngine::Model>> spears_{};
		std::vector<std::unique_ptr<RyoEngine::Model>> spearTips_{}; //槍の先端で回る赤い三角
		int32_t spearCount_ = 0; //今描く槍の数
		float spearTipRoll_ = 0.0f;
		RyoEngine::Vector3 spearSize_ = { 0.18f, 0.18f, 1.6f }; //槍の太さと長さ
		RyoEngine::Vector4 spearColor_ = { 0.45f, 0.85f, 1.0f, 1.0f };      //槍の色で、水色
		RyoEngine::Vector4 spearBlinkColor_ = { 1.0f, 0.3f, 0.3f, 1.0f };   //撃つ前に点滅する色
		RyoEngine::Vector4 spearReflectColor_ = { 0.45f, 1.0f, 0.5f, 1.0f }; //跳ね返した槍の色で、水色の槍と見分ける緑

		//突起
		std::vector<std::unique_ptr<RyoEngine::Model>> spikeBodies_{}; //突起の体
		std::vector<uint32_t> spikeBodyTextures_; //突起の体に使う色違いの画像
		std::vector<std::unique_ptr<RyoEngine::Model>> spikeRoofs_{};  //突起のてっぺん
		std::map<std::pair<int32_t, int32_t>, float> spikeAlphas_; //突起の濃さをマスごとに持つ
		int32_t spikeCount_ = 0;
		std::vector<RyoEngine::Vector4> spearBaseColors_; //槍ごとの、すけすけにする前の色
		bool isSpikeSinking_ = false; //プレイヤーがやられて突起をひっこめているか
		std::function<bool(const RyoEngine::Vector3&, float)> fenceCheck_{}; //マップの柵やお城の壁に重なっているかを調べる関数
		bool TouchesFence(const RyoEngine::Vector3& point, float halfSize) const { return fenceCheck_ && fenceCheck_(point, halfSize); }
		float spikeSink_ = 0.0f; //突起がひっこんだ割合で、1で床の中
		float spikeRoofRate_ = 0.26f; //高さに対するてっぺんの割合
		RyoEngine::Vector4 spikeTellColor_ = { 1.0f, 0.55f, 0.6f, 1.0f };  //予告の色
		RyoEngine::Vector4 spikeBodyColor_ = { 1.0f, 1.0f, 1.0f, 1.0f }; //体の画像にかける色
		RyoEngine::Vector4 spikeRoofColor_ = { 1.0f, 1.0f, 1.0f, 1.0f }; //てっぺんの画像にかける色

		//中央の光るマスと槍と突起の行列を確定する
		void UpdateCenterJump(const Boss& boss);
		void UpdateSpike(const Boss& boss, const RyoEngine::Vector3& playerFeet, const RyoEngine::Vector3& viewForward);

		//警告の板の数をcount個以上にする
		void EnsureTells(std::vector<std::unique_ptr<RyoEngine::Model>>& tells, size_t count, const RyoEngine::Vector4& color,
			const char* texturePath = nullptr, const char* modelPath = nullptr);
	};
}
