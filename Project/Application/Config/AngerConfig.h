#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>

//床を壊すほどボスが怒って防御力が下がり、落としたときのダメージが増える値と、怒りの見た目の値
namespace App::AngerConfig
{
	//怒りの段階ごとの壊した数と倍率は、ボス調整の全形態共通に移した

	//見た目
	inline constexpr const char* kBossShader = "BossAnger"; //黒以外を赤くして怒りの明滅を足すボスのシェーダー
	inline constexpr float kLevelEaseSpeed = 3.0f; //見た目の怒りが今の段階へ近づく1秒の割合
	inline constexpr float kPuffTime = 0.7f; //段階が上がった瞬間のプンプンの秒数

	//湯気で、頭のてっぺんから細長いうすい湯気がゆらゆら左右にゆれながら上へのぼって消える
	inline constexpr const char* kSteamShader = "AngerSteam"; //細長くゆらゆらした湯気の1つを描くシェーダー
	inline constexpr int32_t kSteamCount = 56; //同時に出せる湯気の数
	inline constexpr float kSteamRateMin = 2.5f; //いちばん弱い怒りで1秒に湧く湯気の数
	inline constexpr float kSteamRateMax = 8.0f; //いちばん強い怒りで1秒に湧く湯気の数
	inline constexpr int32_t kPuffBurst = 7; //段階が上がった瞬間にいっせいに湧く湯気の数
	inline constexpr int32_t kCooldownBurst = 12; //登場の会話のあと、戦闘が始まって怒りが収まるときにプシューと吐く湯気の数
	inline constexpr float kCooldownSpeed = 2.6f; //プシューと吐いた湯気がのぼる速さにかける倍率
	inline constexpr float kCooldownSize = 1.2f; //プシューと吐いた湯気の大きさの倍率
	inline constexpr float kSteamLife = 1.5f; //湯気が湧いてから消えるまでの秒数
	inline constexpr float kSteamLifeRandom = 0.4f; //消えるまでの秒数のばらつき
	inline constexpr float kSteamRiseSpeed = 1.3f; //湯気が上へのぼる速さ
	inline constexpr float kSteamRiseRandom = 0.5f; //のぼる速さのばらつき
	inline constexpr float kSteamSideDrift = 0.15f; //湯気が頭の外へ流れる速さ
	inline constexpr float kSteamHeadHeight = 6.1f; //ボスの足元から湯気が湧く高さで、頭のてっぺんの少し上
	inline constexpr float kSteamHeadRadius = 0.55f; //頭のまん中から湯気が湧く所までのいちばん遠い横の長さで、頭の幅の半分くらい
	inline constexpr float kSteamSwayWidth = 0.35f; //のぼりながら左右にゆれる幅
	inline constexpr float kSteamSwaySpeed = 4.0f; //左右にゆれる速さ
	inline constexpr float kSteamStartSize = 0.35f; //湧いたときの湯気の板の1辺
	inline constexpr float kSteamEndSize = 1.1f; //消えるときの湯気の板の1辺
	inline constexpr float kSteamStrongSize = 1.25f; //いちばん強い怒りで湯気の大きさにかける倍率
	inline constexpr float kSteamOpacityMin = 0.3f; //いちばん弱い怒りの湯気の濃さ
	inline constexpr float kSteamOpacityMax = 0.6f; //いちばん強い怒りの湯気の濃さ
	inline constexpr float kPuffSpeed = 2.0f; //プンプンで湧いた湯気がのぼる速さにかける倍率

	//段階が上がるほど湯気が湧く所を増やす。今の段階の怒りの強さがこの値をこえたら湧かせる
	inline constexpr float kShoulderLevel = 0.49f; //段階2の「まぁ」から両肩
	inline constexpr float kBackLevel = 0.74f; //段階3の「けっこう」から背中
	inline constexpr float kTopLevel = 0.99f; //段階4の「ちょう」で全部の量と太さを増やして、頭からシュッシュッと噴き出す
	inline constexpr float kShoulderHeight = 3.75f; //ボスの足元から両肩の湯気が湧く高さ
	inline constexpr float kShoulderSide = 1.15f; //体のまん中から両肩の湯気が湧く所までの横の長さ
	inline constexpr float kShoulderRadius = 0.3f; //肩の湯気が湧く所のばらつき
	inline constexpr float kShoulderRate = 4.0f; //両肩あわせて1秒に湧く湯気の数
	inline constexpr float kShoulderSize = 0.9f; //肩の湯気の大きさにかける倍率
	inline constexpr float kBackHeight = 3.3f; //ボスの足元から背中の湯気が湧く高さ
	inline constexpr float kBackDepth = 0.7f; //体のまん中から背中の湯気が湧く所までの後ろへの長さ
	inline constexpr float kBackRadius = 0.6f; //背中の湯気が湧く所のばらつき
	inline constexpr float kBackRate = 3.5f; //背中から1秒に湧く湯気の数
	inline constexpr float kBackSize = 1.0f; //背中の湯気の大きさにかける倍率
	inline constexpr float kTopRateScale = 1.5f; //段階4で全部の湧く数にかける倍率
	inline constexpr float kTopSizeScale = 1.15f; //段階4で全部の大きさにかける倍率
	inline constexpr float kJetInterval = 0.55f; //段階4で頭からシュッと噴き出す間かくの秒数
	inline constexpr int32_t kJetCount = 3; //1回のシュッで頭から噴き出す湯気の数
	inline constexpr float kJetSpeed = 2.2f; //シュッで噴き出す湯気がのぼる速さにかける倍率
	inline constexpr int32_t kPuffBurstSide = 2; //段階が上がった瞬間に、湧いている肩と背中からいっせいに湧く湯気の数
}
