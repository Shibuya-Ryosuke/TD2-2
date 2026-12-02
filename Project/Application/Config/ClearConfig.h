#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstdint>
#include "CastleConfig.h"
#include "SkyConfig.h"

//クリアでプレイヤーが倒れたボスをハンマーのゴルフスイングでお城へかっ飛ばし、ギャルピースの瞬間にお城がハートで大爆発する演出の数値
namespace App::ClearConfig
{
	//流れの秒数
	inline constexpr float kWalkTime = 1.4f; //ボスの横へスキップで来る秒数
	inline constexpr float kAddressTime = 0.45f; //ボスの方を向いてゴルフの構えになる秒数
	inline constexpr float kBackswingTime = 0.65f; //ハンマーを後ろへ大きく振り上げる秒数
	inline constexpr float kDownswingTime = 0.12f; //一気に振り抜いて当たるまでの秒数
	inline constexpr float kHitStopTime = 0.12f; //当たった瞬間に止まって見せる秒数
	inline constexpr float kSlowTime = 0.15f; //当たったあとにゆっくりになる流れの秒数で、ゆっくりなので見える長さはこれを倍率でわった秒数
	inline constexpr float kSlowScale = 0.25f; //ゆっくりの間の流れの速さの倍率
	inline constexpr float kFollowHoldTime = 0.35f; //振り抜いたまま飛んでいくボスを見送る秒数
	inline constexpr float kSpinTime = 0.55f; //背中を見せながら左回りにくるっと回ってカメラの方を向く秒数で、背中が見えた瞬間にglbのプレイヤーに入れかえる
	inline constexpr float kPoseDuration = 0.92f; //glbのギャルピースのアニメーションの秒数で、ボスがお城に着くまでの計算に使う
	inline constexpr float kCastleVanishDelay = 0.1f; //爆発してから、まっ白な光の中でお城が消えるまでの秒数
	inline constexpr float kPullDelay = 1.2f; //爆発してからカメラが少し引き始めるまでの秒数
	inline constexpr float kMenuDelay = 2.6f; //爆発してからタイトルへ戻るメニューを出すまでの秒数

	//置く所
	inline constexpr RyoEngine::Vector3 kPlayerStart = { -5.2f, 0.0f, 0.4f }; //プレイヤーがスキップし始める所
	inline constexpr RyoEngine::Vector3 kPlayerAddress = { 0.0f, 0.0f, 0.0f }; //ゴルフの構えをする所
	inline constexpr float kAddressYaw = 90.0f; //ボスの方を向く度で、お城は左手の奥
	inline constexpr float kSwingStep = 0.52f; //振り下ろしながらボスの方へふみこむ長さで、ハンマーの頭がボスの足の裏で止まる
	inline constexpr RyoEngine::Vector3 kBossCenter = { 4.36f, 0.0f, 0.15f }; //倒れているボスの体のまん中の床
	inline constexpr float kBossScale = 1.0f; //ボスのパーツの大きさの倍率
	inline constexpr float kBossYaw = -90.0f; //仰向けのボスの頭をプレイヤーと反対へ向ける度
	inline constexpr float kBossLength = 4.0f; //ボスの足から頭までの長さ
	inline constexpr float kBossBackDepth = 0.42f; //仰向けのときに背中が床に埋まらないように上げる高さ
	inline constexpr RyoEngine::Vector3 kImpactPoint = { 2.3f, 0.4f, 0.1f }; //ハンマーがボスに当たる所
	inline constexpr float kHammerScale = 0.55f; //プレイヤーに持たせるハンマーの倍率
	inline constexpr float kHammerAlongArm = 143.6f; //柄を腕の向きにそろえるハンマーのXの度

	//お城へ飛ぶボス
	inline constexpr float kFlightArc = 9.0f; //まっすぐの線からいちばん高く上がる高さ
	inline constexpr float kFlightEase = 1.6f; //飛び出しを速く、お城の前でゆっくりにする強さ
	inline constexpr float kFlightSpread = 2.6f; //着くときにパーツが離れている長さ
	inline constexpr float kFlightSpin = 720.0f; //1秒に回るいちばん大きい度
	inline constexpr float kFlightScale = 1.3f; //遠くでも見えるように飛んでいる間に大きくするパーツの倍率

	//奥の空に浮かぶお城と、ハートの大爆発の大きさ
	inline constexpr CastleConfig::Placement kCastle = { { 4.0f, -3.0f, 44.0f }, 0.5f, -90.0f };
	inline constexpr float kBlastSize = 24.0f; //ハートの爆発の板の1辺
	inline constexpr float kBlastForward = 10.0f; //お城の手前にかぶせるように、お城のまん中からカメラの方へ爆発を出す長さ
	inline constexpr float kRainbowRingSize = 46.0f; //虹の輪が広がりきったときの板の1辺
	inline constexpr float kGoldRingSize = 3.2f; //カキーンの金の輪の板の1辺

