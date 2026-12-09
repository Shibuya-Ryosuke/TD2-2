#pragma once
#include <RyoEngine.h>
#include <array>
#include "BossDefeatConfig.h"
#include "TitleConfig.h"
#include "CastleConfig.h"
#include "SkyConfig.h"
#include "ModelConfig.h"
#include "RigConfig.h"
#include "DirectionConfig.h"
#include "BossRigConfig.h"
#include "BossClipConfig.h"
#include "DiveBlurConfig.h"
#include "BossBeatConfig.h"
#include "PlayerConfig.h"
#include "AngerConfig.h"
#include "StageCastleConfig.h"
#include "WarningConfig.h"
#include "GameOverConfig.h"
#include "ShowcaseFxConfig.h"
#include "SoundConfig.h"
#include "BossFallConfig.h"
#include "RankingConfig.h"
#include "ShowcaseConfig.h"

//アプリを起動したときだけ出るロード画面の値
namespace App::LoadingConfig
{
	inline constexpr const char* kBlackTexture = TitleConfig::kBlackTexture; //タイトルへ切り替えるときの暗転
	inline constexpr const char* kTextTexture = "Resources/ApplicationResources/UI/Loading/loadingtext.png"; //画面と同じ大きさの「ロード中」の文字
	inline constexpr const char* kDotTexture = "Resources/ApplicationResources/UI/Loading/loading_dot.png"; //文字の後ろに並べるドット1つ
	inline constexpr std::array<const char*, 2> kAnimationTextures = { {
		"Resources/ApplicationResources/UI/Loading/loadinganimation1.png",
		"Resources/ApplicationResources/UI/Loading/loadinganimation2.png" } };

	inline constexpr RyoEngine::Vector2 kDesignSize = { 1920.0f, 1080.0f }; //文字の画像を作った画面の大きさで、ドットの位置もこの大きさで決める
	//ドットを並べる所で、ロード中のあとに3つ並んだ見本の画像と同じ位置
	inline constexpr std::array<RyoEngine::Vector2, 3> kDotCenters = { {
		{ 1810.5f, 1026.5f },
		{ 1834.0f, 1026.5f },
		{ 1857.5f, 1026.5f } } };
	inline constexpr RyoEngine::Vector2 kDotImageOffset = { -2.0f, 3.0f }; //ドットの画像の中で、ドットの真ん中が画像の真ん中からずれている量

	//ロード画面の間に1フレームに1つずつ先に読み込んでおき、タイトルが始まった瞬間に固まらないようにするモデル
	inline constexpr std::array<const char*, 23> kPreloadModels = { {
		CastleConfig::kModel,
		StageCastleConfig::kModel, //床のまわりのお城。大きいOBJなのでチュートリアルに入るときに止まる
		StageCastleConfig::kFenceModel, //2層目からの床のまわりの柵だけ。これも大きいOBJ
		StageCastleConfig::kBossFlagModel, //お城の上のボスの旗
		StageCastleConfig::kPlayerFlagModel, //ボスをやっつけたら出すプレイヤーの旗
		SkyConfig::kSkyDomeModel,
		SkyConfig::kCloudModel,
		ModelConfig::kTsumikiModel,
		ModelConfig::kPlaneModel,
		RigConfig::kHeadModel,
		RigConfig::kBodyModel,
		RigConfig::kLeftArmModel,
		RigConfig::kRightArmModel,
		RigConfig::kLeftLegModel,
		RigConfig::kRightLegModel,
		DirectionConfig::kHammerModel,
		BossRigConfig::kBody,
		BossRigConfig::kHead,
		BossRigConfig::kLeftArm,
		BossRigConfig::kRightArm,
		BossRigConfig::kLeftFeet,
		BossRigConfig::kRightFeet,
		BossClipConfig::kModel } }; //戦闘中のアニメーションつきのボス

	//チュートリアルとゲームが始まった瞬間に固まらないように、ロード画面で先に読んでおくもの
	//プレイヤーのモデル。読んだあとに、下のアニメーションを足す
	inline constexpr const char* kPreloadPlayerModel = PlayerConfig::kPlayerModel;

	//プレイヤーのモデルに足すアニメーションのファイルと名前。名前はPlayerAnimationと同じにする
	struct PreloadAnimation
	{
		const char* file; //アニメーションのファイル
		const char* name; //足すときの名前
	};
	inline constexpr std::array<PreloadAnimation, 3> kPreloadAnimations = { {
		{ DirectionConfig::kPlayerJumpFile, DirectionConfig::kPlayerJumpClip },
		{ DirectionConfig::kPlayerSwingFile, DirectionConfig::kPlayerSwingClip },
		{ DirectionConfig::kPlayerPoseFile, DirectionConfig::kPlayerPoseClip } } };

