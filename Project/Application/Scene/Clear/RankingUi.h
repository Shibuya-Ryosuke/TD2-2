#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include <vector>
#include "../../UI/UiSprite.h"
#include "../../UI/UiInOutMotion.h"
#include "../../Direction/Boss/PopBurst.h"
#include "HeartFountain.h"
#include "BubbleRise.h"

namespace App
{
	//クリアシーンの右側に出す、上位3つのクリアタイムと自分のタイム
	//らんきんぐのリボン、1st から 3rd の3行、あなたのタイムの順に上からぷりんと出てきて、メニューを選ぶとメニューと同じように左へ飛んでいく
	//3位までに入ったら、その行と自分のタイムがぷるんと弾んで、行の右にきろくこうしんのハートを出し
	//1位を更新したときは、星とハートとキラキラをはじけさせて、画面の下からたくさんのハートを噴き上げる。2位か3位のときは、はじけのかわりに画面の下から虹色のシャボン玉をのぼらせる
	class RankingUi
	{
	public:
		RankingUi() = default;
		~RankingUi() = default;

		//粒のモデルを持つのでコピーとムーブを禁止する
		RankingUi(const RankingUi&) = delete;
		RankingUi& operator=(const RankingUi&) = delete;
		RankingUi(RankingUi&&) = delete;
		RankingUi& operator=(RankingUi&&) = delete;

		//速い順のtimesと、自分のタイムmyTimeと、0から数えた自分の順位rankで絵を用意する。myTimeがマイナスなら自分のタイムは出さない
		void Initialize(const std::vector<int32_t>& times, int32_t myTime, int32_t rank);
		void Appear(); //順に出てくるのを始める
		void Leave(); //左へ飛んでいくのを始める
		//動きを進めて絵を置く。粒は今のカメラcameraの前に、画面の絵と重なるように出す
		void Update(float deltaTime, const RyoEngine::Camera& camera);
		void DrawPops(); //はじけた星とハートとキラキラを描く。3Dのものと一緒に描く
		void Draw(); //出ている絵を描く

	private:
		static constexpr int32_t kMaxGlyphs = 8; //分の2けた、カンマ、秒の2けた、カンマ、100分の1秒の2けた
		static constexpr int32_t kRowCount = 3; //上位の行の数

		static constexpr size_t kOutlineCount = 8; //ふちどりの白い絵をずらして置く向きの数

		//1つのタイムの数字とカンマ。まわり8つの向きに少しずらした白い絵の上に、ピンクの絵を重ねてふちどりにする
		struct TimeText
		{
			std::array<std::array<UiSprite, kOutlineCount>, kMaxGlyphs> outlines; //ふちどりにする白い絵
			std::array<UiSprite, kMaxGlyphs> fills; //ピンクの絵
			std::array<bool, kMaxGlyphs> isComma{}; //カンマか
			int32_t count = 0; //使う絵の数で、0なら出さない
		};

		//部品の番号で、この順に出てくる
		static constexpr size_t kRibbonItem = 0; //らんきんぐのリボン
		static constexpr size_t kRowItem = 1; //1st から 3rd の3行
		static constexpr size_t kYourItem = 2; //あなたのタイム
		static constexpr size_t kItemCount = 3; //部品の数

		void LoadTime(TimeText& text, int32_t time); //timeの数字とカンマの絵を用意する。timeがマイナスなら出さない
		//textをcenterをまん中に、数字の大きさscaleで並べ、offsetだけずらしてstretchで伸び縮みさせる
		void PlaceTime(TimeText& text, const RyoEngine::Vector2& center, float scale, const RyoEngine::Vector2& offset, const RyoEngine::Vector2& stretch);
		void DrawTime(TimeText& text); //textを描く
		void RegisterParams(); //置き方と演出の値をParamEditorに出す
		void UpdateEffect(float deltaTime, const RyoEngine::Camera& camera); //3位までに入ったときの弾みと粒を進める
		RyoEngine::Vector2 GetRowCenter(int32_t row) const; //row行目のタイムのまん中
		//画面の1920x1080の位置screenに重なる、カメラの前の3Dの位置
		RyoEngine::Vector3 ToWorld(const RyoEngine::Camera& camera, const RyoEngine::Vector2& screen) const;

