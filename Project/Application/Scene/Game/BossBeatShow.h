#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include "../../Direction/Boss/EdgeSparkle.h"
#include "../../Direction/Showcase/ScreenFlash.h"

namespace App
{
	class StageCamera;

	//座りこんだボスのコーティングが剥がれる演出と、タコ殴りの最後の1発のフィニッシュの、時間とカメラと白いフラッシュ
	class BossBeatShow
	{
	public:
		BossBeatShow() = default;
		~BossBeatShow() = default;

		//ポストエフェクトを持つのでコピーとムーブを禁止する
		BossBeatShow(const BossBeatShow&) = delete;
		BossBeatShow& operator=(const BossBeatShow&) = delete;
		BossBeatShow(BossBeatShow&&) = delete;
		BossBeatShow& operator=(BossBeatShow&&) = delete;

		//剥がれる演出の1フレームで起きたこと
		struct BreakStep
		{
			float crack = 0.0f; //ひびの割合
			bool isPoke = false; //ひびが走ってピキッとなった
			bool isBreakNow = false; //パリーンと割れた
			bool isTremble = false; //割れたあと「え…」とぷるぷるした
			bool isDone = false; //カメラが戻ってタコ殴りを始められる
		};

		void Initialize(); //白いフラッシュと画面のふちのキラキラを用意する
		void BeginBreak(const RyoEngine::Vector3& focus); //focusのボスへ寄って、コーティングが剥がれる演出を始める
		BreakStep UpdateBreak(float deltaTime, StageCamera& camera); //剥がれる演出を進める
		void BeginFinish(const RyoEngine::Vector3& focus); //最後の1発で、白く光ってスローにし、focusへ寄り始める
		bool UpdateFinish(float deltaTime, StageCamera& camera); //フィニッシュを進めて、やられ演出へ移る時ならtrue
		float GetTimeRate() const; //フィニッシュの間はスローの時の速さ、そのほかは1
		void UpdateFlash(float deltaTime); //白いフラッシュと画面のふちのキラキラを消していく
		void ResetHits() { hitCount_ = 0; } //タコ殴りの回数を0にもどす
		//1発叩いて回数を数え、画面のふちを光らせる。isFinishなら最後の1発で虹色に長く光らせる
		void CountHit(bool isFinish);
		float GetHitHue() const; //今の1発のパステルの色相
		float GetHitRate() const; //今の1発で粒を1発目の何倍出すか
		float GetHitShake() const; //今の1発で画面を揺らす強さ

	private:
		//今の演出
		enum class Mode
		{
			None, //何もしていない
			Break, //コーティングが剥がれる
			Finish, //最後の1発
		};

		void Zoom(StageCamera& camera, float zoom, float rate) const; //いつもの映し方からfocusへzoomの広さで寄る割合rateにする

		ScreenFlash flash_; //パリーンと最後の1発の白いフラッシュ
		EdgeSparkle edge_; //叩いたときの画面のふちのキラキラ
		int32_t hitCount_ = 0; //タコ殴りで叩いた回数
		Mode mode_ = Mode::None;
		RyoEngine::Vector3 focus_{}; //寄る所
		float timer_ = 0.0f; //始まってからの秒数
		float pokeTimer_ = 0.0f; //次のピキッかぷるぷるまでの秒数
		bool isBroken_ = false; //パリーンと割れたか
	};
}