	//モデルに使うシェーダー。はじめて使うときにコンパイルされて重いので先にコンパイルしておく
	inline constexpr std::array<const char*, 23> kPreloadShaders = { {
		BossDefeatConfig::kBossShader,
		DirectionConfig::kPlayerPopShader,
		DirectionConfig::kHeartPopShader,
		DirectionConfig::kTransitionBlockShader,
		DirectionConfig::kFloorTileShader,
		PlayerConfig::kArmShaderLeft,
		PlayerConfig::kArmShaderRight,
		AngerConfig::kBossShader,
		AngerConfig::kSteamShader,
		BossBeatConfig::kPopShader, //タコ殴りの星とハートとキラキラ
		StageCastleConfig::kShader,
		StageCastleConfig::kNearShader,
		SkyConfig::kCloudShader,
		SkyConfig::kSkyDomeShader,
		WarningConfig::kShader,
		ShowcaseFxConfig::kBlastShader,
		ShowcaseFxConfig::kRingShader,
		DirectionConfig::kFootDustShader,
		StageCastleConfig::kHiddenShader,
		BossFallConfig::kSweatShader,
		RankingConfig::kBubbleShader,
		ShowcaseConfig::kFlatShadowShader,
		BossBeatConfig::kGlintShader } };

	//ポストエフェクトのシェーダー
	inline constexpr std::array<const char*, 6> kPreloadPostEffects = { {
		BossDefeatConfig::kScreenShader,
		DirectionConfig::kDamageVignetteShader,
		DirectionConfig::kFallLinesShader,
		DiveBlurConfig::kShader,
		ShowcaseFxConfig::kFlashShader,
		BossBeatConfig::kEdgeShader } }; //タコ殴りの画面のふちのキラキラ

	//UIの画像のフォルダ。Resources/ApplicationResources/からの場所で、中の画像を全部読む
	inline constexpr std::array<const char*, 8> kPreloadTextureFolders = { {
		"UI/InGame",
		"UI/Number",
		"UI/Pause",
		"UI/Result",
		"UI/Title",
		"UI/Talk",
		"UI/Skip",
		"UI/Boss" } };

	//BGM。mp3は最初に全部ほどいてから鳴らすので、大きい曲ほど初めて鳴らすときに止まる
	inline constexpr std::array<const char*, 4> kPreloadBgms = { {
		SoundConfig::kGameTitle,
		SoundConfig::kGameScene,
		SoundConfig::kGameClear,
		SoundConfig::kGameOver } };

	//効果音。初めて鳴らすときに読み込むので先に読んでおく
	inline constexpr std::array<const char*, 21> kPreloadSes = { {
		SoundConfig::kBossCharge,
		SoundConfig::kBossFall,
		SoundConfig::kBossFallLanding,
		SoundConfig::kBossGroundPunch,
		SoundConfig::kBossHit1,
		SoundConfig::kBossHit2,
		SoundConfig::kBossSpikeRise,
		SoundConfig::kBossStamp,
		SoundConfig::kPlayerDamage,
		SoundConfig::kPlayerFall,
		SoundConfig::kPlayerGetHit,
		SoundConfig::kPlayerHummer,
		SoundConfig::kPlayerLanding,
		SoundConfig::kPlayerMove,
		SoundConfig::kTileBreak,
		SoundConfig::kTileFall,
		SoundConfig::kTileSeparation,
		SoundConfig::kCancel,
		SoundConfig::kCursorMovement,
		SoundConfig::kDecision,
		SoundConfig::kPauseScreen } };

	inline constexpr float kMaxDeltaTime = 1.0f / 30.0f; //1フレームに進めるいちばん長い秒数で、起動や読み込みで止まった時間はロードの4秒に数えない
	inline constexpr float kLoadTime = 4.0f; //ロード画面を見せる秒数で、読み込みが終わっていなければ終わるまで待つ
	inline constexpr float kFadeOutTime = 0.5f; //ロード画面が黒へ消えていく秒数
	inline constexpr float kDotStepTime = 0.35f; //ドットが1つ増えるまでの秒数で、3つ並んだあと全部消えてくり返す

	inline constexpr float kAnimationFrameTime = 0.18f; //アニメーションの1枚を見せる秒数
}
