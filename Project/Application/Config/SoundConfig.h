#pragma once

//音声のファイル指定と音量。音量は0.0で無音、1.0で素材の元の音量。
namespace App::SoundConfig
{
	inline constexpr float kBgmVolume = 0.35f;
	inline constexpr float kSeVolume = 0.65f;
	inline constexpr float kPausedBgmVolume = 0.12f;

	//シーンごとのBGM。チュートリアルはGameSceneを使う。
	inline constexpr char kGameClear[] = "Resources/ApplicationResources/Sound/Sound/BGM/GameClear.mp3";
	inline constexpr char kGameOver[] = "Resources/ApplicationResources/Sound/Sound/BGM/GameOver.mp3";
	inline constexpr char kGameScene[] = "Resources/ApplicationResources/Sound/Sound/BGM/GameScene.mp3";
	inline constexpr char kGameTitle[] = "Resources/ApplicationResources/Sound/Sound/BGM/GameTitle.mp3";
	inline constexpr char kClearBlast[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/bakuhatu.mp3";
	inline constexpr char kClearWalk[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/tekuteku.mp3";
	inline constexpr char kClearSwing[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/bun.mp3";
	inline constexpr char kBossDefeatFall[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/bosstaoreru.mp3";
	inline constexpr char kBossDefeatChime[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/ti-n.mp3";
	inline constexpr char kGameOverCollapse[] = "Resources/ApplicationResources/Sound/Sound/SE/Tile/tumikigatagata.mp3";

	//ボスの動作と足場の命中音。Hit1はひび割れ足場（1ダメージ）、Hit2は普通の足場（4ダメージ）。
	inline constexpr char kBossCharge[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/BossCharge.mp3";
	inline constexpr char kBossEntranceAttach[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/gattai.mp3";
	inline constexpr char kBossEntranceLand[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/otiru.mp3";
	inline constexpr char kBossEntranceStep[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/asioto.mp3";
	inline constexpr char kBossFall[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/BossFall.mp3";
	inline constexpr char kBossFallLanding[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/sirimoti.mp3";
	inline constexpr char kBossGroundPunch[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/BossGroundPunch.mp3";
	inline constexpr char kBossHit1[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/BossHit1.mp3";
	inline constexpr char kBossHit2[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/BossHit2.mp3";
	inline constexpr char kBossSpikeRise[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/biyon.mp3";
	inline constexpr char kBossStamp[] = "Resources/ApplicationResources/Sound/Sound/SE/Boss/BossStamp.mp3";

	//DamageはHPが減ったとき、GetHitは攻撃ではじかれたとき。
	inline constexpr char kPlayerDamage[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/PlayerDamage.mp3";
	inline constexpr char kPlayerFall[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/PlayerFall.mp3";
	inline constexpr char kPlayerGetHit[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/PlayerGetHit.mp3";
	inline constexpr char kPlayerHummer[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/PlayerHummer.mp3";
	inline constexpr char kPlayerLanding[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/PlayerLanding.mp3";
	inline constexpr char kPlayerMove[] = "Resources/ApplicationResources/Sound/Sound/SE/Player/PlayerMove.mp3";

	//プレイヤーとボスのセリフ。
	inline constexpr char kPlayerItete[] = "Resources/ApplicationResources/Sound/Sound/SE/Talk/itete.mp3";
	inline constexpr char kPlayerVoice[] = "Resources/ApplicationResources/Sound/Sound/SE/Talk/playervoice.mp3";
	inline constexpr char kBossTalkShout[] = "Resources/ApplicationResources/Sound/Sound/SE/Talk/tumikingu_aaa.mp3";
	inline constexpr char kBossVoice[] = "Resources/ApplicationResources/Sound/Sound/SE/Talk/tumikinnguvoice.mp3";

	//床が崩れる、落ちる、島として切り離される音。
	inline constexpr char kTileBreak[] = "Resources/ApplicationResources/Sound/Sound/SE/Tile/TileBreak.mp3";
	inline constexpr char kTileFall[] = "Resources/ApplicationResources/Sound/Sound/SE/Tile/TileFall.mp3";
	inline constexpr char kTileSeparation[] = "Resources/ApplicationResources/Sound/Sound/SE/Tile/TileSeparation.mp3";

	//メニュー操作。
	inline constexpr char kCancel[] = "Resources/ApplicationResources/Sound/Sound/SE/UI/Cancel.mp3";
	inline constexpr char kCursorMovement[] = "Resources/ApplicationResources/Sound/Sound/SE/UI/CursorMovement.mp3";
	inline constexpr char kDecision[] = "Resources/ApplicationResources/Sound/Sound/SE/UI/Decision.mp3";
	inline constexpr char kPauseScreen[] = "Resources/ApplicationResources/Sound/Sound/SE/UI/PauseScreen.mp3";
}
