#include "AngerSteam.h"
#include "../Showcase/Billboard.h"
#include "../../Config/AngerConfig.h"
#include "../../Config/ModelConfig.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	//湯気の板を作る
	void AngerSteam::Initialize()
	{
		puffs_.clear();
		const uint32_t shader = ShaderManager::Load(AngerConfig::kSteamShader);
		for (int32_t i = 0; i < AngerConfig::kSteamCount; ++i)
		{
			Puff puff;
			puff.board = Model::Create(ModelConfig::kPlaneModel);
			puff.board->SetShader(shader);
			puff.board->SetBlendMode(BlendMode::Normal);
			puff.board->SetCastShadow(false);
			puff.board->SetShaderParam(1, static_cast<float>(i) * 1.37f);
			puffs_.push_back(std::move(puff));
		}
		Reset();
	}

	//すぐに怒っていない見た目へ戻して、湯気も消す
	void AngerSteam::Reset()
	{
		level_ = 0.0f;
		puffTimer_ = 0.0f;
		isCooldownPending_ = false;
		spawnTimer_ = 0.0f;
		shoulderTimer_ = 0.0f;
		backTimer_ = 0.0f;
		jetTimer_ = 0.0f;
		for (Puff& puff : puffs_)
		{
			puff.isAlive = false;
		}
	}

	//登場の会話で怒ったままの見た目にして、次に見えるときにプシューと吐かせる
	void AngerSteam::StartCooldown()
	{
		level_ = 1.0f;
		isCooldownPending_ = true;
	}

	//プンプンの残りを1から0の強さにする
	float AngerSteam::GetPuff() const
	{
		return std::clamp(puffTimer_ / AngerConfig::kPuffTime, 0.0f, 1.0f);
	}

	//centerからradiusの内側のでたらめな所に湯気を1つ湧かせ、少しだけ外へ流しながら上へのぼらせる
	void AngerSteam::Spawn(const Vector3& center, float radius, float speedScale, float sizeScale)
	{
		using namespace AngerConfig;
		std::uniform_real_distribution<float> unit(0.0f, 1.0f);
		Puff& puff = puffs_[nextPuff_];
		nextPuff_ = (nextPuff_ + 1) % puffs_.size();

		const float angle = unit(random_) * 2.0f * std::numbers::pi_v<float>;
		const Vector3 side = { std::cos(angle), 0.0f, std::sin(angle) };
		puff.position = center + side * (radius * std::sqrt(unit(random_)));
		const float rise = (kSteamRiseSpeed + kSteamRiseRandom * unit(random_)) * speedScale;
		puff.velocity = side * kSteamSideDrift + Vector3{ 0.0f, rise, 0.0f };
		const float swayAngle = unit(random_) * 2.0f * std::numbers::pi_v<float>;
		puff.swayDirection = { std::cos(swayAngle), 0.0f, std::sin(swayAngle) };
		puff.swayPhase = unit(random_) * 2.0f * std::numbers::pi_v<float>;
		puff.age = 0.0f;
		puff.life = kSteamLife + kSteamLifeRandom * (unit(random_) - 0.5f);
		puff.size = (1.0f + (kSteamStrongSize - 1.0f) * level_) * sizeScale;
		puff.isAlive = true;
	}

	//湧く所ごとの1秒の数rateで、timerをためて湧かせる
	void AngerSteam::Emit(float& timer, float rate, const Vector3& center, float radius, float sizeScale, float deltaTime)
	{
		timer += rate * deltaTime;
		while (timer >= 1.0f)
		{
			timer -= 1.0f;
			Spawn(center, radius, 1.0f, sizeScale);
		}
	}

	//出ている湯気をのぼらせて、上へ行くほど大きく左右にゆらしながら、カメラの方へ向けて置く
	void AngerSteam::Advance(float deltaTime)
	{
		using namespace AngerConfig;
		const float opacity = kSteamOpacityMin + (kSteamOpacityMax - kSteamOpacityMin) * level_;
		for (Puff& puff : puffs_)
		{
			if (!puff.isAlive)
			{
				continue;
			}
			puff.age += deltaTime;
			if (puff.age >= puff.life)
			{
				puff.isAlive = false;
				continue;
			}
			puff.position += puff.velocity * deltaTime;
			const float t = puff.age / puff.life;
			const float size = (kSteamStartSize + (kSteamEndSize - kSteamStartSize) * std::sqrt(t)) * puff.size;
			const float sway = std::sin(puff.age * kSteamSwaySpeed + puff.swayPhase) * kSteamSwayWidth * t;
			puff.board->SetShaderParam(0, opacity);
			puff.board->SetShaderParam(2, t);
			Billboard::Place(*puff.board, puff.position + puff.swayDirection * sway, size);
		}
	}

	//怒りの強さを近づけ、段階が上がるほど頭、肩、背中と湧く所と数を増やし、プンプンではいっせいに湧かせる
	void AngerSteam::Update(float target, bool isRisen, const Vector3& feet, float yawDeg, bool isVisible, float deltaTime)
	{
		using namespace AngerConfig;
		const float ease = std::min(kLevelEaseSpeed * deltaTime, 1.0f);
		level_ += (target - level_) * ease;
		puffTimer_ = std::max(puffTimer_ - deltaTime, 0.0f);

		//ボスの向きから、頭と両肩と背中の湧く所を決める
		const float radian = yawDeg * std::numbers::pi_v<float> / 180.0f;
		const Vector3 forward = { std::sin(radian), 0.0f, std::cos(radian) };
		const Vector3 right = { forward.z, 0.0f, -forward.x };
		const Vector3 head = feet + Vector3{ 0.0f, kSteamHeadHeight, 0.0f };
		const Vector3 shoulder = feet + Vector3{ 0.0f, kShoulderHeight, 0.0f };
		const Vector3 back = feet - forward * kBackDepth + Vector3{ 0.0f, kBackHeight, 0.0f };

		//怒りが収まるときは、頭から湯気をいっせいにプシューと吐く。赤みはlevel_がtargetへ近づいてだんだん戻る
		if (isVisible && isCooldownPending_)
		{
			isCooldownPending_ = false;
			puffTimer_ = kPuffTime;
			for (int32_t i = 0; i < kCooldownBurst; ++i)
			{
				Spawn(head, kSteamHeadRadius, kCooldownSpeed, kCooldownSize);
			}
		}
		const bool hasShoulder = target >= kShoulderLevel;
		const bool hasBack = target >= kBackLevel;
		const bool isTop = target >= kTopLevel;
		float rateScale = 1.0f;
		float sizeScale = 1.0f;
		if (isTop)
		{
			rateScale = kTopRateScale;
			sizeScale = kTopSizeScale;
		}

		if (isVisible && isRisen)
		{
			puffTimer_ = kPuffTime;
			for (int32_t i = 0; i < kPuffBurst; ++i)
			{
				Spawn(head, kSteamHeadRadius, kPuffSpeed, sizeScale);
			}
			for (int32_t i = 0; i < kPuffBurstSide; ++i)
			{
				if (hasShoulder)
				{
					Spawn(shoulder + right * kShoulderSide, kShoulderRadius, kPuffSpeed, kShoulderSize * sizeScale);
					Spawn(shoulder - right * kShoulderSide, kShoulderRadius, kPuffSpeed, kShoulderSize * sizeScale);
				}
				if (hasBack)
				{
					Spawn(back, kBackRadius, kPuffSpeed, kBackSize * sizeScale);
				}
			}
		}

		//怒っていて見えているときだけ湧かせる
		if (!isVisible || level_ <= 0.01f)
		{
			spawnTimer_ = 0.0f;
			shoulderTimer_ = 0.0f;
			backTimer_ = 0.0f;
			jetTimer_ = 0.0f;
			Advance(deltaTime);
			return;
		}
		const float headRate = (kSteamRateMin + (kSteamRateMax - kSteamRateMin) * level_) * rateScale;
		Emit(spawnTimer_, headRate, head, kSteamHeadRadius, sizeScale, deltaTime);
		if (hasShoulder)
		{
			//左右の肩から交互に湧かせる
			float side = -1.0f;
			if (isRightShoulder_)
			{
				side = 1.0f;
			}
			const float before = shoulderTimer_;
			Emit(shoulderTimer_, kShoulderRate * rateScale, shoulder + right * (kShoulderSide * side), kShoulderRadius, kShoulderSize * sizeScale, deltaTime);
			if (shoulderTimer_ < before)
			{
				isRightShoulder_ = !isRightShoulder_;
			}
		}
		if (hasBack)
		{
			Emit(backTimer_, kBackRate * rateScale, back, kBackRadius, kBackSize * sizeScale, deltaTime);
		}
		//いちばん上の段階では、頭からシュッと何個かまとめて噴き出す
		if (isTop)
		{
			jetTimer_ += deltaTime;
			if (jetTimer_ >= kJetInterval)
			{
				jetTimer_ -= kJetInterval;
				for (int32_t i = 0; i < kJetCount; ++i)
				{
					Spawn(head, kSteamHeadRadius, kJetSpeed, sizeScale);
				}
			}
		}
		Advance(deltaTime);
	}

	//出ている湯気だけ描く
	void AngerSteam::Draw()
	{
		for (Puff& puff : puffs_)
		{
			if (puff.isAlive)
			{
				puff.board->Draw();
			}
		}
	}
}
