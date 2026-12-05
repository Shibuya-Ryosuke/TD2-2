#include "TalkTail.h"
#include <algorithm>
#include <cmath>

using namespace RyoEngine;

namespace App
{
	//ふきだしの絵を読む
	void TalkTail::Load(const TalkConfig::TalkImage& image)
	{
		imageSize_ = image.rightBottom - image.leftTop;
		for (UiSprite& dot : dots_)
		{
			dot.Load(image.path, { 0.0f, 0.0f }, Anchor::Center);
			dot.SetCrop(image.leftTop, image.rightBottom);
			dot.SetAlpha(0.0f);
		}
		isShown_ = false;
	}

	//ふきだしのふちから、話す人の頭のあたりへ向かう線の上に丸を並べる
	void TalkTail::Place(const Vector2& center, const Vector2& half, const UiRect& speaker, float alpha)
	{
		isShown_ = false;
		if (half.x <= 0.0f || half.y <= 0.0f || imageSize_.x <= 0.0f || imageSize_.y <= 0.0f)
		{
			return;
		}
		//話す人の四角の少し内側で、ふきだしにいちばん近い点へ向ける
		const Vector2 size = speaker.max - speaker.min;
		const Vector2 inset = size * TalkConfig::kTailHeadInset;
		const Vector2 target = {
			std::clamp(center.x, speaker.min.x + inset.x, speaker.max.x - inset.x),
			std::clamp(center.y, speaker.min.y + inset.y, speaker.max.y - inset.y) };
		const Vector2 toTarget = target - center;
		const float distance = std::sqrt(toTarget.x * toTarget.x + toTarget.y * toTarget.y);
		if (distance < 1.0f)
		{
			return;
		}
		const Vector2 direction = toTarget / distance;

		//ふきだしを楕円とみて、その向きのふちから並べ始める
		const float ex = direction.x / half.x;
		const float ey = direction.y / half.y;
		const float edge = 1.0f / std::sqrt(ex * ex + ey * ey) - TalkConfig::kTailEdgeTuck;
		const Vector2 start = center + direction * edge;

		//話す人の四角に入る所の少し手前で止める
		float enter = 0.0f;
		if (std::abs(direction.x) > 0.0001f)
		{
			float wall = speaker.max.x;
			if (direction.x > 0.0f)
			{
				wall = speaker.min.x;
			}
			enter = std::max(enter, (wall - start.x) / direction.x);
		}
		if (std::abs(direction.y) > 0.0001f)
		{
			float wall = speaker.max.y;
			if (direction.y > 0.0f)
			{
				wall = speaker.min.y;
			}
			enter = std::max(enter, (wall - start.y) / direction.y);
		}
		const float length = enter - TalkConfig::kTailEndGap;
		if (length < TalkConfig::kTailMinLength)
		{
			return;
		}

		//ふちから話す人までに丸を同じすき間で並べる。入りきらなければ丸を縮める
		const size_t count = dots_.size();
		const float height = half.y * 2.0f;
		float total = 0.0f;
		for (size_t i = 0; i < count; ++i)
		{
			total += height * TalkConfig::kTailDotSizes[i];
		}
		const float gapCount = static_cast<float>(count + 1);
		float shrink = 1.0f;
		const float room = length - TalkConfig::kTailMinSpace * gapCount;
		if (total > room)
		{
			shrink = std::max(room, 0.0f) / total;
		}
		//小さくなりすぎる丸は、かえって変に見えるので出さない
		if (shrink < TalkConfig::kTailMinShrink)
		{
			return;
		}
		const float space = (length - total * shrink) / gapCount;
		float along = 0.0f;
		for (size_t i = 0; i < count; ++i)
		{
			const float diameter = height * TalkConfig::kTailDotSizes[i] * shrink;
			along += space + diameter * 0.5f;
			UiSprite& dot = dots_[i];
			//丸は縦横べつべつに縮めてまん丸にする
			dot.SetScale({ diameter / imageSize_.x, diameter / imageSize_.y });
			dot.SetOffset(start + direction * along);
			dot.SetAlpha(alpha);
			dot.Update();
			along += diameter * 0.5f;
		}
		isShown_ = true;
	}

	//並べた丸を描く
	void TalkTail::Draw()
	{
		if (!isShown_)
		{
			return;
		}
		for (UiSprite& dot : dots_)
		{
			dot.Draw();
		}
	}
}
