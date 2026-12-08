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

		//ポンと飛び出してpeakまでふくらみ、ぷるんと1に収まる大きさ。ageは出てからの秒数
		float PopScale(float age, float peak)
		{
			using namespace BossDamageConfig;
			if (age < kPopTime)
			{
				return peak * Smooth(age / kPopTime);
			}
			const float after = age - kPopTime;
			return 1.0f + (peak - 1.0f) * std::exp(-kSpringDamping * after) * std::cos(kSpringSpeed * after);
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

		//ボーナスの時計と+と数字
		clock_.Load(kClockTexture, { 0.0f, 0.0f }, Anchor::Center);
		UiRect clockRect{};
		if (clock_.GetScreenRect(clockRect))
		{
			baseClockWidth_ = clockRect.max.x - clockRect.min.x;
		}
		plusShadow_.Load(kPlusTexture, { 0.0f, 0.0f }, Anchor::Center);
		plusShadow_.SetColor(kBonusShadowColor);
		plus_.Load(kPlusTexture, { 0.0f, 0.0f }, Anchor::Center);
		plus_.SetColor(kBonusColor);
		for (size_t i = 0; i < bonusDigits_.size(); ++i)
		{
			bonusShadows_[i].Load(DigitPath(0), { 0.0f, 0.0f }, Anchor::Center);
			bonusShadows_[i].SetColor(kBonusShadowColor);
			bonusDigits_[i].Load(DigitPath(0), { 0.0f, 0.0f }, Anchor::Center);
			bonusDigits_[i].SetColor(kBonusColor);
		}

		//数字の間隔と大きさはParamEditorで変えられる
		ParamEditor::BeginGroup("ボスのダメージの数字");
		ParamEditor::RegisterValue("数字と数字の間のピクセル", &digitSpacing_, 1.0f, 0.0f, 400.0f);
		ParamEditor::RegisterValue("数字の大きさ", &digitScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::EndGroup();

		//ボーナスの置き場所と大きさもParamEditorで変えられる
		ParamEditor::BeginGroup("ボーナスダメージの数字 2");
		ParamEditor::RegisterValue("ダメージの数字からの+のずれ", &bonusOffset_, 1.0f, -600.0f, 600.0f);
		ParamEditor::RegisterValue("+からの時計のずれ", &clockOffset_, 1.0f, -400.0f, 400.0f);
		ParamEditor::RegisterValue("時計の大きさ", &clockScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::RegisterValue("+と数字の大きさ", &bonusDigitScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::RegisterValue("+と数字の間のピクセル", &bonusDigitSpacing_, 1.0f, 0.0f, 400.0f);
		ParamEditor::EndGroup();
	}

	//minからmaxの乱数
	float BossDamageShow::Random(float min, float max)
	{
		std::uniform_real_distribution<float> range(min, max);
		return range(random_);
	}

	//数字を桁ごとに入れ、星をはじけさせて、かけらをまわりへ飛ばす。ボーナスの数字も入れておく
	void BossDamageShow::Play(const Vector3& feet, int32_t damage, int32_t bonus)
	{
		using namespace BossDamageConfig;
		feet_ = feet;
		timer_ = 0.0f;
		damage_ = std::max(damage, 0);
		bonus_ = std::max(bonus, 0);
		shownValue_ = -1;
		SetNumber(damage_);
		isBonusShown_ = false;
		isBonusArrived_ = false;
		isClockLaunched_ = false;
		showTime_ = kShowTime;
		bonusDigitCount_ = 0;
		if (bonus_ > 0)
		{
			showTime_ = std::max(kShowTime, GetArriveTime() + kCountTime + kAfterCountTime);
			const std::string bonusText = std::to_string(bonus_);
			bonusDigitCount_ = std::min(static_cast<int32_t>(bonusText.size()), kMaxBonusDigits);
			for (int32_t i = 0; i < bonusDigitCount_; ++i)
			{
				const std::string path = DigitPath(bonusText[static_cast<size_t>(i)] - '0');
				bonusDigits_[static_cast<size_t>(i)].SetTexture(path);
				bonusShadows_[static_cast<size_t>(i)].SetTexture(path);
			}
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
		if (timer_ >= showTime_ + BossDamageConfig::kFadeTime && timer_ >= BossDamageConfig::kChipLife)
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
	//ボーナスが吸いこまれたら、もう一度ふくらみながら数字が増えていく
	void BossDamageShow::UpdateNumber(const StageCamera& camera)
	{
		using namespace BossDamageConfig;
		if (bonus_ > 0 && !isBonusArrived_ && timer_ >= GetArriveTime())
		{
			isBonusArrived_ = true;
			ParticleManager::Play(kStarName, feet_ + Vector3{ 0.0f, kHeadHeight, 0.0f });
		}
		float scale = PopScale(timer_, kPopScale);
		if (isBonusArrived_)
		{
			const float after = timer_ - GetArriveTime();
			scale = 1.0f + (kRepopScale - 1.0f) * std::exp(-kSpringDamping * after) * std::cos(kSpringSpeed * after);
			const float count = std::clamp(after / kCountTime, 0.0f, 1.0f);
			const float eased = 1.0f - (1.0f - count) * (1.0f - count);
			SetNumber(damage_ + static_cast<int32_t>(std::lround(static_cast<float>(bonus_) * eased)));
		}
		const float fade = Smooth((timer_ - showTime_) / kFadeTime);
		const float alpha = 1.0f - fade;
		const Vector2 head = camera.WorldToScreen(feet_ + Vector3{ 0.0f, kHeadHeight, 0.0f });
		const float rise = kRise * (Smooth(timer_ / showTime_) + fade);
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
		UpdateBonus(head, { head.x, head.y - rise }, rise);
	}

	//+の数字をダメージの数字の左上にポンと出し、上のタイマーから小さい時計を横まで飛ばしてくる
	//時計が着いたらもう一度ふくらみ、しっかり見せてからダメージの数字へ縮みながら飛ばす
	void BossDamageShow::UpdateBonus(const Vector2& head, const Vector2& mainCenter, float rise)
	{
		using namespace BossDamageConfig;
		isBonusShown_ = bonus_ > 0 && !isBonusArrived_ && timer_ >= kBonusDelay;
		if (!isBonusShown_)
		{
			return;
		}
		float pop = PopScale(timer_ - kBonusDelay, kBonusPopScale);
		const float landAge = timer_ - GetLandTime();
		if (landAge >= 0.0f)
		{
			pop *= 1.0f + (kClockLandScale - 1.0f) * std::exp(-kSpringDamping * landAge) * std::cos(kSpringSpeed * landAge);
		}
		const float fly = Smooth((timer_ - GetFlyStart()) / kBonusFlyTime);
		const Vector2 start = { head.x + bonusOffset_.x, head.y - rise + bonusOffset_.y };
		const Vector2 position = start + (mainCenter - start) * fly;
		const float scale = pop * (1.0f - kBonusFlyShrink * fly);
		const float alpha = 1.0f - Smooth((fly - 0.5f) / 0.5f);

		if (timer_ >= GetLaunchTime())
		{
			isClockLaunched_ = true;
		}
		UpdateClock(position + clockOffset_ * scale, clockScale_ * scale, alpha);

		const float digitSize = bonusDigitScale_ * scale;
		const Vector2 shadowOffset = kBonusShadowOffset * scale;
		plusShadow_.SetOffset(position + shadowOffset);
		plusShadow_.SetScaleRate(digitSize);
		plusShadow_.SetAlpha(alpha);
		plusShadow_.Update();
		plus_.SetOffset(position);
		plus_.SetScaleRate(digitSize);
		plus_.SetAlpha(alpha);
		plus_.Update();

		const float step = bonusDigitSpacing_ * digitSize;
		for (int32_t i = 0; i < bonusDigitCount_; ++i)
		{
			const Vector2 digitPosition = { position.x + step * static_cast<float>(i + 1), position.y };
			UiSprite& shadow = bonusShadows_[static_cast<size_t>(i)];
			shadow.SetOffset(digitPosition + shadowOffset);
			shadow.SetScaleRate(digitSize);
			shadow.SetAlpha(alpha);
			shadow.Update();
			UiSprite& digit = bonusDigits_[static_cast<size_t>(i)];
			digit.SetOffset(digitPosition);
			digit.SetScaleRate(digitSize);
			digit.SetAlpha(alpha);
			digit.Update();
		}
	}

	//時計をタイマーの所からぷくっと飛び出させ、横へふくらんだ道でくるっと回りながらslotまで飛ばす。着いたらslotにくっつける
	void BossDamageShow::UpdateClock(const Vector2& slot, float slotScale, float alpha)
	{
		using namespace BossDamageConfig;
		const float flyAge = timer_ - GetLaunchTime();
		if (flyAge >= kClockFlyTime)
		{
			clock_.SetOffset(slot);
			clock_.SetScaleRate(slotScale);
			clock_.SetRotateOffset(0.0f);
			clock_.SetAlpha(alpha);
			clock_.Update();
			return;
		}
		const float eased = Smooth(std::max(flyAge, 0.0f) / kClockFlyTime);
		const Vector2 from = clockSource_;
		const Vector2 way = slot - from;
		const float length = std::sqrt(way.x * way.x + way.y * way.y);
		Vector2 side = { 0.0f, 0.0f };
		if (length > 0.001f)
		{
			side = { -way.y / length, way.x / length };
		}
		const Vector2 control = from + way * 0.5f + side * kClockArc;
		const float rest = 1.0f - eased;
		const Vector2 point = from * (rest * rest) + control * (2.0f * rest * eased) + slot * (eased * eased);

		const float startScale = clockSourceRate_ * kClockSpawnRate;
		const float puffRate = std::clamp(flyAge / kClockLaunchPopTime, 0.0f, 1.0f);
		const float puff = 1.0f + kClockLaunchPop * std::sin(std::numbers::pi_v<float> * puffRate);
		clock_.SetOffset(point);
		clock_.SetScaleRate((startScale + (slotScale - startScale) * eased) * puff);
		clock_.SetRotateOffset(std::numbers::pi_v<float> * 2.0f * kClockSpinTurns * eased);
		clock_.SetAlpha(alpha);
		clock_.Update();
	}

	//ダメージの数字の絵をvalueにする。同じ数なら何もしない
	void BossDamageShow::SetNumber(int32_t value)
	{
		if (value == shownValue_)
		{
			return;
		}
		shownValue_ = value;
		const std::string text = std::to_string(std::max(value, 0));
		digitCount_ = std::min(static_cast<int32_t>(text.size()), BossDamageConfig::kMaxDigits);
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			const std::string path = DigitPath(text[static_cast<size_t>(i)] - '0');
			digits_[static_cast<size_t>(i)].SetTexture(path);
			shadows_[static_cast<size_t>(i)].SetTexture(path);
		}
	}

	//上のタイマーが画面のどこに、どの大きさで出ているかを覚える
	void BossDamageShow::SetClockSource(const UiRect& rect)
	{
		clockSource_ = (rect.min + rect.max) * 0.5f;
		if (baseClockWidth_ > 0.0f)
		{
			clockSourceRate_ = (rect.max.x - rect.min.x) / baseClockWidth_;
		}
	}

	//ボーナスで数字が増えきる秒数で、ボーナスがなければ0
	float BossDamageShow::GetBonusEndTime() const
	{
		if (bonus_ <= 0)
		{
			return 0.0f;
		}
		return GetArriveTime() + BossDamageConfig::kCountTime;
	}

	//タイマーから時計が飛び出す秒数
	float BossDamageShow::GetLaunchTime() const
	{
		using namespace BossDamageConfig;
		return kBonusDelay + kClockLaunchDelay;
	}

	//時計が+の横に着く秒数
	float BossDamageShow::GetLandTime() const
	{
		return GetLaunchTime() + BossDamageConfig::kClockFlyTime;
	}

	//ボーナスがダメージの数字へ飛び始める秒数
	float BossDamageShow::GetFlyStart() const
	{
		return GetLandTime() + BossDamageConfig::kBonusHoldTime;
	}

	//ボーナスが吸いこまれる秒数
	float BossDamageShow::GetArriveTime() const
	{
		return GetFlyStart() + BossDamageConfig::kBonusFlyTime;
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
		if (!isBonusShown_)
		{
			return;
		}
		plusShadow_.Draw();
		plus_.Draw();
		for (int32_t i = 0; i < bonusDigitCount_; ++i)
		{
			bonusShadows_[static_cast<size_t>(i)].Draw();
			bonusDigits_[static_cast<size_t>(i)].Draw();
		}
		if (timer_ >= GetLaunchTime())
		{
			clock_.Draw();
		}
	}

	//数字とかけらと星をすぐに消す
	void BossDamageShow::Clear()
	{
		timer_ = -1.0f;
		isBonusShown_ = false;
		ParticleManager::Clear(BossDamageConfig::kStarName);
	}
}
