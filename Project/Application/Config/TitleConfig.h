#pragma once
#include <RyoEngine.h>
#include <array>
#include "CastleConfig.h"
#include "SkyConfig.h"

//タイトルの数値で、起動したらプレイヤーが大きいお城の門へスキップで入っていき、黒く暗転して、積み木の道を左から歩いてきて待ち、スタートで足元が壊れてくるくる回りながら落ちる
namespace App::TitleConfig
{
	//入城で、雲の道の先の大きいお城の門へプレイヤーがスキップで入っていくのを後ろから見る
	inline constexpr CastleConfig::Placement kIntroCastle = { { 0.0f, -1.24f, 28.0f }, 1.2f, -90.0f }; //門の敷居の上が雲の道と同じ高さになるお城
	inline constexpr RyoEngine::Vector3 kIntroStart = { 0.0f, 0.0f, 19.5f }; //プレイヤーが歩き始める所
	inline constexpr float kIntroWalkDistance = 8.0f; //お城の方へスキップで進む長さで、門をくぐった先まで
	inline constexpr float kIntroWalkTime = 3.4f; //スキップで進む秒数
	inline constexpr float kIntroGateZ = 26.3f; //門のZで、ここを越えたら暗くなり始める
	inline constexpr float kMaxDeltaTime = 1.0f / 30.0f; //1フレームに進めるいちばん長い秒数
	inline constexpr float kLoadFadeInTime = 0.8f; //起動のロード画面から来たとき、黒から入城が見えてくるまでの秒数
	inline constexpr float kIntroFadeTime = 0.8f; //門をくぐってから真っ黒になるまでの秒数
	inline constexpr float kIntroHoldTime = 0.2f; //真っ黒のまま待つ秒数
	inline constexpr float kSkipFadeTime = 0.25f; //飛ばしたときに真っ黒になるまでの秒数
	inline constexpr RyoEngine::Vector3 kIntroEyeOffset = { 1.2f, 3.2f, -17.0f }; //プレイヤーの足元から見たカメラの位置で、背中の少し上
	inline constexpr RyoEngine::Vector3 kIntroTarget = { 0.0f, 8.0f, 28.0f }; //カメラが見上げるお城の門の上のあたり
	//雲の道で、まん中の4つは門まで上の面がそろった歩く所、ほかはまわりに横に長く並べた雲
	inline constexpr std::array<SkyConfig::IslandCloud, 16> kIntroIsland = { {
		{ { 0.0f, -0.04f, 16.5f }, 2.2f, 90.0f, 3.7f },
		{ { 0.0f, -0.04f, 20.0f }, 2.2f, 90.0f, 4.5f },
		{ { 0.0f, -0.04f, 23.5f }, 2.2f, 90.0f, 4.8f },
		{ { 0.0f, -0.04f, 25.6f }, 2.2f, 90.0f, 5.7f },
		{ { -11.5f, -0.23f, 15.5f }, 2.27f, 172.5f, 2.8f },
		{ { -6.5f, -0.29f, 15.5f }, 2.16f, 186.4f, 0.7f },
		{ { 6.5f, -0.17f, 15.5f }, 2.0f, 180.7f, 3.4f },
		{ { 11.5f, -0.05f, 15.5f }, 1.99f, 176.5f, 5.5f },
		{ { -12.5f, -0.24f, 19.5f }, 1.96f, 184.8f, 0.8f },
		{ { -7.5f, -0.2f, 19.5f }, 1.95f, 172.0f, 5.2f },
		{ { 7.5f, -0.1f, 19.5f }, 1.99f, 187.7f, 5.2f },
		{ { 12.5f, -0.12f, 19.5f }, 2.28f, 180.6f, 4.1f },
		{ { -11.5f, -0.1f, 23.5f }, 2.28f, 183.1f, 5.8f },
		{ { -6.5f, -0.27f, 23.5f }, 2.02f, 177.8f, 1.0f },
		{ { 6.5f, -0.09f, 23.5f }, 1.93f, 176.8f, 3.6f },
		{ { 11.5f, -0.05f, 23.5f }, 2.17f, 177.4f, 1.9f } } };

