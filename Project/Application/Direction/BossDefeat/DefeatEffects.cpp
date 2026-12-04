#include "DefeatEffects.h"
#include "../../Config/BossDefeatConfig.h"
#include <algorithm>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//まわりへはじけて落ちていく、回る粒の決まった形
		ParticleConfig MakeBurst(uint32_t count, ParticleLook look, const Vector4& colorA, const Vector4& colorB)
		{
			ParticleConfig config;
			config.maxParticles = count * 6;
			config.burstCount = count;
			config.spawnShape = ParticleSpawnShape::Sphere;
			config.radius = 0.4f;
			config.innerRatio = 0.0f;
			config.velocityMode = ParticleVelocityMode::Radial;
			config.look = look;
			config.colorA = colorA;
			config.colorB = colorB;
			config.endScale = 0.0f;
			return config;
		}

		//名前のパーティクルがなければ作る
		void CreateOnce(const char* name, const ParticleConfig& config)
		{
			if (!ParticleManager::Contains(name))
			{
				ParticleManager::Create(name, config);
			}
		}
	}

	//うすい湯気と、土ぼこりと、キラキラと、ハートと、画面のポストエフェクトを用意する
	void DefeatEffects::Initialize()
	{
		using namespace BossDefeatConfig;
		//うすい湯気は、ゆっくり上へのぼりながら大きくなって消える
		ParticleConfig steam = MakeBurst(kSteamCount, ParticleLook::SoftCircle, kSteamColorA, kSteamColorB);
		steam.radius = 0.3f;
		steam.speedMin = 0.2f;
		steam.speedMax = 0.6f;
		steam.gravity = -1.6f;
		steam.drag = 1.2f;
		steam.lifeMin = 1.0f;
		steam.lifeMax = 1.6f;
		steam.scaleMin = 0.5f;
		steam.scaleMax = 0.8f;
		steam.endScale = 2.6f;
		steam.blend = ParticleBlend::Alpha;
		steam.intensity = 1.0f;
		CreateOnce(kSteamName, steam);

		ParticleConfig smoke = MakeBurst(kSmokeCount, ParticleLook::SoftCircle, kSmokeColorA, kSmokeColorB);
		smoke.speedMin = 0.5f;
		smoke.speedMax = 1.5f;
		smoke.gravity = -2.0f;
		smoke.drag = 1.0f;
		smoke.lifeMin = 0.7f;
		smoke.lifeMax = 1.1f;
		smoke.scaleMin = 0.6f;
		smoke.scaleMax = 1.0f;
		smoke.endScale = 2.0f;
		smoke.blend = ParticleBlend::Alpha;
		smoke.intensity = 1.0f;
		CreateOnce(kSmokeName, smoke);

		ParticleConfig sparkle = MakeBurst(kSparkleCount, ParticleLook::Star, kSparkleColorA, kSparkleColorB);
		sparkle.radius = 1.2f;
		sparkle.speedMin = 2.0f;
		sparkle.speedMax = 6.0f;
		sparkle.drag = 2.0f;
		sparkle.lifeMin = 0.6f;
		sparkle.lifeMax = 1.2f;
		sparkle.scaleMin = 0.25f;
		sparkle.scaleMax = 0.55f;
		sparkle.rotationSpeedMin = -300.0f;
		sparkle.rotationSpeedMax = 300.0f;
		sparkle.blend = ParticleBlend::Additive;
		sparkle.intensity = 1.6f;
		CreateOnce(kSparkleName, sparkle);

		hearts_.Initialize();
		screen_ = PostEffectManager::Add(ShaderManager::LoadPostEffect(kScreenShader));
		PostEffectManager::SetEnabled(screen_, false);
		isPink_ = false;
		pink_ = 0.0f;
		flash_ = 0.0f;
	}

	//ぜぇぜぇ吐いたときに頭からうすい湯気
	void DefeatEffects::Steam(const Vector3& position)
	{
		ParticleManager::Play(BossDefeatConfig::kSteamName, position);
	}

	//倒れて床に当たった所から土ぼこり
	void DefeatEffects::Dust(const Vector3& position)
	{
		ParticleManager::Play(BossDefeatConfig::kSmokeName, position);
	}

	//ハートをたくさんはじけさせる
	void DefeatEffects::Hearts(const Vector3& position)
	{
		hearts_.Burst(position, BossDefeatConfig::kHeartPower, BossDefeatConfig::kHeartSize);
	}

	//キラキラをはじけさせる
	void DefeatEffects::Sparkle(const Vector3& position)
	{
		ParticleManager::Play(BossDefeatConfig::kSparkleName, position);
	}

	//ハートを動かし、画面のピンクをなめらかに出し入れして、白い光を消していく
	void DefeatEffects::Update(float deltaTime)
	{
		using namespace BossDefeatConfig;
		hearts_.Update();
		const float rate = 1.0f - std::exp(-kScreenFadeSpeed * deltaTime);
		float pinkTarget = 0.0f;
		if (isPink_)
		{
			pinkTarget = kCheerPink;
		}
		pink_ += (pinkTarget - pink_) * rate;
		flash_ = std::max(flash_ - deltaTime * 3.0f, 0.0f);
		const bool isOn = pink_ + flash_ > 0.001f;
		PostEffectManager::SetEnabled(screen_, isOn);
		PostEffectManager::SetParam(screen_, 0, pink_);
		PostEffectManager::SetParam(screen_, 2, flash_);
	}

	//画面のポストエフェクトを止める
	void DefeatEffects::End()
	{
		isPink_ = false;
		pink_ = 0.0f;
		flash_ = 0.0f;
		PostEffectManager::SetEnabled(screen_, false);
	}

	//ハートを描く
	void DefeatEffects::Draw()
	{
		hearts_.Draw();
	}
}
