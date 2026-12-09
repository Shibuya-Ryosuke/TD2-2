#include "BossTalkBubble.h"
#include "../../Config/TalkConfig.h"
#include "../../../Engine/Audio/Audio.h"
#include <algorithm>
#include <cmath>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//絵を読んで描いてある所だけ切り出し、まん中を基準に置けるようにする
		void LoadCropped(UiSprite& sprite, const TalkConfig::TalkImage& image)
		{
			sprite.Load(image.path, { 0.0f, 0.0f }, Anchor::Center);
			sprite.SetCrop(image.leftTop, image.rightBottom);
			sprite.SetAlpha(0.0f);
		}

		//描いてある所のまん中
		Vector2 GetCenter(const TalkConfig::TalkImage& image)
		{
			return (image.leftTop + image.rightBottom) * 0.5f;
		}
	}

	//ふきだしの絵を読み、秒数や大きさをParamEditorに出す
	void BossTalkBubble::Initialize()
	{
		const TalkConfig::TalkImage& image = TalkConfig::kBossBase;
		LoadCropped(base_, image);
		for (size_t i = 0; i < lines_.size(); ++i)
		{
			LoadCropped(lines_[i], TalkConfig::kBossBattleLines[i]);
		}
		LoadCropped(timeUpLine_, TalkConfig::kBossTimeUpLine);
		tail_.Load(image);
		ParamEditor::BeginGroup("ボスのふきだし");
		ParamEditor::RegisterValue("次に出すまでの秒数", &waitTime_, 0.1f, 0.0f, 60.0f);
		ParamEditor::RegisterValue("出しておく秒数", &showTime_, 0.1f, 0.0f, 30.0f);
		ParamEditor::RegisterValue("出る秒数", &openTime_, 0.01f, 0.01f, 2.0f);
		ParamEditor::RegisterValue("消える秒数", &closeTime_, 0.01f, 0.01f, 2.0f);
		ParamEditor::RegisterValue("ふきだしの大きさ", &scale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::RegisterValue("足元から頭までの高さ", &headHeight_, 0.1f, 0.0f, 30.0f);
		for (Candidate& candidate : candidates_)
		{
			const std::string name = candidate.name;
			ParamEditor::RegisterFlag("置き場所 " + name + " を使う", &candidate.isUsed);
			ParamEditor::RegisterValue("置き場所 " + name + " の頭からのずれ", &candidate.offset, 1.0f, -1000.0f, 1000.0f);
		}
		ParamEditor::RegisterValue("置き場所へ寄る速さ", &followSpeed_, 0.1f, 0.1f, 50.0f);
		ParamEditor::RegisterValue("置き場所を変えたあと待つ秒数", &switchCooldown_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("置き場所を変えるかぶりの減り方", &switchRate_, 0.01f, 0.0f, 1.0f);
		ParamEditor::RegisterValue("プレイヤーの高さ", &playerHeight_, 0.1f, 0.0f, 20.0f);
		ParamEditor::RegisterValue("プレイヤーの横の幅の半分", &playerHalfWidth_, 0.1f, 0.0f, 10.0f);
		ParamEditor::RegisterValue("プレイヤーにかぶる重さ", &playerWeight_, 0.1f, 0.0f, 10.0f);
		ParamEditor::RegisterValue("画面のはしから離すピクセル", &screenMargin_, 1.0f, 0.0f, 300.0f);
		ParamEditor::RegisterValue("セリフの位置のずれ", &lineOffset_, 1.0f, -500.0f, 500.0f);
		ParamEditor::RegisterValue("セリフの大きさ", &lineScale_, 0.01f, 0.1f, 3.0f);
		ParamEditor::EndGroup();
		HideNow();
	}

	//すぐに消して、待つところからやり直す
	void BossTalkBubble::HideNow()
	{
		isTimeUpLine_ = false;
		SetState(State::Wait);
	}

	void BossTalkBubble::ShowTimeUp()
	{
		isTimeUpLine_ = true;
		SetState(State::Open);
		Audio::PlaySE(SoundConfig::kBossVoice, SoundConfig::kSeVolume);
	}

	//ふきだしを変える。出し始めるときは置き場所を決め直す
	void BossTalkBubble::SetState(State state)
	{
		state_ = state;
		timer_ = 0.0f;
		if (state == State::Open)
		{
			isPlaced_ = false;
		}
	}

	//前と同じにならないように、セリフをランダムに1つ選ぶ
	void BossTalkBubble::ChooseLine()
	{
		const size_t count = lines_.size();
		if (count <= 1)
		{
			lineIndex_ = 0;
			return;
		}
		//前のセリフを抜いた残りから選び、前の番号以上なら1つ後ろへずらす
		std::uniform_int_distribution<size_t> pick(0, count - 2);
		size_t next = pick(random_);
		if (next >= lineIndex_)
		{
			++next;
		}
		lineIndex_ = next;
	}

	//3Dの位置をビュープロジェクション行列で映して、画面のピクセルの位置へ変える
	Vector2 BossTalkBubble::ToScreen(const Camera& camera, const Vector3& world)
	{
		const float screenWidth = static_cast<float>(DirectXCommon::GetGameWidth());
		const float screenHeight = static_cast<float>(DirectXCommon::GetGameHeight());
		const Vector3 projected = TransformVector3(world, camera.GetViewProjectionMatrix());
		return { (projected.x * 0.5f + 0.5f) * screenWidth, (0.5f - projected.y * 0.5f) * screenHeight };
	}

	//待つ、出る、出しておく、消えるをくり返す
	void BossTalkBubble::Update(float deltaTime, bool isActive, const Camera& camera, const Vector3& bossFeet, const Vector3& playerFeet, const std::vector<UiRect>& ui)
	{
		//時間切れのセリフは、戦闘が止まって床が揺れている間も出す
		if (!isActive && !isTimeUpLine_)
		{
			if (state_ == State::Open || state_ == State::Show)
			{
				SetState(State::Close);
			}
			if (state_ == State::Wait)
			{
				return;
			}
		}
		timer_ += deltaTime;
		switchTimer_ += deltaTime;
		switch (state_)
		{
		case State::Wait:
			if (timer_ >= waitTime_)
			{
				ChooseLine();
				SetState(State::Open);
			}
			break;
		case State::Open:
			if (timer_ >= openTime_)
			{
				SetState(State::Show);
			}
			break;
		case State::Show:
			if (timer_ >= showTime_)
			{
				SetState(State::Close);
			}
			break;
		case State::Close:
			if (timer_ >= closeTime_)
			{
				HideNow();
			}
			break;
		}
		if (state_ == State::Wait)
		{
			return;
		}
		//ボスの頭の位置を毎フレーム画面に映して、そこへそのまま付いていく
		Vector3 head = bossFeet;
		head.y += headHeight_;
		headScreen_ = ToScreen(camera, head);
		const bool isFirst = !isPlaced_;
		isPlaced_ = true;

		//出し始めは一番かぶらない所へすぐ置き、出ている間はかぶるときだけ選び直す
		const UiRect player = MakePlayerRect(camera, playerFeet);
		if (state_ != State::Close)
		{
			ChoosePlace(player, ui, isFirst);
		}
		const Vector2 target = candidates_[static_cast<size_t>(choice_)].offset;
		if (isFirst)
		{
			shownOffset_ = target;
		}
		else
		{
			const float rate = std::min(followSpeed_ * deltaTime, 1.0f);
			shownOffset_ = shownOffset_ + (target - shownOffset_) * rate;
		}
	}

	//プレイヤーを囲む箱の8つの角を画面に映し、全部が入る四角にする
	UiRect BossTalkBubble::MakePlayerRect(const Camera& camera, const Vector3& playerFeet) const
	{
		UiRect rect = { { 1.0e9f, 1.0e9f }, { -1.0e9f, -1.0e9f } };
		for (int32_t i = 0; i < 8; ++i)
		{
			Vector3 corner = playerFeet;
			corner.x += playerHalfWidth_ * static_cast<float>((i & 1) * 2 - 1);
			corner.z += playerHalfWidth_ * static_cast<float>(((i >> 1) & 1) * 2 - 1);
			corner.y += playerHeight_ * static_cast<float>((i >> 2) & 1);
			const Vector2 screen = ToScreen(camera, corner);
			rect.min.x = std::min(rect.min.x, screen.x);
			rect.min.y = std::min(rect.min.y, screen.y);
			rect.max.x = std::max(rect.max.x, screen.x);
			rect.max.y = std::max(rect.max.y, screen.y);
		}
		return rect;
	}

	//出たり消えたりの動きを入れないときの、ふきだしの大きさの半分
	Vector2 BossTalkBubble::GetHalfSize() const
	{
		const TalkConfig::TalkImage& image = TalkConfig::kBossBase;
		return (image.rightBottom - image.leftTop) * (scale_ * 0.5f);
	}

	//ふきだしの四角が、プレイヤーとUIにかぶる広さと、画面のはしからはみ出す広さを足す
	float BossTalkBubble::GetOverlap(const Vector2& center, const UiRect& player, const std::vector<UiRect>& ui) const
	{
		const Vector2 half = GetHalfSize();
		const UiRect bubble = { center - half, center + half };
		//2つの四角が重なる広さ
		auto overlapArea = [](const UiRect& a, const UiRect& b) {
			const float width = std::min(a.max.x, b.max.x) - std::max(a.min.x, b.min.x);
			const float height = std::min(a.max.y, b.max.y) - std::max(a.min.y, b.min.y);
			if (width <= 0.0f || height <= 0.0f)
			{
				return 0.0f;
			}
			return width * height;
		};
		float overlap = overlapArea(bubble, player) * playerWeight_;
		for (const UiRect& rect : ui)
		{
			overlap += overlapArea(bubble, rect);
		}
		//画面のはしから離した四角の外へはみ出す広さ
		const float screenWidth = static_cast<float>(DirectXCommon::GetGameWidth());
		const float screenHeight = static_cast<float>(DirectXCommon::GetGameHeight());
		const UiRect screen = { { screenMargin_, screenMargin_ }, { screenWidth - screenMargin_, screenHeight - screenMargin_ } };
		const float bubbleArea = (bubble.max.x - bubble.min.x) * (bubble.max.y - bubble.min.y);
		overlap += bubbleArea - overlapArea(bubble, screen);
		return overlap;
	}

	//置き場所の候補を比べて選び直す
	void BossTalkBubble::ChoosePlace(const UiRect& player, const std::vector<UiRect>& ui, bool isFirst)
	{
		//使う候補の中で一番かぶらない所を探す
		int32_t best = -1;
		float bestOverlap = 0.0f;
		for (size_t i = 0; i < candidates_.size(); ++i)
		{
			if (!candidates_[i].isUsed)
			{
				continue;
			}
			const float overlap = GetOverlap(headScreen_ + candidates_[i].offset, player, ui);
			if (best < 0 || overlap < bestOverlap)
			{
				best = static_cast<int32_t>(i);
				bestOverlap = overlap;
			}
		}
		//全部使わないなら、今の所のまま
		if (best < 0)
		{
			return;
		}
		if (isFirst)
		{
			choice_ = best;
			switchTimer_ = 0.0f;
			return;
		}
		//変えたばかりのときは変えない
		if (switchTimer_ < switchCooldown_)
		{
			return;
		}
		//今の所がかぶっていない間は変えず、かぶっていてもはっきり減るときだけ変える
		const Candidate& current = candidates_[static_cast<size_t>(choice_)];
		const float currentOverlap = current.isUsed ? GetOverlap(headScreen_ + current.offset, player, ui) : 1.0e9f;
		if (currentOverlap <= 0.0f)
		{
			return;
		}
		if (bestOverlap < currentOverlap * (1.0f - switchRate_))
		{
			choice_ = best;
			switchTimer_ = 0.0f;
		}
	}

	//出るときは大きい所からバンと縮み、出したあとはぷるんと戻り、消えるときは少し縮む
	float BossTalkBubble::GetScale() const
	{
		using namespace TalkConfig;
		if (state_ == State::Open)
		{
			const float t = std::clamp(timer_ / openTime_, 0.0f, 1.0f);
			return kSlamStartScale + (1.0f - kSlamSquash - kSlamStartScale) * t * t;
		}
		if (state_ == State::Show)
		{
			return 1.0f - kSlamSquash * std::exp(-kSpringDamping * timer_) * std::cos(kSpringSpeed * timer_);
		}
		if (state_ == State::Close)
		{
			const float t = std::clamp(timer_ / closeTime_, 0.0f, 1.0f);
			return 1.0f - 0.3f * t;
		}
		return 1.0f;
	}

	//消えるときだけ薄くなっていく
	float BossTalkBubble::GetAlpha() const
	{
		if (state_ == State::Close)
		{
			return 1.0f - std::clamp(timer_ / closeTime_, 0.0f, 1.0f);
		}
		return 1.0f;
	}

	//出た瞬間に、だんだん弱まりながらガタガタ揺れる
	Vector2 BossTalkBubble::GetShake() const
	{
		float time = 0.0f;
		if (state_ == State::Open)
		{
			time = timer_;
		}
		else if (state_ == State::Show)
		{
			time = openTime_ + timer_;
		}
		else
		{
			return { 0.0f, 0.0f };
		}
		const float fade = std::max(1.0f - time / TalkConfig::kShakeTime, 0.0f);
		const float power = TalkConfig::kShake * fade * fade;
		return { std::sin(time * 90.0f) * power, std::cos(time * 77.0f) * power };
	}

	//しっぽの丸とふきだしとセリフを描く
	void BossTalkBubble::Draw()
	{
		if (state_ == State::Wait || !isPlaced_)
		{
			return;
		}
		const float scale = scale_ * GetScale();
		const float alpha = GetAlpha();
		const Vector2 center = headScreen_ + shownOffset_ + GetShake();
		//しっぽの丸を、ふきだしの後ろにボスの頭へ向けて並べる
		const TalkConfig::TalkImage& image = TalkConfig::kBossBase;
		const UiRect head = { headScreen_, headScreen_ };
		tail_.Place(center, (image.rightBottom - image.leftTop) * (scale * 0.5f), head, alpha);
		tail_.Draw();
		base_.SetScaleRate(scale);
		base_.SetOffset(center);
		base_.SetAlpha(alpha);
		base_.Update();
		base_.Draw();

		//セリフは、もとの絵でのふきだしのまん中からの位置を、ふきだしと同じ大きさで保つ
		const TalkConfig::TalkImage& lineImage = isTimeUpLine_ ? TalkConfig::kBossTimeUpLine : TalkConfig::kBossBattleLines[lineIndex_];
		UiSprite& line = isTimeUpLine_ ? timeUpLine_ : lines_[lineIndex_];
		const Vector2 fromBase = GetCenter(lineImage) - GetCenter(image);
		line.SetScaleRate(scale * lineScale_);
		line.SetOffset(center + (fromBase + lineOffset_) * scale);
		line.SetAlpha(alpha);
		line.Update();
		line.Draw();
	}
}
