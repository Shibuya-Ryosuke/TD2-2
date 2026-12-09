#include "TalkPlacement.h"
#include <algorithm>
#include <array>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//頭の上で左右へずらす候補の数で、片側ずつ交互に並べる
		constexpr int32_t kShiftCount = static_cast<int32_t>(TalkConfig::kAboveShiftCount) * 2;
		//頭の上、もう1人からよけた頭の上、頭の上で左右へずらした所、2人より上、横、反対の横、足の下、足の下で左右へずらした所、2人より下の順に並べた候補の番号
		constexpr int32_t kAbove = 0;
		constexpr int32_t kAboveAway = 1;
		constexpr int32_t kShiftFirst = 2;
		constexpr int32_t kAboveBoth = kShiftFirst + kShiftCount;
		constexpr int32_t kSideAway = kAboveBoth + 1;
		constexpr int32_t kSideOther = kSideAway + 1;
		constexpr int32_t kBelow = kSideOther + 1;
		constexpr int32_t kBelowShiftFirst = kBelow + 1;
		constexpr int32_t kBelowBoth = kBelowShiftFirst + kShiftCount;
		constexpr int32_t kCandidateCount = kBelowBoth + 1;

		//2つの四角が重なる広さ
		float OverlapArea(const Vector2& aMin, const Vector2& aMax, const Vector2& bMin, const Vector2& bMax)
		{
			const float width = std::min(aMax.x, bMax.x) - std::max(aMin.x, bMin.x);
			const float height = std::min(aMax.y, bMax.y) - std::max(aMin.y, bMin.y);
			if (width <= 0.0f || height <= 0.0f)
			{
				return 0.0f;
			}
			return width * height;
		}
	}

	//次に置くときは寄せずにその場所へすぐ置く
	void TalkPlacement::Reset()
	{
		isPlaced_ = false;
		choice_ = -1;
	}

	//キャラを囲む箱の8つの角を画面に映して、いちばん外側を囲む
	UiRect TalkPlacement::MakeRect(const Camera& camera, const TalkTarget& target)
	{
		const float w = target.body.halfWidth;
		const float screenWidth = static_cast<float>(DirectXCommon::GetGameWidth());
		const float screenHeight = static_cast<float>(DirectXCommon::GetGameHeight());
		UiRect rect = { { 1.0e9f, 1.0e9f }, { -1.0e9f, -1.0e9f } };
		for (int32_t i = 0; i < 8; ++i)
		{
			Vector3 corner = target.feet;
			corner.x += w * static_cast<float>((i & 1) * 2 - 1);
			corner.z += w * static_cast<float>(((i >> 1) & 1) * 2 - 1);
			corner.y += target.body.height * static_cast<float>((i >> 2) & 1);
			const Vector3 projected = TransformVector3(corner, camera.GetViewProjectionMatrix());
			const Vector2 screen = { (projected.x * 0.5f + 0.5f) * screenWidth, (0.5f - projected.y * 0.5f) * screenHeight };
			rect.min.x = std::min(rect.min.x, screen.x);
			rect.min.y = std::min(rect.min.y, screen.y);
			rect.max.x = std::max(rect.max.x, screen.x);
			rect.max.y = std::max(rect.max.y, screen.y);
		}
		return rect;
	}

	//置き場所の候補のindex番目で、ふきだしのまん中を返す
	Vector2 TalkPlacement::MakeCandidate(int32_t index, const UiRect& speaker, const UiRect* other, const Vector2& half, float toward)
	{
		const float gap = TalkConfig::kHeadGap;
		const float centerX = (speaker.min.x + speaker.max.x) * 0.5f;
		//足の下に出すときは、話す人の真下からもう1人の方へtowardの割合だけ寄せる
		float belowX = centerX;
		if (other)
		{
			belowX += ((other->min.x + other->max.x) * 0.5f - centerX) * toward;
		}
		const float aboveY = speaker.min.y - gap - half.y;
		//もう1人がいない側を先に使う
		float away = 1.0f;
		if (other && (other->min.x + other->max.x) * 0.5f > centerX)
		{
			away = -1.0f;
		}
		if (index == kAbove)
		{
			return { centerX, aboveY };
		}
		if (index == kAboveAway)
		{
			//もう1人の頭にかからないように、もう1人のいない方へずらす
			if (!other)
			{
				return { centerX, aboveY };
			}
			if (away < 0.0f)
			{
				return { std::min(centerX, other->min.x - gap - half.x), aboveY };
			}
			return { std::max(centerX, other->max.x + gap + half.x), aboveY };
		}
		const float belowY = speaker.max.y + gap + half.y;
		//頭の上か足の下のまま、もう1人のいない側から交互に少しずつ遠くへずらす
		if (index == kBelowBoth)
		{
			float bottom = speaker.max.y;
			if (other)
			{
				bottom = std::max(bottom, other->max.y);
			}
			return { belowX, bottom + gap + half.y };
		}
		if (index < kAboveBoth || index >= kBelowShiftFirst)
		{
			int32_t shift = index - kShiftFirst;
			float x = centerX;
			float y = aboveY;
			if (index >= kBelowShiftFirst)
			{
				shift = index - kBelowShiftFirst;
				x = belowX;
				y = belowY;
			}
			const float step = static_cast<float>(shift / 2 + 1) * TalkConfig::kAboveShiftStep * half.x;
			float side = away;
			if (shift % 2 == 1)
			{
				side = -away;
			}
			return { x + side * step, y };
		}
		if (index == kAboveBoth)
		{
			float top = speaker.min.y;
			if (other)
			{
				top = std::min(top, other->min.y);
			}
			return { centerX, top - gap - half.y };
		}
		const float sideY = speaker.min.y + half.y;
		if (index == kSideAway)
		{
			return { centerX + away * ((speaker.max.x - speaker.min.x) * 0.5f + gap + half.x), sideY };
		}
		if (index == kSideOther)
		{
			return { centerX - away * ((speaker.max.x - speaker.min.x) * 0.5f + gap + half.x), sideY };
		}
		return { belowX, belowY };
	}

	//まん中がcenterのふきだしを画面の中に収める
	Vector2 TalkPlacement::KeepOnScreen(const Vector2& center, const Vector2& half)
	{
		const float margin = TalkConfig::kScreenMargin;
		const float width = static_cast<float>(DirectXCommon::GetGameWidth());
		const float height = static_cast<float>(DirectXCommon::GetGameHeight());
		Vector2 result = center;
		result.x = std::clamp(result.x, margin + half.x, std::max(width - margin - half.x, margin + half.x));
		result.y = std::clamp(result.y, margin + half.y, std::max(height - margin - half.y, margin + half.y));
		return result;
	}

	//まん中がcenterのふきだしが、話す人ともう1人とUIにかぶる広さで、話す人、もう1人、UIの順にかぶらせたくないので重さをかける
	float TalkPlacement::GetOverlap(const Vector2& center, const Vector2& half, const Avoid& avoid)
	{
		const Vector2 min = center - half;
		const Vector2 max = center + half;
		float area = OverlapArea(min, max, avoid.speaker->min, avoid.speaker->max) * TalkConfig::kSpeakerOverlapWeight;
		if (avoid.other)
		{
			area += OverlapArea(min, max, avoid.other->min, avoid.other->max) * TalkConfig::kOtherOverlapWeight;
		}
		if (avoid.ui)
		{
			for (const UiRect& rect : *avoid.ui)
			{
				area += OverlapArea(min, max, rect.min, rect.max);
			}
		}
		return area;
	}

	void TalkPlacement::PlaceAbove(const Camera& camera, const TalkTarget& speaker, const Vector2& size, float gap)
	{
		speakerRect_ = MakeRect(camera, speaker);
		const Vector2 half = size * 0.5f;
		const float centerX = (speakerRect_.min.x + speakerRect_.max.x) * 0.5f;
		center_ = KeepOnScreen({ centerX, speakerRect_.min.y - gap - half.y }, half);
		isPlaced_ = true;
	}

	//候補を決めた順番に試して、キャラにもUIにもかぶらない最初の場所を選ぶ。isBelowなら下から試す。どれもかぶるなら、かぶりがいちばん少ない場所にする
	void TalkPlacement::Follow(const Camera& camera, const TalkTarget& speaker, const TalkTarget* other, const std::vector<UiRect>* ui, const Vector2& size, bool isBelow, float toward, float deltaTime)
	{
		const Vector2 half = size * 0.5f;
		speakerRect_ = MakeRect(camera, speaker);
		const UiRect& speakerRect = speakerRect_;
		UiRect otherRect{};
		const UiRect* otherPointer = nullptr;
		if (other)
		{
			otherRect = MakeRect(camera, *other);
			otherPointer = &otherRect;
		}
		const Avoid avoid = { &speakerRect, otherPointer, ui };
		std::array<Vector2, kCandidateCount> centers{};
		std::array<float, kCandidateCount> overlaps{};
		for (int32_t i = 0; i < kCandidateCount; ++i)
		{
			const size_t at = static_cast<size_t>(i);
			centers[at] = KeepOnScreen(MakeCandidate(i, speakerRect, otherPointer, half, toward), half);
			overlaps[at] = GetOverlap(centers[at], half, avoid);
		}
		//試す順番。下に出すときは、2人より下、足の下、足の下で左右へずらした所を先に試す
		std::array<int32_t, kCandidateCount> order{};
		size_t filled = 0;
		if (isBelow)
		{
			order[filled++] = kBelowBoth;
			order[filled++] = kBelow;
			for (int32_t i = kBelowShiftFirst; i < kBelowBoth; ++i)
			{
				order[filled++] = i;
			}
		}
		for (int32_t i = 0; i < kCandidateCount; ++i)
		{
			if (isBelow && i >= kBelow)
			{
				continue;
			}
			order[filled++] = i;
		}
		//試す順番で、かぶらない最初の候補と、かぶりがいちばん少ない候補
		int32_t best = order[0];
		int32_t firstFree = -1;
		size_t firstFreeRank = 0;
		size_t choiceRank = kCandidateCount;
		for (size_t rank = 0; rank < order.size(); ++rank)
		{
			const int32_t index = order[rank];
			const size_t at = static_cast<size_t>(index);
			if (firstFree < 0 && overlaps[at] <= 0.0f)
			{
				firstFree = index;
				firstFreeRank = rank;
			}
			if (overlaps[at] < overlaps[static_cast<size_t>(best)])
			{
				best = index;
			}
			if (index == choice_)
			{
				choiceRank = rank;
			}
		}
		int32_t next = best;
		if (firstFree >= 0)
		{
			next = firstFree;
		}
		//今の場所がかぶっていなければ、すき間ぶん広げてもかぶらない前の候補が空いたときだけ移る。境目でふきだしが行ったり来たりしないようにする
		if (choiceRank < order.size() && firstFree >= 0 && overlaps[static_cast<size_t>(choice_)] <= 0.0f && firstFreeRank < choiceRank)
		{
			const Vector2 wide = half + Vector2{ TalkConfig::kHeadGap, TalkConfig::kHeadGap };
			if (GetOverlap(centers[static_cast<size_t>(firstFree)], wide, avoid) > 0.0f)
			{
				next = choice_;
			}
		}
		choice_ = next;
		const Vector2 goal = centers[static_cast<size_t>(next)];
		if (!isPlaced_)
		{
			center_ = goal;
			isPlaced_ = true;
			return;
		}
		const float rate = 1.0f - std::exp(-TalkConfig::kFollowSpeed * deltaTime);
		center_ = center_ + (goal - center_) * rate;
	}
}
