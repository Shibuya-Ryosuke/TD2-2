#include "BossEntrance.h"
#include "../../Config/EntranceConfig.h"
#include "../../Config/SoundConfig.h"
#include "../../Direction/GameDirection.h"
#include "../../Stage/Floor/Floor.h"
#include "../../../Engine/Audio/Audio.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//なめらかに0から1へ
		float Smooth(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f);
			return x * x * (3.0f - 2.0f * x);
		}

		//fromからtoへtの割合だけ近づけた位置
		Vector3 LerpVector(const Vector3& from, const Vector3& to, float t)
		{
			return from + (to - from) * t;
		}

		//パーツごとの、ボスから見た横と前へ倒れている所と、床から関節までの高さと、倒れ方の回転
		struct RestSetup
		{
			BossPart part;
			float side;
			float forward;
			float lift;
			Vector3 rotate;
		};
		//合体する順で、両足、両腕、頭
		constexpr std::array<RestSetup, 5> kRests = { {
			{ BossPart::LegL, -1.3f, 1.0f, 0.55f, { -90.0f, 25.0f, 0.0f } },
			{ BossPart::LegR, 1.3f, 1.0f, 0.55f, { -90.0f, -30.0f, 0.0f } },
			{ BossPart::ArmL, -2.1f, -0.3f, 0.45f, { 0.0f, 40.0f, 90.0f } },
			{ BossPart::ArmR, 2.1f, -0.3f, 0.45f, { 0.0f, -35.0f, -90.0f } },
			{ BossPart::Head, 0.4f, 2.1f, 0.65f, { 0.0f, 70.0f, 90.0f } },
		} };
		//降ってくる順で、合体する順の番号。頭、左腕、右腕、左足、右足
		constexpr std::array<size_t, 5> kRainOrder = { { 4, 2, 3, 0, 1 } };
	}

	//パーツのボスと湯気を用意して見えなくしておく
	void BossEntrance::Initialize()
	{
		rig_.Initialize();
		steam_.Initialize();
		stage_ = Stage::Hidden;
	}

	//胴体を上から落とし始め、ほかのパーツは関節から外して見えなくしておく
	void BossEntrance::Begin(const Vector3& feet, float yawDeg)
	{
		feet_ = feet;
		yawDeg_ = yawDeg;
		const float yawRad = yawDeg * std::numbers::pi_v<float> / 180.0f;
		const Vector3 forward = { std::sin(yawRad), 0.0f, std::cos(yawRad) };
		const Vector3 side = { forward.z, 0.0f, -forward.x };
		for (size_t i = 0; i < kPieceCount; ++i)
		{
			const RestSetup& setup = kRests[i];
			Piece& piece = pieces_[i];
			piece.part = setup.part;
			piece.rest = feet + side * setup.side + forward * setup.forward + Vector3{ 0.0f, setup.lift, 0.0f };
			piece.restRotate = setup.rotate + Vector3{ 0.0f, yawDeg, 0.0f };
			piece.isLanded = false;
			piece.isAttached = false;
			rig_.SetVisible(piece.part, false);
			rig_.SetFree(piece.part, piece.rest, piece.restRotate);
		}
		rig_.SetVisible(BossPart::Body, true);
		torso_ = feet + Vector3{ 0.0f, EntranceConfig::kTorsoHeight, 0.0f };
		rig_.SetFree(BossPart::Body, torso_, { 0.0f, yawDeg, 0.0f });
		steam_.Reset();
		squash_ = 0.0f;
		flash_ = 0.0f;
		attachIndex_ = 0;
		SetStage(Stage::TorsoFall);
	}

	//場面を変える
	void BossEntrance::SetStage(Stage stage)
	{
		stage_ = stage;
		timer_ = 0.0f;
	}

	//全部つながって立っている所まで飛ばす
	void BossEntrance::Skip()
	{
		rig_.Attach(BossPart::Body);
		rig_.SetVisible(BossPart::Body, true);
		for (Piece& piece : pieces_)
		{
			piece.isLanded = true;
			piece.isAttached = true;
			rig_.Attach(piece.part);
			rig_.SetVisible(piece.part, true);
		}
		steam_.Reset();
		squash_ = 0.0f;
		flash_ = 0.0f;
		rig_.SetAnger(0.0f, 0.0f);
		rig_.SetFlash(0.0f);
		rig_.Apply(BossPose{}, feet_, yawDeg_, 0.0f);
		SetStage(Stage::Done);
	}

	//合体して立っているボスがしゃべり始める
	void BossEntrance::BeginTalk()
	{
		talk_.Begin();
		talkLine_ = 0;
		talkTime_ = 0.0f;
		SetStage(Stage::Talk);
	}

	//今読んでいるセリフの番号と、出てからの秒数
	void BossEntrance::SetTalk(size_t line, float lineTime)
	{
		talkLine_ = line;
		talkTime_ = lineTime;
	}

	//しゃべり終えても怒りは収まらず、こぶしをふるわせてぷんぷんし始める
	void BossEntrance::EndTalk()
	{
		if (stage_ != Stage::Talk)
		{
			return;
		}
		calmFrom_ = talk_.MakePose();
		fumeStomps_ = 0;
		SetStage(Stage::Fume);
	}

	//合体したボスの胸のあたり
	Vector3 BossEntrance::GetChest() const
	{
		return feet_ + Vector3{ 0.0f, 3.0f, 0.0f };
	}

	//order番目のパーツが飛んでいく秒数で、頭だけゆっくり
	float BossEntrance::GetAttachTime(size_t order) const
	{
		if (pieces_[order].part == BossPart::Head)
		{
			return EntranceConfig::kHeadAttachTime;
		}
		return EntranceConfig::kAttachTime;
	}

	//落ちてくる間は回りながら速くなって、着いたらドスンとつぶれ、震える間は小刻みに揺れる
	void BossEntrance::UpdateTorso(Floor& floor, GameDirection& direction)
	{
		using namespace EntranceConfig;
		if (stage_ == Stage::TorsoFall)
		{
			const float t = std::clamp(timer_ / kTorsoFallTime, 0.0f, 1.0f);
			torso_ = feet_ + Vector3{ 0.0f, kTorsoHeight * (1.0f - t * t), 0.0f };
			rig_.SetFree(BossPart::Body, torso_, { kTorsoTumble * (1.0f - t), yawDeg_, 0.0f });
			if (t >= 1.0f)
			{
				Audio::PlaySE(SoundConfig::kBossEntranceLand, SoundConfig::kSeVolume);
				direction.Shake(kImpactShake);
				floor.Jiggle(floor.GetCellAt(feet_), kImpactJiggle);
				squash_ = kImpactSquash;
				SetStage(Stage::Tremble);
			}
			return;
		}
		Vector3 tremble{};
		if (stage_ == Stage::Tremble)
		{
			const float phase = timer_ * kTrembleSpeed;
			tremble = { std::sin(phase) * kTrembleDistance, 0.0f, std::cos(phase * 1.3f) * kTrembleDistance };
		}
		torso_ = feet_ + tremble;
		rig_.SetFree(BossPart::Body, torso_, { 0.0f, yawDeg_, 0.0f }, squash_);
	}

	//決まった間ごとにパーツを1つずつ落とし、床に着いたらバタンと倒れて揺らす
	void BossEntrance::UpdateRain(Floor& floor, GameDirection& direction)
	{
		using namespace EntranceConfig;
		bool isAllLanded = true;
		for (size_t i = 0; i < kPieceCount; ++i)
		{
			Piece& piece = pieces_[kRainOrder[i]];
			const float start = static_cast<float>(i) * kPartInterval;
			if (timer_ < start)
			{
				isAllLanded = false;
				continue;
			}
			rig_.SetVisible(piece.part, true);
			const float t = std::clamp((timer_ - start) / kPartFallTime, 0.0f, 1.0f);
			const Vector3 position = piece.rest + Vector3{ 0.0f, kPartHeight * (1.0f - t * t), 0.0f };
			const Vector3 tumble = { 0.0f, 0.0f, 180.0f * (1.0f - t) };
			rig_.SetFree(piece.part, position, piece.restRotate + tumble);
			if (t >= 1.0f && !piece.isLanded)
			{
				piece.isLanded = true;
				Audio::PlaySE(SoundConfig::kBossEntranceLand, SoundConfig::kSeVolume);
				direction.Shake(kPartShake);
				floor.Jiggle(floor.GetCellAt(piece.rest), kPartJiggle);
			}
			isAllLanded = isAllLanded && piece.isLanded;
		}
		if (isAllLanded && timer_ >= static_cast<float>(kPieceCount - 1) * kPartInterval + kPartFallTime + kRainWait)
		{
			attachIndex_ = 0;
			SetStage(Stage::Assemble);
		}
	}

	//今のパーツを床から浮かせて回しながら山なりに関節へ飛ばし、着いたらガシャンとつないで光らせ揺らす
	//両足が飛んでいる間に胴体も立った高さまで持ち上がり、両足がつながったら胴体もつなぐ
	void BossEntrance::UpdateAssemble(Floor& floor, GameDirection& direction)
	{
		using namespace EntranceConfig;
		if (attachIndex_ >= kPieceCount)
		{
			SetStage(Stage::Roar);
			threat_.Begin();
			direction.Shake(kRoarShake);
			return;
		}
		Piece& piece = pieces_[attachIndex_];
		const float duration = GetAttachTime(attachIndex_);
		const float t = std::clamp(timer_ / duration, 0.0f, 1.0f);
		const float eased = Smooth(t);
		const Vector3 target = rig_.GetJointPosition(piece.part);
		const Vector3 position = LerpVector(piece.rest, target, eased) + Vector3{ 0.0f, kAttachArc * std::sin(t * std::numbers::pi_v<float>), 0.0f };
		Vector3 rotate = LerpVector(piece.restRotate, { 0.0f, yawDeg_, 0.0f }, eased);
		rotate.y += kAttachSpin * eased;
		rig_.SetFree(piece.part, position, rotate);

		//両足の間に胴体を持ち上げる
		if (attachIndex_ < 2)
		{
			const float rise = (static_cast<float>(attachIndex_) + eased) * 0.5f;
			torso_ = LerpVector(feet_, rig_.GetJointPosition(BossPart::Body), rise);
			rig_.SetFree(BossPart::Body, torso_, { 0.0f, yawDeg_, 0.0f }, squash_);
		}
		if (t < 1.0f)
		{
			return;
		}

		//ガシャン
		piece.isAttached = true;
		rig_.Attach(piece.part);
		Audio::PlaySE(SoundConfig::kBossEntranceAttach, SoundConfig::kSeVolume);
		if (piece.part == BossPart::LegR)
		{
			rig_.Attach(BossPart::Body);
		}
		flash_ = kAttachFlash;
		squash_ = kAttachSquash;
		float shake = kAttachShake;
		if (piece.part == BossPart::Head)
		{
			shake = kHeadShake;
		}
		direction.Shake(shake);
		floor.Jiggle(floor.GetCellAt(feet_), kPartJiggle);
		++attachIndex_;
		timer_ = -kAttachGap;
	}

	//場面ごとに胴体とパーツを動かし、つぶれと光を戻して、姿勢と怒りを決めて行列を確定する
	void BossEntrance::Update(float deltaTime, Floor& floor, GameDirection& direction)
	{
		using namespace EntranceConfig;
		if (stage_ == Stage::Hidden)
		{
			return;
		}
		timer_ += deltaTime;
		squash_ = std::max(squash_ - kSquashRecover * deltaTime * squash_, 0.0f);
		flash_ = std::max(flash_ - kFlashFade * deltaTime, 0.0f);
		if (stage_ == Stage::TorsoFall || stage_ == Stage::Tremble || stage_ == Stage::Rain)
		{
			UpdateTorso(floor, direction);
		}
		if (stage_ == Stage::Tremble && timer_ >= kTrembleTime)
		{
			SetStage(Stage::Rain);
		}
		else if (stage_ == Stage::Rain)
		{
			UpdateRain(floor, direction);
		}
		else if (stage_ == Stage::Assemble)
		{
			UpdateAssemble(floor, direction);
		}

		//威嚇の間は赤くなって湯気を吹き、ほえる、足踏み、指さすの順に見せる
		BossPose pose{};
		float anger = 0.0f;
		bool isRisen = false;
		if (stage_ == Stage::Roar)
		{
			threat_.Update(deltaTime, floor, direction, feet_);
			pose = threat_.MakePose();
			anger = 1.0f;
			isRisen = timer_ <= deltaTime;
			if (threat_.GetStep() == EntranceThreat::Step::Done)
			{
				SetStage(Stage::Done);
			}
		}
		//しゃべっている間はセリフに合わせて動き、赤くなって湯気を吹く
		Vector3 feet = feet_;
		if (stage_ == Stage::Talk)
		{
			talk_.Update(talkLine_, talkTime_, floor, direction, feet_);
			pose = talk_.MakePose();
			feet.y += talk_.GetHop();
			anger = 1.0f;
			isRisen = talk_.IsRageStart();
		}
		//しゃべり終えても、プレイヤーがしゃべっている間は赤いまま湯気を吹き、こぶしをふるわせてぷんぷんする
		if (stage_ == Stage::Fume)
		{
			pose = LerpBossPose(calmFrom_, EntranceTalk::MakeFumePose(timer_), Smooth(timer_ / kTalkBlendTime));
			anger = 1.0f;
			//足を踏み下ろしたら、足場をぷるんとさせて画面を少し揺らす
			const int32_t stomps = static_cast<int32_t>((timer_ - kFumeStompTime) / kFumeStompInterval) + 1;
			if (timer_ >= kFumeStompTime && stomps > fumeStomps_)
			{
				fumeStomps_ = stomps;
				floor.Jiggle(floor.GetCellAt(feet_), kFumeStompJiggle);
				direction.Shake(kFumeStompShake);
			}
		}
		const bool isSteaming = stage_ == Stage::Roar || stage_ == Stage::Talk || stage_ == Stage::Fume;
		steam_.Update(anger, isRisen, feet_, yawDeg_, isSteaming, deltaTime);
		rig_.SetAnger(steam_.GetLevel(), steam_.GetPuff());
		rig_.SetFlash(flash_);
		rig_.Apply(pose, feet, yawDeg_, squash_);
	}

	//見えている間だけパーツのボスと湯気を描く
	void BossEntrance::Draw()
	{
		if (stage_ == Stage::Hidden)
		{
			return;
		}
		rig_.Draw();
		steam_.Draw();
	}
}
