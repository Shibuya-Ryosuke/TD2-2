#pragma once
#include <RyoEngine.h>
#include <array>

//プレイヤーのセリフのふきだし。画面と同じ大きさの絵から、ふきだしと文字の所だけ切り出して使う
namespace App::TalkConfig
{
	//画面と同じ大きさの絵1枚と、その中で描いてある所の左上と右下
	struct TalkImage
	{
		const char* path; //画像
		RyoEngine::Vector2 leftTop; //描いてある所の左上
		RyoEngine::Vector2 rightBottom; //描いてある所の右下
	};

	inline constexpr TalkImage kBase = { "Resources/ApplicationResources/UI/Talk/playertext_base.png", { 418.0f, 389.0f }, { 1502.0f, 676.0f } }; //ふきだし
	inline constexpr TalkImage kPressA = { "Resources/ApplicationResources/UI/Talk/playertext_pressA.png", { 1120.0f, 580.0f }, { 1308.0f, 603.0f } }; //「Aボタンでつぎ」

	//セリフで、この順に読む
	inline constexpr std::array<TalkImage, 5> kLines = { {
		{ "Resources/ApplicationResources/UI/Talk/playertext_itete.png", { 873.0f, 488.0f }, { 1047.0f, 525.0f } }, //いてて…
		{ "Resources/ApplicationResources/UI/Talk/playertext_isherecastle.png", { 737.0f, 483.0f }, { 1183.0f, 525.0f } }, //ここはおしろかな…？
		{ "Resources/ApplicationResources/UI/Talk/playertext_ihavehanmer.png", { 608.0f, 467.0f }, { 1330.0f, 581.0f } }, //かいだんはないみたい…ハンマーでゆかをこわそう
		{ "Resources/ApplicationResources/UI/Talk/playertext_bossangly.png", { 601.0f, 480.0f }, { 1319.0f, 525.0f } }, //ボスはゆかをおとされるほどおこるみたい
		{ "Resources/ApplicationResources/UI/Talk/playertext_bossguarddown.png", { 591.0f, 463.0f }, { 1328.0f, 556.0f } } } }; //ボスがおこるほど、ぼうぎょりょくがさがっているきがする
	inline constexpr size_t kIntroFirst = 0; //空から落ちてきて立ち上がったときに読む最初のセリフ
	inline constexpr size_t kIntroCount = 3; //空から落ちてきて立ち上がったときに読む数
	inline constexpr size_t kBattleFirst = 3; //ボスの登場のあと、戦い始める前に読む最初のセリフ
	inline constexpr size_t kBattleCount = 2; //戦い始める前に読む数

	//動き
	inline constexpr float kPopTime = 0.3f; //ふきだしがぽよんと出るまでの秒数
	inline constexpr float kPopOvershoot = 2.4f; //ぽよんと出るときに大きくなりすぎる強さ
	inline constexpr float kCloseTime = 0.15f; //ふきだしがしゅっと消えるまでの秒数
	inline constexpr float kLineBounceTime = 0.3f; //セリフが変わったときに文字がぷるんとなる秒数
	inline constexpr float kLineBounce = 0.18f; //文字がぷるんとなる強さ
	inline constexpr float kInputDelay = 0.3f; //セリフが出てからAで次へ進めるようになるまでの秒数
	inline constexpr float kPressBobSpeed = 4.0f; //「Aボタンでつぎ」がふわふわ上下する速さ
	inline constexpr float kPressBob = 4.0f; //「Aボタンでつぎ」がふわふわ上下するピクセル
}
