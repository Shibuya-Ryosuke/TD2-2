#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>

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
		void Update(const Boss& boss);
		//倒したボス以外の体と、パンチ中の拳と予告を描く
		void Draw(const Boss& boss);
		//体と拳をalphaの濃さに透かして、0なら描かない
		void SetFade(float alpha);

	private:
		void UpdateBody(const Boss& boss); //立っているか仰向けに寝ているかで体の行列を確定する
		std::unique_ptr<RyoEngine::Model> body_{}; //ボスのモデル
		std::unique_ptr<RyoEngine::Model> fist_{}; //パンチ中だけ出す箱の拳
		std::unique_ptr<RyoEngine::Model> meleeTell_{}; //足元の板の近接攻撃の予告
		std::unique_ptr<RyoEngine::Model> punchTell_{}; //前にのびる板のパンチの予告
		float breath_ = 0.0f; //寝ているときの息の時間
		std::vector<RyoEngine::Vector4> bodyColors_{}; //透かす前の体のメッシュごとの色
		std::vector<RyoEngine::BlendMode> bodyBlends_{}; //透かす前の体のメッシュごとの混ぜ方
		float fade_ = 1.0f; //体と拳の濃さで、1で透けていない

		std::vector<std::unique_ptr<RyoEngine::Model>> rushTells_{}; //突進のルートのマスに置く板
		int32_t rushTellCount_ = 0; //今描く板の数

		//突進の警告の板
		float rushTellY_ = 0.05f;       //床からの高さ
		float rushTellHeight_ = 0.035f; //板の厚さ
		float rushTellScale_ = 0.9f;    //1マスに対する板の大きさ

		//スタンプの落ちる場所が決まったあとの警告の板
		std::vector<std::unique_ptr<RyoEngine::Model>> lockedTells_{};
		int32_t lockedTellCount_ = 0; //今描く板の数
		RyoEngine::Vector4 lockedTellColor_ = { 1.0f, 0.25f, 0.25f, 1.0f }; //決まったあとの警告の色

		//飛んでいるミサイル
		std::vector<std::unique_ptr<RyoEngine::Model>> missiles_{};
		int32_t missileCount_ = 0; //今描くミサイルの数
		float missileSize_ = 0.6f; //1マスに対するミサイルの大きさ
		RyoEngine::Vector4 missileColor_ = { 0.35f, 0.35f, 0.4f, 1.0f }; //ミサイルの色

		//中央にいる間に光らせる上下左右のマス
		std::vector<std::unique_ptr<RyoEngine::Model>> hintTells_{};
		int32_t hintTellCount_ = 0; //今描く板の数
		RyoEngine::Vector4 hintColor_ = { 1.0f, 0.9f, 0.15f, 1.0f }; //光らせる色

		//槍
		std::vector<std::unique_ptr<RyoEngine::Model>> spears_{};
		int32_t spearCount_ = 0; //今描く槍の数
		RyoEngine::Vector3 spearSize_ = { 0.18f, 0.18f, 1.6f }; //槍の太さと長さ
		RyoEngine::Vector4 spearColor_ = { 0.85f, 0.75f, 0.6f, 1.0f };      //槍の色
		RyoEngine::Vector4 spearBlinkColor_ = { 1.0f, 0.3f, 0.3f, 1.0f };   //撃つ前に点滅する色
		RyoEngine::Vector4 spearReflectColor_ = { 0.4f, 0.9f, 1.0f, 1.0f }; //跳ね返した槍の色

		//突起
		std::vector<std::unique_ptr<RyoEngine::Model>> spikeTells_{};  //予告の板
		int32_t spikeTellCount_ = 0;
		std::vector<std::unique_ptr<RyoEngine::Model>> spikeBodies_{}; //突起の体
		std::vector<std::unique_ptr<RyoEngine::Model>> spikeRoofs_{};  //突起のてっぺん
		int32_t spikeCount_ = 0;
		float spikeRoofRate_ = 0.26f; //高さに対するてっぺんの割合
		RyoEngine::Vector4 spikeTellColor_ = { 1.0f, 0.55f, 0.6f, 1.0f };  //予告の色
		RyoEngine::Vector4 spikeBodyColor_ = { 0.95f, 0.78f, 0.58f, 1.0f }; //体の色
		RyoEngine::Vector4 spikeRoofColor_ = { 0.9f, 0.25f, 0.45f, 1.0f };  //てっぺんの色

		//中央の光るマスと槍と突起の行列を確定する
		void UpdateCenterJump(const Boss& boss);
		void UpdateSpike(const Boss& boss);

		//警告の板の数をcount個以上にする
		void EnsureTells(std::vector<std::unique_ptr<RyoEngine::Model>>& tells, size_t count, const RyoEngine::Vector4& color);
	};
}