	//真っ黒にする画像
	inline constexpr const char* kBlackTexture = "Resources/ApplicationResources/Direction/black.png"; //1x1の黒い画像

	//タイトル画面の積み木の道とカメラ
	inline constexpr RyoEngine::Vector3 kEye = { 0.4f, 2.8f, -9.4f }; //カメラの位置
	inline constexpr RyoEngine::Vector3 kTarget = { 0.6f, 1.5f, 0.0f }; //カメラが見る所
	inline constexpr float kTileSize = 1.0f; //道の積み木の1辺
	inline constexpr float kTileGap = 0.06f; //道の積み木のすき間の割合
	inline constexpr float kTileThickness = 0.45f; //道の積み木の厚さ
	inline constexpr int32_t kRoadRows = 3; //道の幅のマスの数
	inline constexpr float kRoadStartX = -16.0f; //道の左のはしで、画面の外
	inline constexpr float kRoadEndX = 18.0f; //道の右のはしで、画面の外
	inline constexpr float kRoadZ = 0.0f; //道のまん中のZ

	//タイトル画面のプレイヤー
	inline constexpr RyoEngine::Vector3 kPlayer = { 3.0f, 0.0f, 0.0f }; //止まって待つ所で、画面の右寄り
	inline constexpr float kEnterDistance = 13.0f; //左の画面の外から歩いてくる長さ
	inline constexpr float kEnterTime = 3.4f; //スキップで歩いてくる秒数
	inline constexpr float kSettleTime = 0.4f; //止まってぴょんとカメラの方を向く秒数
	inline constexpr float kFrontYaw = 180.0f; //画面の手前をまっすぐ向く向きの度
	inline constexpr float kIdleFaceTurn = 8.0f; //待っているときに画面の手前から、ほんの少しだけ左へ向ける度

	//スタートで、道の外側からプレイヤーの方へ順に積み木が下へ抜けていき、足元の積み木が抜けたらプレイヤーも落ちる
	inline constexpr float kCollapseReach = 9.0f; //抜ける波が始まる、プレイヤーからの横のマスの数で、これより遠い積み木は最初に抜ける
	inline constexpr float kCollapseSpeed = 9.0f; //抜ける波が1秒に進むマスの数
	inline constexpr float kCollapseRowLag = 0.4f; //道の手前と奥の列を、プレイヤーの列より少し先に抜かすマスの数
	inline constexpr float kTileGravity = 22.0f; //抜けた積み木が落ちる重力で、プレイヤーより速く落ちて足元からはなれる
	inline constexpr float kTileMaxFallSpeed = 14.0f; //抜けた積み木のいちばん速い速さ
	inline constexpr float kTileTumble = 60.0f; //抜けた積み木が1秒に傾くいちばん大きい度
	inline constexpr float kTileHideDepth = -20.0f; //抜けた積み木を描かなくなる高さ
	inline constexpr float kGravity = 9.0f; //落ちるプレイヤーの重力
	inline constexpr float kMaxFallSpeed = 6.0f; //落ちるプレイヤーのいちばん速い速さ
	inline constexpr float kSpinTurn = 360.0f; //落ちながら横にくるっと回る度で、1回転
	inline constexpr float kSpinTime = 1.1f; //落ちながら横にくるっと1回転しきる秒数
	inline constexpr float kFlailBlendTime = 0.2f; //呼吸からじたばたに変わりきる秒数
	inline constexpr float kZoomTime = 1.1f; //落ち始めてからカメラが寄りきるまでの秒数
	inline constexpr RyoEngine::Vector3 kZoomOffset = { 0.4f, 2.0f, -7.4f }; //寄りきったときのプレイヤーの足元から見たカメラの位置
	inline constexpr float kZoomLook = 1.6f; //寄ったカメラが見る所のプレイヤーの足元からの高さ
	inline constexpr float kTransitionDelay = 1.2f; //落ち始めてから場面切り替えを始めるまでの秒数

