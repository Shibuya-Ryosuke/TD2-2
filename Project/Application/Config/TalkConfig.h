#pragma once
#include <RyoEngine.h>
#include <array>

//プレイヤーとボスのセリフのふきだし。画面と同じ大きさの絵から、ふきだしと文字の所だけ切り出して使う
namespace App::TalkConfig
{
	//画面と同じ大きさの絵1枚と、その中で描いてある所の左上と右下
	struct TalkImage
	{
		const char* path; //画像
		RyoEngine::Vector2 leftTop; //描いてある所の左上
		RyoEngine::Vector2 rightBottom; //描いてある所の右下
	};

	//プレイヤーのふきだしとセリフで、この順に読む
	inline constexpr TalkImage kPlayerBase = { "Resources/ApplicationResources/UI/Talk/playertext_base.png", { 418.0f, 389.0f }, { 1502.0f, 676.0f } }; //ふきだし
	inline constexpr TalkImage kPlayerPressA = { "Resources/ApplicationResources/UI/Talk/playertext_pressA.png", { 1120.0f, 580.0f }, { 1308.0f, 603.0f } }; //「Aボタンでつぎ」
	inline constexpr std::array<TalkImage, 5> kPlayerLines = { {
		{ "Resources/ApplicationResources/UI/Talk/playertext_itete.png", { 873.0f, 488.0f }, { 1047.0f, 525.0f } }, //いてて…
		{ "Resources/ApplicationResources/UI/Talk/playertext_isherecastle.png", { 737.0f, 483.0f }, { 1183.0f, 525.0f } }, //ここはおしろかな…？
		{ "Resources/ApplicationResources/UI/Talk/playertext_ihavehanmer.png", { 608.0f, 467.0f }, { 1330.0f, 581.0f } }, //かいだんはないみたい…ハンマーでゆかをこわそう
		{ "Resources/ApplicationResources/UI/Talk/playertext_bossangly.png", { 601.0f, 480.0f }, { 1319.0f, 525.0f } }, //ボスはゆかをおとされるほどおこるみたい
		{ "Resources/ApplicationResources/UI/Talk/playertext_bossguarddown.png", { 591.0f, 463.0f }, { 1328.0f, 556.0f } } } }; //ボスがおこるほど、ぼうぎょりょくがさがっているきがする
	inline constexpr size_t kIntroFirst = 0; //空から落ちてきて立ち上がったときに読む最初のセリフ
	inline constexpr size_t kIntroCount = 3; //空から落ちてきて立ち上がったときに読む数
	inline constexpr size_t kBattleFirst = 3; //ボスのセリフのあと、戦い始める前に読む最初のセリフ
	inline constexpr size_t kBattleCount = 2; //戦い始める前に読む数

	//ボスのとげとげのふきだしとセリフで、登場のあとにこの順に読む
	inline constexpr TalkImage kBossBase = { "Resources/ApplicationResources/UI/Talk/bosstext_base.png", { 410.0f, 373.0f }, { 1510.0f, 673.0f } }; //ふきだし
	inline constexpr TalkImage kBossPressA = { "Resources/ApplicationResources/UI/Talk/bosstext_pressA.png", { 1120.0f, 580.0f }, { 1308.0f, 603.0f } }; //「Aボタンでつぎ」
	inline constexpr std::array<TalkImage, 3> kBossLines = { {
		{ "Resources/ApplicationResources/UI/Talk/bosstext_aaaaa.png", { 610.0f, 481.0f }, { 1310.0f, 540.0f } }, //あーーーーっ！？！？
		{ "Resources/ApplicationResources/UI/Talk/bosstext_sokonopink.png", { 676.0f, 472.0f }, { 1244.0f, 540.0f } }, //そこのピンクボール！ぼくさまのおしろをこわしたな！？
		{ "Resources/ApplicationResources/UI/Talk/bosstext_yurusumazi.png", { 676.0f, 471.0f }, { 1192.0f, 540.0f } } } }; //ぼくさまのだいじなおしろを…！ゆるさないぞ！！

	//ふきだしの種類。ボスは怒っているので、ドン！と出て、セリフが変わるたびにガタガタ揺れる
	struct TalkStyle
	{
		TalkImage base; //ふきだし
		TalkImage pressA; //「Aボタンでつぎ」
		const TalkImage* lines; //セリフの並び
		size_t lineCount; //セリフの数
		bool isAngry; //怒った出し方にするか
		const char* paramGroup; //ParamEditorで位置や大きさをずらすグループの名前
		RyoEngine::Vector2 offset; //画面のまん中からふきだしをずらすピクセルで、ParamEditorでさらに変えられる
	};
	inline constexpr RyoEngine::Vector2 kBubbleOffset = { 50.0f, 300.0f }; //ふきだしを画面の下の方の、キャラの足元にかからない所へずらす
	inline constexpr TalkStyle kPlayerStyle = { kPlayerBase, kPlayerPressA, kPlayerLines.data(), kPlayerLines.size(), false, "セリフ プレイヤー", kBubbleOffset };
	inline constexpr TalkStyle kBossStyle = { kBossBase, kBossPressA, kBossLines.data(), kBossLines.size(), true, "セリフ ボス", kBubbleOffset };
	inline constexpr size_t kMaxLines = 5; //1つのふきだしが持てるセリフの数

	//動き
	inline constexpr float kPopTime = 0.3f; //ふきだしがぽよんと出るまでの秒数
	inline constexpr float kPopOvershoot = 2.4f; //ぽよんと出るときに大きくなりすぎる強さ
	inline constexpr float kCloseTime = 0.15f; //ふきだしがしゅっと消えるまでの秒数
	inline constexpr float kLineBounceTime = 0.3f; //セリフが変わったときに文字がぷるんとなる秒数
	inline constexpr float kLineBounce = 0.18f; //文字がぷるんとなる強さ
	inline constexpr float kInputDelay = 0.3f; //セリフが出てからAで次へ進めるようになるまでの秒数
	inline constexpr float kPressBobSpeed = 4.0f; //「Aボタンでつぎ」がふわふわ上下する速さ
	inline constexpr float kPressBob = 4.0f; //「Aボタンでつぎ」がふわふわ上下するピクセル

	//ボスの怒った出し方
	inline constexpr float kSlamStartScale = 1.7f; //ドン！と出始める大きさ
	inline constexpr float kSlamTime = 0.14f; //少し小さく縮みきるまでの秒数
	inline constexpr float kSlamSquash = 0.1f; //縮みきったときに小さくなる量
	inline constexpr float kSpringSpeed = 22.0f; //縮んだあとにぷるんと揺れる速さ
	inline constexpr float kSpringDamping = 6.0f; //ぷるんが収まる速さ
	inline constexpr float kSpringSettleTime = 0.5f; //縮んでからぷるんが収まるまでの秒数
	inline constexpr float kShakeTime = 0.45f; //セリフが変わったときにガタガタ揺れる秒数
	inline constexpr float kShake = 14.0f; //ガタガタ揺れるピクセル
}
