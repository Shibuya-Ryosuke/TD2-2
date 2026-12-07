#include "BossDamageShow.h"
#include "../../Camera/StageCamera.h"
#include "../../Object/Tsumiki/Tsumiki.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//0から1を、はじめと終わりがゆっくりになるように変える
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}

		//数字の番号の絵のパス
		std::string DigitPath(int32_t digit)
		{
			return std::string(BossDamageConfig::kDigitFolder) + std::to_string(digit) + ".png";
		}
	}

	//数字の絵とかけらのモデルと星を用意し、数字の間隔と大きさをParamEditorに出す
	void BossDamageShow::Initialize()
	{
		using namespace BossDamageConfig;
		for (size_t i = 0; i < digits_.size(); ++i)
		{
			shadows_[i].Load(DigitPath(0), { 0.0f, 0.0f }, Anchor::Center);
			shadows_[i].SetColor(kShadowColor);
			digits_[i].Load(DigitPath(0), { 0.0f, 0.0f }, Anchor::Center);
			digits_[i].SetColor(kDigitColor);
		}
		chips_.clear();
		chips_.resize(static_cast<size_t>(kChipCount));
		for (Chip& chip : chips_)
		{
			chip.model = Tsumiki::Create();
			chip.model->SetCastShadow(false);
		}

		//まわりへはじけて止まっていく、回る黄色と白の星
		ParticleConfig star;
		star.maxParticles = kStarCount * 4;
		star.burstCount = kStarCount;
		star.spawnShape = ParticleSpawnShape::Sphere;
		star.radius = kStarRadius;
		star.innerRatio = 0.5f;
		star.velocityMode = ParticleVelocityMode::Radial;
		star.speedMin = kStarSpeedMin;
		star.speedMax = kStarSpeedMax;
		star.drag = kStarDrag;
		star.lifeMin = kStarLifeMin;
		star.lifeMax = kStarLifeMax;
		star.scaleMin = kStarScaleMin;
		star.scaleMax = kStarScaleMax;
		star.endScale = 0.0f;
		star.rotationSpeedMin = -kStarSpin;
		star.rotationSpeedMax = kStarSpin;
		star.look = ParticleLook::Star;
		star.blend = ParticleBlend::Alpha;
		star.colorA = kStarColorA;
		star.colorB = kStarColorB;
		star.intensity = kStarIntensity;
		if (!ParticleManager::Contains(kStarName))
		{
			ParticleManager::Create(kStarName, star);
		}
		timer_ = -1.0f;

		//数字の間隔と大きさはParamEditorで変えられる
		ParamEditor::BeginGroup("ボスのダメージの数字");
		ParamEditor::RegisterValue("数字と数字の間のピクセル", &digitSpacing_, 1.0f, 0.0f, 400.0f);
		ParamEditor::RegisterValue("数字の大きさ", &digitScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::EndGroup();
	}

	//minからmaxの乱数
	float BossDamageShow::Random(float min, float max)
	{
		std::uniform_real_distribution<float> range(min, max);
		return range(random_);
	}

	//数字を桁ごとに入れ、星をはじけさせて、かけらをまわりへ飛ばす
	void BossDamageShow::Play(const Vector3& feet, int32_t damage)
	{
		using namespace BossDamageConfig;
		feet_ = feet;
		timer_ = 0.0f;
		const std::string text = std::to_string(std::max(damage, 0));
		digitCount_ = std::min(static_cast<int32_t>(text.size()), kMaxDigits);
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			const std::string path = DigitPath(text[static_cast<size_t>(i)] - '0');
			digits_[static_cast<size_t>(i)].SetTexture(path);
			shadows_[static_cast<size_t>(i)].SetTexture(path);
		}
		ParticleManager::Play(kStarName, feet + Vector3{ 0.0f, kStarHeight, 0.0f });

		const float pi = std::numbers::pi_v<float>;
		for (size_t i = 0; i < chips_.size(); ++i)
		{
			Chip& chip = chips_[i];
			const float angle = (static_cast<float>(i) + Random(0.0f, 0.8f)) / static_cast<float>(chips_.size()) * pi * 2.0f;
			const float speed = Random(kChipMinSpeed, kChipMaxSpeed);
			chip.position = feet + Vector3{ 0.0f, kChipLift, 0.0f };
			chip.velocity = { std::cos(angle) * speed, Random(kChipMinUp, kChipMaxUp), std::sin(angle) * speed };
			chip.rotate = { Random(0.0f, 360.0f), Random(0.0f, 360.0f), Random(0.0f, 360.0f) };
			chip.spin = { Random(-kChipSpin, kChipSpin), Random(-kChipSpin, kChipSpin), Random(-kChipSpin, kChipSpin) };
			chip.size = Random(kChipMinSize, kChipMaxSize);
			chip.age = 0.0f;
			Tsumiki::ApplyTileTexture(*chip.model, Tsumiki::PickTileTexture(random_));
		}
	}

	//1フレーム進めて、数字をcameraで見たボスの頭の上に置く
	void BossDamageShow::Update(float deltaTime, const StageCamera& camera)
	{
		if (timer_ < 0.0f)
		{
			return;
		}
		timer_ += deltaTime;
		UpdateChips(deltaTime);
		UpdateNumber(camera);
		if (timer_ >= BossDamageConfig::kShowTime + BossDamageConfig::kFadeTime && timer_ >= BossDamageConfig::kChipLife)
		{
			timer_ = -1.0f;
		}
	}

	//かけらを重力で落としながら回し、最後に小さくして消す
	void BossDamageShow::UpdateChips(float deltaTime)
	{
		using namespace BossDamageConfig;
		for (Chip& chip : chips_)
		{
			chip.age += deltaTime;
			chip.velocity.y -= kChipGravity * deltaTime;
			chip.position = chip.position + chip.velocity * deltaTime;
			chip.rotate = chip.rotate + chip.spin * deltaTime;
			const float shrink = 1.0f - Smooth((chip.age - (kChipLife - kChipShrinkTime)) / kChipShrinkTime);
			const float size = chip.size * shrink;
			Tsumiki::Place(*chip.model, chip.position, { size, size, size }, chip.rotate);
			chip.model->TransferMatrix();
		}
	}

	//大きく飛び出してからぷるんと収まり、ゆっくり上がって、最後は上がりながら消える
	void BossDamageShow::UpdateNumber(const StageCamera& camera)
	{
		using namespace BossDamageConfig;
		float scale = 1.0f;
		if (timer_ < kPopTime)
		{
			scale = kPopScale * Smooth(timer_ / kPopTime);
		}
		else
		{
			const float after = timer_ - kPopTime;
			scale = 1.0f + (kPopScale - 1.0f) * std::exp(-kSpringDamping * after) * std::cos(kSpringSpeed * after);
		}
		const float fade = Smooth((timer_ - kShowTime) / kFadeTime);
		const float alpha = 1.0f - fade;
		const Vector2 head = camera.WorldToScreen(feet_ + Vector3{ 0.0f, kHeadHeight, 0.0f });
		const float rise = kRise * (Smooth(timer_ / kShowTime) + fade);
		const float spacing = digitSpacing_ * digitScale_ * scale;
		const float firstX = -spacing * static_cast<float>(digitCount_ - 1) * 0.5f;
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			const Vector2 position = { head.x + firstX + spacing * static_cast<float>(i), head.y - rise };
			UiSprite& shadow = shadows_[static_cast<size_t>(i)];
			shadow.SetOffset(position + kShadowOffset * scale);
			shadow.SetScaleRate(digitScale_ * scale);
			shadow.SetAlpha(alpha);
			shadow.Update();
			UiSprite& digit = digits_[static_cast<size_t>(i)];
			digit.SetOffset(position);
			digit.SetScaleRate(digitScale_ * scale);
			digit.SetAlpha(alpha);
			digit.Update();
		}
	}

	//出している間だけ、かけらと数字を描く
	void BossDamageShow::Draw()
	{
		if (timer_ < 0.0f)
		{
			return;
		}
		if (timer_ < BossDamageConfig::kChipLife)
		{
			for (Chip& chip : chips_)
			{
				chip.model->Draw();
			}
		}
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			shadows_[static_cast<size_t>(i)].Draw();
			digits_[static_cast<size_t>(i)].Draw();
		}
	}

	//数字とかけらと星をすぐに消す
	void BossDamageShow::Clear()
	{
		timer_ = -1.0f;
		ParticleManager::Clear(BossDamageConfig::kStarName);
	}
}
