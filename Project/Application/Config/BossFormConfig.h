#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//ボスの形態が変わるときに、ぷるぷる震えて白く光り、ギュッと縮んでボヨン！とふくらみ、床の衝撃波が出る演出の値
namespace App::BossFormConfig
{
	//流れの秒数
	inline constexpr float kShiverTime = 0.5f; //ぷるぷる震えながら白く光っていく秒数
	inline constexpr float kSqueezeTime = 0.1f; //ギュッと縮む秒数で、終わりがボヨン！の瞬間
	inline constexpr float kShowTime = 1.7f; //始まってから戦闘に戻るまでの秒数で、ボヨン！からHPゲージが満タンになるまでより少し長い

	//ぷるぷるとボヨン
	inline constexpr float kShiverAmount = 0.07f; //ぷるぷる震える横の幅
	inline constexpr float kShiverSpeed = 60.0f; //ぷるぷる震える速さ
	inline constexpr float kShiverSquash = 0.08f; //ぷるぷるしながら少しずつ縮む量
	inline constexpr float kSqueezeSquash = 0.35f; //ギュッと縮みきる量
	inline constexpr float kBoingStretch = -0.45f; //ボヨン！の瞬間に縦にのびる量で、マイナスほどのびる
	inline constexpr float kSpringSpeed = 20.0f; //のびたのがぽよんと戻る速さ
	inline constexpr float kSpringDamping = 4.5f; //ぽよんが収まる速さ

	//白く光る
	inline constexpr float kShiverFlash = 0.55f; //ぷるぷるの終わりまでに白くなる強さ
	inline constexpr float kBoingFlash = 1.0f; //ボヨン！の瞬間の白さ
	inline constexpr float kFlashFade = 0.45f; //ボヨン！のあと白さが消えるまでの秒数

	//床の衝撃波は地面パンチと同じ跳ね方で、ボスの足元から輪になって広がる
	inline constexpr float kWaveHeight = 0.35f; //跳ねる高さ
	inline constexpr float kWaveStepDelay = 0.06f; //1マス外へ広がるのに遅れる秒数
	inline constexpr float kWaveSpeed = 32.0f; //跳ねる速さ
	inline constexpr float kWaveDamping = 7.0f; //跳ねが収まる速さ
	inline constexpr float kBoingShake = 0.5f; //ボヨン！で画面が揺れる強さ

	//形態ごとに体のふちが光る色と強さで、0番目は最初の形態
	inline constexpr std::array<RyoEngine::Vector3, 4> kRimColors = { {
		{ 1.0f, 1.0f, 1.0f },
		{ 1.0f, 0.55f, 0.8f },
		{ 0.72f, 0.5f, 1.0f },
		{ 1.0f, 0.82f, 0.35f } } };
	inline constexpr std::array<float, 4> kRimStrengths = { { 0.0f, 0.55f, 0.75f, 0.95f } };
}
