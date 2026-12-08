#pragma once
#include <cstdint>
#include "Screen/DamageFlash.h"
#include "Screen/DiveBlur.h"
#include "Screen/FallLines.h"
#include "Screen/ScreenShake.h"
#include "Boss/CastleRubble.h"
#include "Player/FootDust.h"

namespace App
{
	class PlayerHealth;
	class Player;
	class Boss;
	class Floor;
	class StageCamera;

	//ゲームシーンの画面の演出と揺れと着地のぷるるんをまとめる
	class GameDirection
	{
	public:
		GameDirection() = default;
		~GameDirection() = default;

		GameDirection(const GameDirection&) = delete;
		GameDirection& operator=(const GameDirection&) = delete;

		void Initialize(const StageCamera* camera); //ポストエフェクトとお城のがれきを用意して、がれきを降らせる画面のカメラを覚える
		//HPと落ちているかと着地を見て演出を進める
		void Update(const PlayerHealth& health, bool isFalling, const Player& player, const Boss& boss, Floor& floor);

		//ボスが落ちた穴へ飛びこんで落ちている間か。trueの間はまん中だけ残して外をぼかす
		void SetDiving(bool isDiving) { isDiving_ = isDiving; }
		//画面を揺らす
		void Shake(float power) { shake_.Play(power); }
		//足場を壊した＝ボスのお城を壊したので、怒りの段階が上がったときだけ、ハンマーが当たるころに怒りの強さlevelに合わせてがれきを降らせて揺らす
		void OnFloorBroken(float level);
		//怒りの強さlevelのお城のいわなだれを今すぐ起こして揺らす
		void StartRockslide(float level) { rubbleTimer_ = 0.0f; rubbleLevel_ = level; }
		void DrawBackground(); //床より奥に降るがれきを描く
		void DrawFront(); //キャラより後に、歩いた足もとのほこりを描く
		//このフレームにカメラをずらす分
		const RyoEngine::Vector3& GetShakeOffset() const { return shakeOffset_; }

	private:
		DamageFlash damage_;
		DiveBlur diveBlur_; //飛びこんで落ちる間のぼかしで、落ちる線より先にかける
		FallLines fallLines_;
		ScreenShake shake_;
		CastleRubble rubble_; //床のふちの外をなだれ落ちるお城のがれき
		FootDust footDust_; //歩いた足もとのほこり
		const StageCamera* camera_ = nullptr; //がれきを降らせる画面のカメラ
		float rubbleTimer_ = -1.0f; //がれきを降らせるまでの秒数で、待っていないときはマイナス
		float rubbleLevel_ = 0.0f; //がれきを降らせるときの怒りの強さ
		float lastBrokenLevel_ = 0.0f; //前に床を壊したときの怒りの強さで、上がったときだけがれきを降らせる
		RyoEngine::Vector3 shakeOffset_{}; //このフレームの揺れ
		int32_t lastHearts_ = -1; //前のフレームのHP
		bool wasBossJumping_ = false; //前のフレームでボスが跳んでいたか
		bool isDiving_ = false; //ボスが落ちた穴へ飛びこんで落ちている間か
	};
}