	//カメラ
	inline constexpr RyoEngine::Vector3 kWalkEye = { -0.6f, 3.4f, -11.0f }; //スキップで来るのを引きで見るカメラの位置
	inline constexpr RyoEngine::Vector3 kWalkTarget = { 0.2f, 1.1f, 0.4f };
	inline constexpr RyoEngine::Vector3 kGolfEye = { -1.2f, 2.6f, -7.5f }; //ゴルフ中継のように後ろからお城まで一直線に見るカメラの位置
	inline constexpr RyoEngine::Vector3 kGolfTarget = { 2.0f, 1.2f, 6.0f };
	inline constexpr RyoEngine::Vector3 kImpactEye = { -2.4f, 1.8f, -6.6f }; //当たった瞬間に寄るカメラの位置
	inline constexpr RyoEngine::Vector3 kImpactTarget = { 1.8f, 1.0f, 1.5f };
	inline constexpr float kLaunchLook = 0.55f; //飛んでいくボスの方へカメラの見る所を寄せる割合
	inline constexpr RyoEngine::Vector3 kGalEye = { 2.6f, 1.9f, -7.6f }; //ギャルピースと後ろのお城を一緒に映すカメラの位置
	inline constexpr RyoEngine::Vector3 kGalTarget = { -0.4f, 2.1f, 6.0f };
	inline constexpr RyoEngine::Vector3 kAfterEye = { 2.8f, 2.2f, -9.5f }; //爆発のあと飛び散る積み木を少し引いて見るカメラの位置
	inline constexpr RyoEngine::Vector3 kAfterTarget = { 0.0f, 2.6f, 8.0f };
	inline constexpr float kShotBlendTime = 0.45f; //カメラが次の映し方へ移る秒数
	inline constexpr float kImpactShake = 0.22f; //当たったときにカメラが揺れる長さ
	inline constexpr float kImpactShakeTime = 0.35f; //当たったときに揺れる秒数
	inline constexpr float kBlastShake = 0.3f; //爆発したときにカメラが揺れる長さ
	inline constexpr float kBlastShakeTime = 0.7f; //爆発したときに揺れる秒数

	//足元の雲の島
	inline constexpr std::array<SkyConfig::IslandCloud, 7> kIsland = { {
		{ { 0.0f, 0.0f, 0.0f }, 2.0f, 0.0f, 0.0f },
		{ { 3.2f, -0.05f, 0.6f }, 2.0f, 10.0f, 1.2f },
		{ { -3.4f, -0.05f, -0.4f }, 1.8f, -12.0f, 2.4f },
		{ { 0.6f, -0.08f, 3.6f }, 2.2f, 6.0f, 3.6f },
		{ { -1.2f, -0.1f, -3.0f }, 1.6f, -6.0f, 4.8f },
		{ { 4.8f, -0.12f, -2.2f }, 1.5f, 16.0f, 0.6f },
		{ { -4.6f, -0.1f, 3.0f }, 1.7f, -18.0f, 1.8f } } };

	//ボスのパーツと、画像がないときに使う仮の色
	inline constexpr const char* kBossBody = "Model/boss/Body/bossBody.obj";
	inline constexpr const char* kBossHead = "Model/boss/Head/bossHead.obj";
	inline constexpr const char* kBossLeftArm = "Model/boss/LeftArm/bossLeftArm.obj";
	inline constexpr const char* kBossRightArm = "Model/boss/RightArm/bossRightArm.obj";
	inline constexpr const char* kBossLeftFeet = "Model/boss/LeftFeet/bossLeftFeet.obj";
	inline constexpr const char* kBossRightFeet = "Model/boss/RightFeet/bossRightFeet.obj";
	inline constexpr bool kUseBossTint = false; //trueならパーツに下の仮の色をつけて、falseならmtlの画像の色を使う
	inline constexpr RyoEngine::Vector4 kBossBodyColor = { 0.94f, 0.51f, 0.28f, 1.0f }; //今のボスの胴体のオレンジ
	inline constexpr RyoEngine::Vector4 kBossHeadColor = { 0.13f, 0.6f, 0.64f, 1.0f }; //今のボスの顔の青緑
	inline constexpr RyoEngine::Vector4 kBossArmColor = { 0.19f, 0.4f, 0.16f, 1.0f }; //今のボスの手の緑
	inline constexpr RyoEngine::Vector4 kBossFeetColor = { 0.19f, 0.1f, 0.05f, 1.0f }; //今のボスの木の茶色
	//パーツのまん中で、読みこむときにXが反転したあとの値
	inline constexpr RyoEngine::Vector3 kBodyCenter = { 0.0f, 1.8f, 0.0f };
	inline constexpr RyoEngine::Vector3 kHeadCenter = { 0.0f, 3.2f, 0.02f };
	inline constexpr RyoEngine::Vector3 kLeftArmCenter = { -1.24f, 1.73f, 0.0f };
	inline constexpr RyoEngine::Vector3 kRightArmCenter = { 1.24f, 1.73f, 0.0f };
	inline constexpr RyoEngine::Vector3 kLeftFeetCenter = { -0.39f, 0.62f, 0.14f };
	inline constexpr RyoEngine::Vector3 kRightFeetCenter = { 0.39f, 0.62f, 0.14f };
}
