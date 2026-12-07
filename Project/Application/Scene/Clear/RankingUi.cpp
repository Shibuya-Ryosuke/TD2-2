#include "RankingUi.h"
#include "../../Config/RankingConfig.h"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <numbers>
#include <string>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//基準の画面の大きさ
		constexpr float kScreenWidth = 1920.0f;
		constexpr float kScreenHeight = 1080.0f;

		//行き過ぎてから戻る進み具合
		float EaseOutBack(float t)
		{
			const float x = std::clamp(t, 0.0f, 1.0f) - 1.0f;
			const float back = 1.7f;
			return 1.0f + (back + 1.0f) * x * x * x + back * x * x;
		}

		//止まったあとにぷるんぷるんと弾む縦横の倍率
		Vector2 Jelly(float time)
		{
			using namespace RankingConfig;
			const float squash = kJelly * std::exp(-kJellyFade * time) * std::sin(kJellyWave * time);
			return { 1.0f + squash, 1.0f - squash };
		}
	}

	//絵を読み込んで、出ていない所に置く
	void RankingUi::Initialize(const std::vector<int32_t>& times, int32_t myTime, int32_t rank)
	{
		using namespace RankingConfig;
		const std::string folder = kFolder;
		ribbon_.Load(folder + kRibbon, ribbonCenter_);
		for (int32_t i = 0; i < kRowCount; ++i)
		{
			const size_t index = static_cast<size_t>(i);
			labels_[index].Load(folder + kRankLabels[index], firstLabelCenter_);
			int32_t time = -1;
			if (i < static_cast<int32_t>(times.size()))
			{
				time = times[index];
			}
			LoadTime(rowTimes_[index], time);
		}
		yourLabel_.Load(folder + kYourLabel, yourLabelCenter_);
		LoadTime(yourTime_, myTime);
		newRecord_.Load(folder + kNewRecord, yourTimeCenter_);
		pops_.Initialize();
		for (UiInOutMotion& motion : motions_)
		{
			motion.Reset(1);
		}
		rank_ = -1;
		if (myTime >= 0 && rank >= 0 && rank < kRowCount)
		{
			rank_ = rank;
		}
		appearTimer_ = -1.0f;
		isLeaving_ = false;
		effectTimer_ = -1.0f;
		delayTimer_ = 0.0f;
		waveCount_ = 0;
		RegisterParams();
	}

	//置き方と演出の値をParamEditorに出す
	void RankingUi::RegisterParams()
	{
		//置き方とふちどりを変えたので、前に保存した値を使わないように名前を変えている
		ParamEditor::BeginGroup("リザルトのランキング 4");
		ParamEditor::RegisterValue("リボンのまん中", &ribbonCenter_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("リボンの大きさ", &ribbonScale_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("1stの文字のまん中", &firstLabelCenter_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("順位の文字の大きさ", &labelScale_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("行と行の間", &rowSpacing_, 0.5f, 0.0f, 500.0f);
		ParamEditor::RegisterValue("行のタイムのまん中のX", &rowTimeX_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("行のタイムの数字の大きさ", &rowDigitScale_, 0.005f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("あなたのタイムの文字のまん中", &yourLabelCenter_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("あなたのタイムの文字の大きさ", &yourLabelScale_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("自分のタイムのまん中", &yourTimeCenter_, 0.5f, -1000.0f, 3000.0f);
		ParamEditor::RegisterValue("自分のタイムの数字の大きさ", &yourDigitScale_, 0.005f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("数字1つ分の幅", &digitAdvance_, 0.5f, 0.0f, 500.0f);
		ParamEditor::RegisterValue("カンマ1つ分の幅", &commaAdvance_, 0.5f, 0.0f, 500.0f);
		ParamEditor::RegisterValue("数字に対するカンマの大きさ", &commaScaleRate_, 0.01f, 0.0f, 10.0f);
		ParamEditor::RegisterValue("カンマを下げる長さ", &commaDrop_, 0.5f, -500.0f, 500.0f);
		ParamEditor::RegisterValue("白いふちどりの太さ", &outlineWidth_, 0.1f, 0.0f, 100.0f);
		ParamEditor::RegisterColor("数字のピンク", &digitColor_);
		ParamEditor::RegisterValue("行からきろくこうしんまでのずれ", &newRecordOffset_, 0.5f, -1000.0f, 1000.0f);
		ParamEditor::RegisterValue("きろくこうしんの大きさ", &newRecordScale_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("3行が出始めるまでの秒数", &rowDelay_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("あなたのタイムが出始めるまでの秒数", &yourDelay_, 0.01f, 0.0f, 5.0f);
		ParamEditor::RegisterValue("着いてから弾むまでの秒数", &effectDelay_, 0.01f, 0.0f, 5.0f);
		//出てくる動きと飛んでいく動きは、部品ごとに調整できる
		const std::array<const char*, kItemCount> names = { { "リボンの動き", "3行の動き", "あなたのタイムの動き" } };
		for (size_t i = 0; i < motions_.size(); ++i)
		{
			ParamEditor::BeginGroup(names[i]);
			motions_[i].RegisterParams();
			ParamEditor::EndGroup();
		}
		ParamEditor::EndGroup();
	}

	//分と、2けたの秒と、2けたの100分の1秒を、カンマで区切った絵にする
	void RankingUi::LoadTime(TimeText& text, int32_t time)
	{
		using namespace RankingConfig;
		text.count = 0;
		if (time < 0)
		{
			return;
		}
		const int32_t minutes = time / 6000;
		const int32_t seconds = time / 100 % 60;
		const int32_t hundredths = time % 100;
		std::vector<int32_t> glyphs{};
		if (minutes >= 10)
		{
			glyphs.push_back(minutes / 10);
		}
		glyphs.push_back(minutes % 10);
		glyphs.push_back(-1);
		glyphs.push_back(seconds / 10);
		glyphs.push_back(seconds % 10);
		glyphs.push_back(-1);
		glyphs.push_back(hundredths / 10);
		glyphs.push_back(hundredths % 10);
		const std::string commaPath = std::string(kFolder) + kComma;
		for (size_t i = 0; i < glyphs.size(); ++i)
		{
			std::string path = commaPath;
			text.isComma[i] = glyphs[i] < 0;
			if (!text.isComma[i])
			{
				path = std::string(kDigitFolder) + std::to_string(glyphs[i]) + ".png";
			}
			for (UiSprite& outline : text.outlines[i])
			{
				outline.Load(path, { 0.0f, 0.0f });
			}
			text.fills[i].Load(path, { 0.0f, 0.0f });
		}
		text.count = static_cast<int32_t>(glyphs.size());
	}

	//数字とカンマの幅を足した全体の幅で、まん中に合わせて左から並べる
	void RankingUi::PlaceTime(TimeText& text, const Vector2& center, float scale, const Vector2& offset, const Vector2& stretch)
	{
		float width = 0.0f;
		for (int32_t i = 0; i < text.count; ++i)
		{
			width += digitAdvance_;
			if (text.isComma[static_cast<size_t>(i)])
			{
				width += commaAdvance_ - digitAdvance_;
			}
		}
		width *= scale * stretch.x;
		float x = center.x - width * 0.5f;
		const Vector4 white = { 1.0f, 1.0f, 1.0f, digitColor_.w };
		for (int32_t i = 0; i < text.count; ++i)
		{
			const size_t index = static_cast<size_t>(i);
			float advance = digitAdvance_;
			float glyphScale = scale;
			float drop = 0.0f;
			if (text.isComma[index])
			{
				advance = commaAdvance_;
				glyphScale = scale * commaScaleRate_;
				drop = commaDrop_ * scale;
			}
			advance *= scale * stretch.x;
			const Vector2 position = { x + advance * 0.5f, center.y + drop * stretch.y };
			x += advance;
			//白い絵は同じ大きさのまま、まわり8つの向きへ太さの分だけずらすので、ふちどりがどこも同じ太さになる
			const float thickness = outlineWidth_ * scale;
			for (size_t k = 0; k < kOutlineCount; ++k)
			{
				const float angle = std::numbers::pi_v<float> * 2.0f * static_cast<float>(k) / static_cast<float>(kOutlineCount);
				UiSprite& outline = text.outlines[index][k];
				outline.Position() = position + Vector2{ std::cos(angle) * thickness, std::sin(angle) * thickness };
				outline.SetOffset(offset);
				outline.SetStretch(stretch);
				outline.SetScale({ glyphScale, glyphScale });
				outline.SetColor(white);
				outline.Update();
			}
			UiSprite& fill = text.fills[index];
			fill.Position() = position;
			fill.SetOffset(offset);
			fill.SetStretch(stretch);
			fill.SetScale({ glyphScale, glyphScale });
			fill.SetColor(digitColor_);
			fill.Update();
		}
	}

	//白いふちどりを先に、ピンクを上に描く
	void RankingUi::DrawTime(TimeText& text)
	{
		for (int32_t i = 0; i < text.count; ++i)
		{
			for (UiSprite& outline : text.outlines[static_cast<size_t>(i)])
			{
				outline.Draw();
			}
		}
		for (int32_t i = 0; i < text.count; ++i)
		{
			text.fills[static_cast<size_t>(i)].Draw();
		}
	}

	//順に出てくるのを始める
	void RankingUi::Appear()
	{
		if (appearTimer_ < 0.0f && !isLeaving_)
		{
			appearTimer_ = 0.0f;
		}
	}

	//出ている部品を左へ飛ばし、まだ出ていない部品はもう出さない
	void RankingUi::Leave()
	{
		isLeaving_ = true;
		for (UiInOutMotion& motion : motions_)
		{
			motion.Leave();
		}
	}

	//row行目のタイムのまん中
	Vector2 RankingUi::GetRowCenter(int32_t row) const
	{
		return { rowTimeX_, firstLabelCenter_.y + rowSpacing_ * static_cast<float>(row) };
	}

	//リボン、3行、あなたのタイムの順に出して、それぞれの動きに合わせて絵を置く
	void RankingUi::Update(float deltaTime, const Camera& camera)
	{
		if (appearTimer_ >= 0.0f && !isLeaving_)
		{
			appearTimer_ += deltaTime;
			motions_[kRibbonItem].Appear();
			if (appearTimer_ >= rowDelay_)
			{
				motions_[kRowItem].Appear();
			}
			if (appearTimer_ >= yourDelay_ && yourTime_.count > 0)
			{
				motions_[kYourItem].Appear();
			}
		}
		for (UiInOutMotion& motion : motions_)
		{
			motion.Update(deltaTime);
		}
		UpdateEffect(deltaTime, camera);

		Vector2 offset{};
		Vector2 stretch{};
		motions_[kRibbonItem].Make(0, offset, stretch);
		ribbon_.Position() = ribbonCenter_;
		ribbon_.SetScale({ ribbonScale_, ribbonScale_ });
		ribbon_.SetOffset(offset);
		ribbon_.SetStretch(stretch);
		ribbon_.Update();

		//3位までに入った行と自分のタイムは、着いてから弾む
		Vector2 jelly = { 1.0f, 1.0f };
		if (effectTimer_ >= 0.0f)
		{
			jelly = Jelly(effectTimer_);
		}
		motions_[kRowItem].Make(0, offset, stretch);
		for (int32_t i = 0; i < kRowCount; ++i)
		{
			const size_t index = static_cast<size_t>(i);
			Vector2 rowStretch = stretch;
			if (i == rank_)
			{
				rowStretch = { stretch.x * jelly.x, stretch.y * jelly.y };
			}
			labels_[index].Position() = firstLabelCenter_ + Vector2{ 0.0f, rowSpacing_ * static_cast<float>(i) };
			labels_[index].SetScale({ labelScale_, labelScale_ });
			labels_[index].SetOffset(offset);
			labels_[index].SetStretch(rowStretch);
			labels_[index].Update();
			PlaceTime(rowTimes_[index], GetRowCenter(i), rowDigitScale_, offset, rowStretch);
		}

		//きろくこうしんのハートは、弾み始めたら入った行の右にぽんと出て、ふわふわ上下する
		if (rank_ >= 0)
		{
			using namespace RankingConfig;
			float pop = 0.0f;
			float bob = 0.0f;
			if (effectTimer_ >= 0.0f)
			{
				pop = EaseOutBack(effectTimer_ / kNewRecordPopTime);
				bob = std::sin(effectTimer_ * kNewRecordBobSpeed) * kNewRecordBob;
			}
			newRecord_.Position() = GetRowCenter(rank_) + newRecordOffset_ + Vector2{ 0.0f, bob };
			newRecord_.SetScale({ newRecordScale_ * pop, newRecordScale_ * pop });
			newRecord_.SetOffset(offset);
			newRecord_.SetStretch(stretch);
			newRecord_.Update();
		}

		motions_[kYourItem].Make(0, offset, stretch);
		yourLabel_.Position() = yourLabelCenter_;
		yourLabel_.SetScale({ yourLabelScale_, yourLabelScale_ });
		yourLabel_.SetOffset(offset);
		yourLabel_.SetStretch(stretch);
		yourLabel_.Update();
		Vector2 yourStretch = stretch;
		if (rank_ >= 0)
		{
			yourStretch = { stretch.x * jelly.x, stretch.y * jelly.y };
		}
		PlaceTime(yourTime_, yourTimeCenter_, yourDigitScale_, offset, yourStretch);
	}

	//あなたのタイムが着いてから少し待って弾ませ、順位に合わせた回数だけ、入った行と自分のタイムから粒をはじけさせる
	void RankingUi::UpdateEffect(float deltaTime, const Camera& camera)
	{
		using namespace RankingConfig;
		pops_.Update(deltaTime);
		if (rank_ < 0 || isLeaving_ || !motions_[kYourItem].HasLanded(0))
		{
			return;
		}
		//着いてから少し待つ間は、まだ始めていないことにしておく
		delayTimer_ += deltaTime;
		if (delayTimer_ < effectDelay_)
		{
			return;
		}
		if (effectTimer_ < 0.0f)
		{
			effectTimer_ = 0.0f;
		}
		effectTimer_ += deltaTime;
		const size_t index = static_cast<size_t>(rank_);
		while (waveCount_ < kWaves[index] && effectTimer_ >= kWaveInterval * static_cast<float>(waveCount_))
		{
			float hue = kHueA[index];
			if (waveCount_ % 2 == 1)
			{
				hue = kHueB[index];
			}
			for (const Vector2& screen : { GetRowCenter(rank_), yourTimeCenter_ })
			{
				pops_.Burst(ToWorld(camera, screen), kStars[index], kHearts[index], kSparkles[index], hue);
			}
			++waveCount_;
		}
	}

	//カメラの向きから前と右と上を出し、画面の位置を、粒の大きさがちょうどよく見える遠さの所へ移す
	Vector3 RankingUi::ToWorld(const Camera& camera, const Vector2& screen) const
	{
		const Vector3& rotate = camera.GetRotate();
		const Vector3 forward = { std::sin(rotate.y) * std::cos(rotate.x), -std::sin(rotate.x), std::cos(rotate.y) * std::cos(rotate.x) };
		const Vector3 right = { std::cos(rotate.y), 0.0f, -std::sin(rotate.y) };
		const Vector3 up = {
			forward.y * right.z - forward.z * right.y,
			forward.z * right.x - forward.x * right.z,
			forward.x * right.y - forward.y * right.x };
		const float halfTan = std::tan(camera.GetFovY() * 0.5f);
		const float halfHeight = kScreenHeight * 0.5f * RankingConfig::kPopPixel;
		const float distance = halfHeight / halfTan;
		const float ndcX = screen.x / (kScreenWidth * 0.5f) - 1.0f;
		const float ndcY = 1.0f - screen.y / (kScreenHeight * 0.5f);
		return camera.GetTranslate() + forward * distance +
			right * (ndcX * halfHeight * camera.GetAspectRatio()) + up * (ndcY * halfHeight);
	}

	//はじけた星とハートとキラキラを描く
	void RankingUi::DrawPops()
	{
		pops_.Draw();
	}

	//出ている部品だけを描く
	void RankingUi::Draw()
	{
		if (motions_[kRibbonItem].IsVisible())
		{
			ribbon_.Draw();
		}
		if (motions_[kRowItem].IsVisible())
		{
			for (int32_t i = 0; i < kRowCount; ++i)
			{
				const size_t index = static_cast<size_t>(i);
				labels_[index].Draw();
				DrawTime(rowTimes_[index]);
			}
			if (rank_ >= 0 && effectTimer_ >= 0.0f)
			{
				newRecord_.Draw();
			}
		}
		if (motions_[kYourItem].IsVisible())
		{
			yourLabel_.Draw();
			DrawTime(yourTime_);
		}
	}
}
