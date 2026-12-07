#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include <memory>
#include <vector>
#include "BossPose.h"

namespace App
{
	//ボスの6つのパーツ
	enum class BossPart : size_t
	{
		Body, //胴体
		Head, //頭
		ArmL, //左腕
		ArmR, //右腕
		LegL, //左足
		LegR, //右足
		Count,
	};

	//6つのパーツに分けたボスで、関節をSRTで回して動かす
	//登場のときは、パーツを関節から外して好きな所に置いたり、見えなくしたりできる
	class BossRig
	{
	public:
		BossRig() = default;
		~BossRig() = default;

		//モデルと親子のつながりを持つのでコピーとムーブを禁止する
		BossRig(const BossRig&) = delete;
		BossRig& operator=(const BossRig&) = delete;
		BossRig(BossRig&&) = delete;
		BossRig& operator=(BossRig&&) = delete;

		void Initialize(); //6つのパーツを読みこんで、関節の位置を原点にずらして関節につなぐ
		//足元の位置と向きの度数と姿勢と、縦につぶす量から全部のパーツの行列を確定する
		void Apply(const BossPose& pose, const RyoEngine::Vector3& feet, float yawDeg, float squash);
		void SetFlash(float flash); //白く光る強さ
		void SetFlash(float flash, const RyoEngine::Vector3& color); //colorの色で光る強さ
		void SetAnger(float level, float puff); //怒りの強さlevelとプンプンpuffでパーツを赤くする
		void SetGlow(float flash, float rim, const RyoEngine::Vector3& rimColor); //形態が変わるときの白さflashと、形態ごとのふちの光の強さrimと色rimColor
		void SetCoat(float packed); //つやつやのコーティングの、つやとひびとピカッをまとめた値を怒りのシェーダーに渡す
		void SetFade(float alpha); //alphaの濃さに透かして、透けている間は影を落とさない
		void SetShader(const char* name); //全部のパーツのシェーダーをnameに変える
		void SetShaderParam(uint32_t index, float value); //全部のパーツのシェーダーにindex番目の値を渡す
		void SetTilt(float tiltDeg) { tiltDeg_ = tiltDeg; } //足元を中心に体ごと前へ倒す度で、マイナスで後ろへ倒れる
		void Draw(); //見えているパーツを描く

		//partを関節から外して、関節の位置をpivotに、回転をrotateDegにして、squashだけ縦につぶして置く
		void SetFree(BossPart part, const RyoEngine::Vector3& pivot, const RyoEngine::Vector3& rotateDeg, float squash = 0.0f);
		void Attach(BossPart part); //partを関節に戻す
		void SetVisible(BossPart part, bool isVisible); //partを見せるか
		//最後にApplyしたときの、partがつながる関節のワールドの位置
		RyoEngine::Vector3 GetJointPosition(BossPart part) const;
		//最後にApplyしたときの、首の関節から見たlocalの所のワールドの位置で、localは倍率をかける前の長さ
		RyoEngine::Vector3 GetHeadPoint(const RyoEngine::Vector3& local) const;
		//最後にApplyしたときの、関節につながっている足のいちばん低い所のワールドの高さ
		float GetLowestFootY() const;

	private:
		//関節の番号
		enum Joint : size_t
		{
			kPelvis, //胴体の下
			kNeck, //首
			kShoulderL, //左の肩
			kShoulderR, //右の肩
			kHipL, //左の足のつけ根
			kHipR, //右の足のつけ根
			kJointCount,
		};
		static constexpr size_t kPartCount = static_cast<size_t>(BossPart::Count); //胴体と頭と両腕と両足

		void SetJointRotate(Joint joint, const RyoEngine::Vector3& rotate); //関節の回転を変える

		RyoEngine::WorldTransform base_; //足元の位置と向きと倍率
		RyoEngine::WorldTransform root_; //足元を中心に体ごと倒す
		std::array<RyoEngine::WorldTransform, kJointCount> joints_; //関節ごとの回転
		std::array<RyoEngine::WorldTransform, kPartCount> frees_; //関節から外したパーツを置く所
		std::array<std::unique_ptr<RyoEngine::Model>, kPartCount> parts_; //関節を親にしたパーツ
		std::array<bool, kPartCount> isFree_{}; //関節から外しているか
		std::array<bool, kPartCount> isVisible_{}; //見せるか
		std::array<std::vector<RyoEngine::Vector4>, kPartCount> colors_; //透かす前のメッシュごとの色
		std::array<std::vector<RyoEngine::BlendMode>, kPartCount> blends_; //透かす前のメッシュごとの混ぜ方
		float fade_ = 1.0f; //濃さ
		float tiltDeg_ = 0.0f; //足元を中心に体ごと前へ倒す度
	};
}
