#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace App
{
	//アニメーションつきのglbのボス。6パーツのボスと同じ所に同じ大きさで置き、決めたアニメーションの決めた秒の姿勢にする
	//怒りで赤くなるのと、透けるのは6パーツのボスと同じようにする
	class BossClipBody
	{
	public:
		BossClipBody() = default;
		~BossClipBody() = default;

		//モデルを持つのでコピーとムーブを禁止する
		BossClipBody(const BossClipBody&) = delete;
		BossClipBody& operator=(const BossClipBody&) = delete;
		BossClipBody(BossClipBody&&) = delete;
		BossClipBody& operator=(BossClipBody&&) = delete;

		void Initialize(); //ボスのモデルを読みこみ、怒りのシェーダーにして、立ち姿にする
		//clipのアニメーションのclipTime秒の姿勢にして、feetの足元にyawDeg度向けて置き、squashだけ縦につぶした分だけ横にふくらませる
		//cycleが変わったら、同じアニメーションでも今の姿勢から混ぜながら最初からにする
		void Apply(const char* clip, float clipTime, int32_t cycle, const RyoEngine::Vector3& feet, float yawDeg, float squash);
		void SetAnger(float level, float puff); //怒りの強さlevelとプンプンpuffで赤くする
		void SetGlow(float flash, float rim, const RyoEngine::Vector3& rimColor); //形態が変わるときの白さflashと、形態ごとのふちの光の強さrimと色rimColor
		void SetCoat(float packed); //つやつやのコーティングの、つやとひびとピカッをまとめた値を怒りのシェーダーに渡す
		void SetFade(float alpha); //alphaの濃さに透かして、透けている間は影を落とさない
		void Draw(); //透けきっていなければ描く

	private:
		std::unique_ptr<RyoEngine::Model> model_{}; //アニメーションつきのボス
		std::string clip_{}; //今流しているアニメーションの名前
		int32_t cycle_ = 0; //今流しているアニメーションをくり返した回数
		std::vector<RyoEngine::Vector4> colors_{}; //メッシュごとのもとの色
		std::vector<RyoEngine::BlendMode> blends_{}; //メッシュごとのもとの混ぜ方
		float fade_ = 1.0f; //濃さ
	};
}
