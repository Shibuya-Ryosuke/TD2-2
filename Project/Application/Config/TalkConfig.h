#pragma once
#include "SoundConfig.h"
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
		const char* voice = nullptr; //セリフに個別の声があるときに使う音声
	};

	//プレイヤーのふきだしとセリフで、この順に読む
	inline constexpr TalkImage kPlayerBase = { "Resources/ApplicationResources/UI/Talk/playertext_base.png", { 418.0f, 389.0f }, { 1502.0f, 676.0f } }; //ふきだし
	inline constexpr TalkImage kPlayerPressA = { "Resources/ApplicationResources/UI/Talk/playertext_pressA.png", { 1120.0f, 580.0f }, { 1308.0f, 603.0f } }; //「Aボタンでつぎ」
	inline constexpr std::array<TalkImage, 7> kPlayerLines = { {
		{ "Resources/ApplicationResources/UI/Talk/playertext_itete.png", { 873.0f, 488.0f }, { 1047.0f, 525.0f }, SoundConfig::kPlayerItete }, //いてて…
		{ "Resources/ApplicationResources/UI/Talk/playertext_kawaiiosiro.png", { 639.0f, 507.0f }, { 1287.0f, 550.0f } }, //あ！やっとかわいいおしろについた！
		{ "Resources/ApplicationResources/UI/Talk/playertext_whereisowner.png", { 642.0f, 507.0f }, { 1268.0f, 541.0f } }, //このおしろのしゅじんはどこだろう…？
		{ "Resources/ApplicationResources/UI/Talk/playertext_ihavehanmer.png", { 608.0f, 467.0f }, { 1330.0f, 581.0f } }, //かいだんはないみたい…ハンマーでゆかをこわそう
		{ "Resources/ApplicationResources/UI/Talk/playertext_bossangly.png", { 601.0f, 480.0f }, { 1319.0f, 525.0f } }, //ボスはゆかをおとされるほどおこるみたい
		{ "Resources/ApplicationResources/UI/Talk/playertext_bossguarddown.png", { 591.0f, 463.0f }, { 1328.0f, 556.0f } }, //ボスがおこるほど、ぼうぎょりょくがさがっているきがする
		{ "Resources/ApplicationResources/UI/Talk/playertext_katasou.png", { 611.0f, 479.0f }, { 1308.0f, 574.0f } } } }; //ボスのからだはかたくて、ハンマーがきかなそう
	inline constexpr size_t kIntroFirst = 0; //空から落ちてきて立ち上がったときに読む最初のセリフ
	inline constexpr size_t kIntroCount = 4; //空から落ちてきて立ち上がったときに読む数
	inline constexpr size_t kBattleFirst = kIntroFirst + kIntroCount; //ボスのセリフのあと、戦い始める前に読む最初のセリフ
	inline constexpr size_t kBattleCount = 2; //戦い始める前に読む数
	inline constexpr size_t kBattleLast = kBattleFirst + kBattleCount; //ボスを見てから読む最後のセリフ

	//ボスのとげとげのふきだしとセリフで、登場のあとにこの順に読む
	inline constexpr TalkImage kBossBase = { "Resources/ApplicationResources/UI/Talk/bosstext_base.png", { 410.0f, 373.0f }, { 1510.0f, 673.0f } }; //ふきだし
	inline constexpr TalkImage kBossPressA = { "Resources/ApplicationResources/UI/Talk/bosstext_pressA.png", { 1120.0f, 580.0f }, { 1308.0f, 603.0f } }; //「Aボタンでつぎ」
	inline constexpr std::array<TalkImage, 3> kBossLines = { {
		{ "Resources/ApplicationResources/UI/Talk/bosstext_aaaaa.png", { 610.0f, 481.0f }, { 1310.0f, 540.0f }, SoundConfig::kBossTalkShout }, //あーーーーっ！？！？
		{ "Resources/ApplicationResources/UI/Talk/bosstext_sokonopink.png", { 676.0f, 472.0f }, { 1244.0f, 540.0f } }, //そこのピンクボール！ぼくさまのおしろをこわしたな！？
		{ "Resources/ApplicationResources/UI/Talk/bosstext_yurusumazi.png", { 676.0f, 471.0f }, { 1192.0f, 540.0f } } } }; //ぼくさまのだいじなおしろを…！ゆるさないぞ！！

	//戦っている間にボスの頭の上のふきだしへ、ランダムに1つ出すセリフ
	inline constexpr std::array<TalkImage, 3> kBossBattleLines = { {
		{ "Resources/ApplicationResources/UI/Talk/bosstext_yamero.png", { 610.0f, 482.0f }, { 1011.0f, 541.0f } },
		{ "Resources/ApplicationResources/UI/Talk/bosstext_kowasuna.png", { 615.0f, 481.0f }, { 1011.0f, 541.0f } },
		{ "Resources/ApplicationResources/UI/Talk/bosstext_yurusan.png", { 610.0f, 477.0f }, { 1155.0f, 541.0f } } } };
	inline constexpr TalkImage kBossTimeUpLine = { "Resources/ApplicationResources/UI/Talk/bosstext_omaegaotiro.png", { 610.0f, 477.0f }, { 1227.0f, 541.0f } };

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
		float belowToward; //足の下に出すとき、話す人の真下からもう1人の方へ寄せる割合
		const char* defaultVoice = nullptr; //個別の声がないセリフで使う音声
		float lineScale = 1.0f; //ふきだしに対する文字の倍率
		bool centerLine = false; //文字をふきだしの中央に置くか
	};
	inline constexpr RyoEngine::Vector2 kBubbleOffset = { 0.0f, 0.0f }; //頭の上に決めた置き場所から、さらにずらすピクセル
	inline constexpr float kBossBelowToward = 0.45f; //ボス登場のあとの会話で、ボスのふきだしをボスの真下からプレイヤーの方へ寄せる割合
	inline constexpr TalkStyle kPlayerStyle = { kPlayerBase, kPlayerPressA, kPlayerLines.data(), kPlayerLines.size(), false, "セリフ プレイヤー", kBubbleOffset, 0.0f, SoundConfig::kPlayerVoice };
	inline constexpr TalkStyle kBossStyle = { kBossBase, kBossPressA, kBossLines.data(), kBossLines.size(), true, "セリフ ボス", kBubbleOffset, kBossBelowToward, SoundConfig::kBossVoice };
	inline constexpr std::array<TalkImage, 1> kBossDefeatLines = { {
		{ "Resources/ApplicationResources/UI/Talk/bosstext_mycastle.png", { 676.0f, 471.0f }, { 1050.0f, 504.0f } } } }; //ぼくさまのおしろが……
	inline constexpr TalkStyle kBossDefeatStyle = { kBossBase, kBossPressA, kBossDefeatLines.data(), kBossDefeatLines.size(), false, "セリフ ボス撃破", kBubbleOffset, 0.0f, SoundConfig::kBossVoice, 1.5f, true };
	inline constexpr size_t kMaxLines = kPlayerLines.size(); //1つのふきだしが持てるセリフの数

	//話す人の頭の上に出す置き方
	struct TalkBody
	{
		float height; //足元から頭のてっぺんまでの高さ
		float halfWidth; //体の横の幅の半分
	};
	inline constexpr TalkBody kPlayerBody = { 3.3f, 0.9f }; //プレイヤーのモデルを囲む大きさ
	inline constexpr TalkBody kBossBody = { 6.3f, 2.8f }; //腕まで入れたボスのモデルを囲む大きさ
	inline constexpr TalkBody kBossTalkBody = { 6.3f, 1.4f }; //ボス登場のあとの会話で使う、体にぴったりめのボスを囲む大きさで、ふきだしと丸をボスに近づける
	inline constexpr float kBubbleScale = 0.85f; //画面と同じ大きさの絵から切り出したふきだしを小さくする倍率
	inline constexpr float kHeadGap = 72.0f; //話す人とふきだしのすき間のピクセルで、しっぽの丸が入る広さにする
	inline constexpr float kScreenMargin = 24.0f; //ふきだしを画面のはしから離すピクセル
	inline constexpr float kFollowSpeed = 10.0f; //ふきだしが置き場所へ寄っていく速さ
	inline constexpr float kSpeakerOverlapWeight = 8.0f; //どこに置いてもかぶるとき、話す人にかぶる広さにかける重さで、いちばんかぶらせたくない
	inline constexpr float kOtherOverlapWeight = 3.0f; //どこに置いてもかぶるとき、もう1人にかぶる広さにかける重さ
	inline constexpr float kAboveShiftStep = 0.2f; //頭の上か足の下でよけるとき、1回ずつ横へずらす量をふきだしの幅の半分に掛ける割合
	inline constexpr size_t kAboveShiftCount = 7; //頭の上か足の下で片側へずらす回数

	//ふきだしから話す人へ並べる、ふきだしの絵を小さくした丸のしっぽ
	inline constexpr std::array<float, 3> kTailDotSizes = { 0.14f, 0.1f, 0.065f }; //ふきだしに近い方から、丸の直径をふきだしの高さに掛ける割合
	inline constexpr float kTailMinSpace = 3.0f; //丸どうしのすき間がこれより狭くなるなら丸を縮めるピクセル
	inline constexpr float kTailMinShrink = 0.45f; //丸をこれより小さく縮めないと入らないときは、丸を出さない
	inline constexpr float kTailEdgeTuck = 6.0f; //丸を並べ始めるふちを、ふきだしの内側へ入れるピクセル
	inline constexpr float kTailHeadInset = 0.3f; //話す人を囲む四角の内側へ、丸を向ける点を入れる割合
	inline constexpr float kTailEndGap = 8.0f; //いちばん小さい丸と話す人のすき間のピクセル
	inline constexpr float kTailMinLength = 24.0f; //ふちから話す人までがこれより短いと丸を出さないピクセル

	//詰んだときにプレイヤーの頭の上に出す、ボタンなしのひとりごと
	inline constexpr TalkImage kStuckLine = { "Resources/ApplicationResources/UI/Talk/playertext_mazui.png", { 23.0f, 41.0f }, { 645.0f, 85.0f } }; //まずい…どこにもいけない…！
	inline constexpr TalkImage kStuckSeparatedLine = { "Resources/ApplicationResources/UI/Talk/playertext_tumikinngu.png", { 647.0f, 497.0f }, { 1381.0f, 540.0f } }; //ツミキングのところにいけない…！
	inline constexpr TalkImage kBokobokoLine = { "Resources/ApplicationResources/UI/Talk/playertext_bokoboko.png", { 645.0f, 497.0f }, { 1122.0f, 540.0f } }; //ぼこぼこたーいむ！
	inline constexpr float kBokobokoTalkTime = 1.5f; //ボスが中央に着いたときのセリフを出す秒数
	inline constexpr float kBokobokoHeadGap = 32.0f; //頭とふきだしのすき間のピクセル
	inline constexpr float kStuckScale = 0.68f; //ひとりごとのふきだしの大きさ
	inline constexpr float kStuckLineRise = 26.0f; //ふきだしの下の厚みのぶん、文字をまん中より上げるピクセル
	inline constexpr float kStuckPopTime = 0.25f; //ひとりごとがぽよんと出るまでの秒数
	inline constexpr float kStuckBurstTime = 0.15f; //落ち始めたときにぱちんとはじけて消えるまでの秒数
	inline constexpr float kStuckBurstScale = 0.35f; //はじけるときにふくらむ量
	inline constexpr float kStuckShiverSpeed = 38.0f; //あせって文字がぷるぷるする速さ
	inline constexpr float kStuckShiver = 2.0f; //あせって文字がぷるぷるするピクセル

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