	//まわりの空に浮かべる雲で、奥と下に散らして、落ちるときに横を通りすぎるものもある
	inline constexpr std::array<SkyConfig::IslandCloud, 10> kSkyClouds = { {
		{ { -14.0f, -4.0f, 18.0f }, 3.0f, 175.0f, 0.0f },
		{ { -4.0f, -5.0f, 24.0f }, 3.5f, 190.0f, 1.1f },
		{ { 8.0f, -3.5f, 20.0f }, 3.2f, 170.0f, 2.2f },
		{ { 18.0f, -4.5f, 26.0f }, 3.6f, 185.0f, 3.3f },
		{ { -22.0f, -6.0f, 30.0f }, 3.8f, 195.0f, 4.4f },
		{ { 1.0f, -8.0f, 13.0f }, 2.8f, 180.0f, 5.5f },
		{ { 12.0f, -7.0f, 9.0f }, 2.5f, 172.0f, 0.6f },
		{ { -7.0f, -9.0f, 6.0f }, 2.4f, 188.0f, 1.7f },
		{ { 6.5f, -12.0f, 2.5f }, 2.6f, 176.0f, 2.8f },
		{ { 0.5f, -16.0f, 4.0f }, 3.0f, 182.0f, 3.9f } } };

	//やめるを選んだら、手前を向いて体を少し傾けたまま、肩の高さで横に出した右手を上下にパタパタふってばいばいし、黒へ消えてゲームを閉じる
	//腕が短くて頭とツインテールが大きいので、腕を肩より上げるとツインテールの裏にかくれる。だから肩の高さでふる
	inline constexpr float kByeTime = 2.0f; //ばいばいを始めてからゲームを閉じるまでの秒数
	inline constexpr float kByeFadeTime = 0.5f; //閉じる前に黒へ消えていく秒数で、ばいばいの秒数の最後に入る
	inline constexpr float kByeBlendTime = 0.25f; //待っている姿勢からばいばいの姿勢に変わりきる秒数
	inline constexpr float kByeArmOut = 60.0f; //右腕を横から上げる度で、肩の高さのまん中
	inline constexpr float kByeArmForward = 45.0f; //右腕を前へ出す度で、ツインテールより手前に手を出す
	inline constexpr float kByeWaveAngle = 15.0f; //手を上下にパタパタふる度
	inline constexpr float kByeWaveSpeed = 2.6f; //手を1秒にふる回数
	inline constexpr float kByeLean = 6.0f; //上半身を左へ傾けたままにする度
	inline constexpr float kByeHeadTilt = 5.0f; //頭を左へかしげる度

	//はじめるとやめるのボタンが、上からぷりんみたいにぽよーんと出てきて、選んだらスライムみたいに左へびよーんと飛んでいく
	inline constexpr float kUiStagger = 0.12f; //2つ目のボタンが遅れて動き出す秒数
	inline constexpr float kUiDropHeight = 700.0f; //出てくるときに上からおりてくる長さのピクセル
	inline constexpr float kUiDropTime = 0.28f; //上からおりて着くまでの秒数
	inline constexpr float kUiJellyPower = 0.3f; //着いたときにつぶれる割合
	inline constexpr float kUiJellyFade = 5.5f; //ぽよんぽよんが収まる速さ
	inline constexpr float kUiJellyWave = 22.0f; //ぽよんぽよんの速さ
	inline constexpr float kUiReadyTime = 0.35f; //出始めてからボタンを選べるようになるまでの秒数
	inline constexpr float kUiPullTime = 0.12f; //飛んでいく前に右へぎゅっとためる秒数
	inline constexpr float kUiPullDistance = 30.0f; //ためるときに右へずれる長さのピクセル
	inline constexpr float kUiPullSquash = 0.2f; //ためるときに横につぶれる割合
	inline constexpr float kUiFlyTime = 0.4f; //左へ飛んで画面の外へ出るまでの秒数
	inline constexpr float kUiFlyDistance = 1300.0f; //左へ飛ぶ長さのピクセル
	inline constexpr float kUiFlyStretch = 0.6f; //飛ぶときに横へのびる割合
	inline constexpr float kUiFlyWobble = 14.0f; //飛びながら縦にぷるぷるする速さ
}