		UiSprite ribbon_; //らんきんぐのリボン
		std::array<UiSprite, kRowCount> labels_; //1st、2nd、3rd
		std::array<TimeText, kRowCount> rowTimes_; //上位の行のタイム
		UiSprite yourLabel_; //あなたのタイムの文字
		TimeText yourTime_; //自分のタイム
		UiSprite newRecord_; //きろくこうしんのハート
		std::array<UiInOutMotion, kItemCount> motions_; //部品ごとの、上から出てきて左へ飛んでいく動き
		PopBurst pops_; //3位までに入ったときにはじける星とハートとキラキラ
		HeartFountain fountain_; //1位を更新したときに画面の下から噴き上がるハート
		BubbleRise bubbles_; //2位か3位に入ったときに画面の下からのぼるシャボン玉

		int32_t rank_ = -1; //0から数えた自分の順位で、3位までに入らなければマイナス
		float appearTimer_ = -1.0f; //出始めてからの秒数で、マイナスならまだ
		bool isLeaving_ = false; //飛んでいくのを始めたか
		float effectTimer_ = -1.0f; //弾みと粒を始めてからの秒数で、マイナスならまだ
		float delayTimer_ = 0.0f; //あなたのタイムが着いてからの秒数
		int32_t waveCount_ = 0; //はじけさせた回数

		//ParamEditorで調整する値。位置は1920x1080の画面のピクセル
		RyoEngine::Vector2 ribbonCenter_ = { 1490.0f, 330.0f }; //リボンのまん中
		float ribbonScale_ = 1.15f; //リボンの大きさ
		RyoEngine::Vector2 firstLabelCenter_ = { 1200.0f, 470.0f }; //1st の文字のまん中
		float labelScale_ = 1.1f; //1st から 3rd の文字の大きさ
		float rowSpacing_ = 105.0f; //行と行の間
		float rowTimeX_ = 1480.0f; //行のタイムのまん中のX
		float rowDigitScale_ = 0.42f; //行のタイムの数字の大きさ
		RyoEngine::Vector2 yourLabelCenter_ = { 1330.0f, 770.0f }; //あなたのタイムの文字のまん中
		float yourLabelScale_ = 1.3f; //あなたのタイムの文字の大きさ
		RyoEngine::Vector2 yourTimeCenter_ = { 1480.0f, 865.0f }; //自分のタイムのまん中
		float yourDigitScale_ = 0.58f; //自分のタイムの数字の大きさ
		float digitAdvance_ = 118.0f; //数字1つ分の幅で、数字の大きさを掛ける前
		float commaAdvance_ = 90.0f; //カンマ1つ分の幅で、数字の大きさを掛ける前
		float commaScaleRate_ = 2.0f; //数字に対するカンマの大きさ
		float commaDrop_ = 45.0f; //カンマを数字のまん中から下げる長さで、数字の大きさを掛ける前
		float outlineWidth_ = 12.0f; //白いふちどりの太さで、数字の大きさを掛ける前
		RyoEngine::Vector4 digitColor_ = { 1.0f, 0.7f, 0.93f, 1.0f }; //数字とカンマのピンク
		RyoEngine::Vector2 newRecordOffset_ = { 270.0f, 0.0f }; //行のタイムのまん中から、きろくこうしんのハートまでのずれ
		float newRecordScale_ = 1.3f; //きろくこうしんのハートの大きさ
		float rowDelay_ = 0.45f; //リボンが出始めてから、3行が出始めるまでの秒数
		float yourDelay_ = 0.9f; //リボンが出始めてから、あなたのタイムが出始めるまでの秒数
		float effectDelay_ = 0.35f; //あなたのタイムが着いてから、弾みと粒を始めるまでの秒数
	};
}
