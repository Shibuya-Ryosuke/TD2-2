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

	//数字の絵と式とかけらのモデルと星を用意し、数字の間隔と大きさをParamEditorに出す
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
		formula_.Initialize();

		//数字の間隔と大きさはParamEditorで変えられる
		ParamEditor::BeginGroup("ボスのダメージの数字 2");
		ParamEditor::RegisterValue("数字どうしのすきまのピクセル", &digitGap_, 1.0f, -100.0f, 200.0f);
		ParamEditor::RegisterValue("数字の大きさ", &digitScale_, 0.01f, 0.05f, 3.0f);
		ParamEditor::EndGroup();
	}

	//minからmaxの乱数
	float BossDamageShow::Random(float min, float max)
	{
		std::uniform_real_distribution<float> range(min, max);
		return range(random_);
	}

	//タコ殴りの1発のように、すぐに数字を出して星とかけらをはじけさせる
	void BossDamageShow::Play(const Vector3& feet, int32_t damage)
	{
		formula_.Clear();
		totalTime_ = 0.0f;
		showTime_ = BossDamageConfig::kShowTime;
		SetNumber(damage);
		Burst(feet);
	}

	//落下ダメージは、式を1つずつ並べてから吸いこみ、合計を大きくドン！と出す。式がいらなければすぐ数字を出す
	void BossDamageShow::PlayFormula(const Vector3& feet, int32_t base, int32_t rateHundredths, int32_t bonus, int32_t total)
	{
		using namespace BossDamageConfig;
		formula_.Start(base, rateHundredths, bonus);
		totalTime_ = formula_.GetTotalTime();
		showTime_ = totalTime_ + kShowTime;
		SetNumber(total);
		Burst(feet);
	}

	//星をはじけさせて、かけらをまわりへ飛ばす
	void BossDamageShow::Burst(const Vector3& feet)
	{
		using namespace BossDamageConfig;
		feet_ = feet;
		timer_ = 0.0f;
		isTotalShown_ = false;
		isTotalLanded_ = false;
		isTotalImpact_ = false;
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

	//1フレーム進めて、式と数字をcameraで見たボスの頭の上に置く。合計を出すときに星をもう一度はじけさせる
	void BossDamageShow::Update(float deltaTime, const StageCamera& camera)
	{
		using namespace BossDamageConfig;
		if (timer_ < 0.0f)
		{
			return;
		}
		timer_ += deltaTime;
		UpdateChips(deltaTime);
		const Vector2 head = camera.WorldToScreen(feet_ + Vector3{ 0.0f, kHeadHeight, 0.0f });
		formula_.Update(timer_, head);
		if (!isTotalShown_ && timer_ >= totalTime_)
		{
			isTotalShown_ = true;
		}
		//合計が叩きつけられて着いた瞬間に、星をはじけさせて時間を止めてもらう
		if (isTotalShown_ && !isTotalLanded_ && formula_.IsActive() && timer_ >= totalTime_ + kTotalSlamTime)
		{
			isTotalLanded_ = true;
			isTotalImpact_ = true;
			ParticleManager::Play(kStarName, feet_ + Vector3{ 0.0f, kHeadHeight, 0.0f });
		}
		UpdateNumber(camera);
		if (timer_ >= showTime_ + kFadeTime && timer_ >= kChipLife)
		{
			timer_ = -1.0f;
			formula_.Clear();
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
	//式のあとの合計は、ひと回り大きく、大きな所から上から叩きつけるように縮んで着き、ぼよんとはねる
	void BossDamageShow::UpdateNumber(const StageCamera& camera)
	{
		using namespace BossDamageConfig;
		if (!isTotalShown_)
		{
			return;
		}
		const float age = timer_ - totalTime_;
		float sizeRate = 1.0f;
		if (formula_.IsActive())
		{
			sizeRate = kTotalScale;
		}
		float scale = PopScale(age, kPopScale) * sizeRate;
		float slamAlpha = 1.0f;
		float riseAge = age;
		if (formula_.IsActive())
		{
			//はじめは速く、着く直前にいちばん速くなるように縮める
			const float slam = std::clamp(age / kTotalSlamTime, 0.0f, 1.0f);
			const float after = std::max(age - kTotalSlamTime, 0.0f);
			const float landed = 1.0f + (kTotalLandSquash - 1.0f) * std::exp(-kSpringDamping * after) * std::cos(kSpringSpeed * after);
			scale = sizeRate * (kTotalSlamScale + (1.0f - kTotalSlamScale) * slam * slam);
			if (slam >= 1.0f)
			{
				scale = sizeRate * landed;
			}
			slamAlpha = kTotalSlamAlpha + (1.0f - kTotalSlamAlpha) * slam;
			riseAge = after;
		}
		const float fade = Smooth((timer_ - showTime_) / kFadeTime);
		const float alpha = (1.0f - fade) * slamAlpha;
		const Vector2 head = camera.WorldToScreen(feet_ + Vector3{ 0.0f, kHeadHeight, 0.0f });
		const float rise = kRise * (Smooth(riseAge / kShowTime) + fade);
		Vector2 center = { head.x, head.y - rise };
		if (formula_.IsActive())
		{
			//式を吸いこんだまん中から出し、上がっても上のHPゲージやタイマーにかぶらない高さでとめる
			const Vector2& row = formula_.GetRow();
			const float lowest = formula_.GetSafeTop() + kGlyphHeight * digitScale_ * sizeRate * 0.5f;
			center = { row.x, std::max(row.y - rise, lowest) };
		}
		//絵ごとに字の太さも置き場所もちがうので、色がついた所の幅で並べ、どの数字のあいだも同じすきまにする
		const float size = digitScale_ * scale;
		float width = 0.0f;
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			const size_t index = static_cast<size_t>(std::clamp(values_[static_cast<size_t>(i)], 0, 9));
			width += kDigitInkRight[index] - kDigitInkLeft[index];
		}
		if (digitCount_ > 1)
		{
			width += digitGap_ * static_cast<float>(digitCount_ - 1);
		}
		float cursor = -width * 0.5f;
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			const size_t index = static_cast<size_t>(std::clamp(values_[static_cast<size_t>(i)], 0, 9));
			const float inkLeft = kDigitInkLeft[index];
			const float inkRight = kDigitInkRight[index];
			const float inkCenter = cursor + (inkRight - inkLeft) * 0.5f;
			cursor += inkRight - inkLeft + digitGap_;
			//字のまん中に合わせるため、絵のまん中から字のまん中がずれている分だけ絵を戻す
			const float ink = (inkLeft + inkRight - kDigitImageWidth) * 0.5f;
			const Vector2 position = { center.x + (inkCenter - ink) * size, center.y };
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

	//ダメージの数字の絵をvalueにする
	void BossDamageShow::SetNumber(int32_t value)
	{
		const std::string text = std::to_string(std::max(value, 0));
		digitCount_ = std::min(static_cast<int32_t>(text.size()), BossDamageConfig::kMaxDigits);
		for (int32_t i = 0; i < digitCount_; ++i)
		{
			const int32_t digit = text[static_cast<size_t>(i)] - '0';
			values_[static_cast<size_t>(i)] = digit;
			const std::string path = DigitPath(digit);
			digits_[static_cast<size_t>(i)].SetTexture(path);
			shadows_[static_cast<size_t>(i)].SetTexture(path);
		}
	}

	//式から合計まで見せるために、出してからカメラを寄せておく秒数で、式がなければ0
	float BossDamageShow::GetHoldTime() const
	{
		if (!formula_.IsActive())
		{
			return 0.0f;
		}
		return totalTime_ + BossDamageConfig::kTotalSlamTime + BossDamageConfig::kCameraAfterTotal;
	}

	//合計がドン！と出たフレームならtrueを返して忘れる
	bool BossDamageShow::ConsumeTotalImpact()
	{
		const bool isImpact = isTotalImpact_;
		isTotalImpact_ = false;
		return isImpact;
	}

	//出している間だけ、かけらと式と数字を描く
	void BossDamageShow::Draw(bool isNumberShown)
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
		//場面切り替えの積み木の間は、絵の数字が積み木の上に出てしまうので描かない
		if (!isNumberShown)
		{
			return;
		}
		formula_.Draw();
		if (!isTotalShown_)
		{
			return;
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
		isTotalShown_ = false;
		isTotalLanded_ = false;
		isTotalImpact_ = false;
		formula_.Clear();
		ParticleManager::Clear(BossDamageConfig::kStarName);
	}
}
