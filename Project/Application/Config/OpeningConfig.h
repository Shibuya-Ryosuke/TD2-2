#pragma once
#include <RyoEngine.h>

//チュートリアルのあと、ボスの登場と威嚇を見たプレイヤーが構え、白く光っていつものカメラに切り替わるまで
namespace App::OpeningConfig
{
	//ボスの降りる所にプレイヤーがいたら、ぴょんとどかす
	inline constexpr float kClearHopTime = 0.45f; //どくのに跳んでいる秒数
	inline constexpr float kClearHopHeight = 1.0f; //どくときに跳ぶ高さ
	inline constexpr float kClearLandJiggle = 0.8f; //どいて着いたときに足場がぷるんとなる強さ

	//パーツが降ってきて合体するまでは、いつものカメラをボスの方へ少し寄せる
	inline constexpr float kStageFocusHeight = 1.5f; //ボスの足元からの、寄せる目当ての高さ
	inline constexpr float kStageFocusBoss = 0.65f; //プレイヤーからボスへ、画面のまん中をずらす割合
	inline constexpr float kStageZoom = 0.8f; //いつもの映す大きさにかける倍率で、小さいほど大きく映る
	inline constexpr float kStageShotSpeed = 3.0f; //寄っていく速さ

	//ボス登場のあとの会話の間のカメラ
	inline constexpr float kTalkPlayerHeight = 1.5f; //プレイヤーの足元からの、寄せる目当ての高さ
	inline constexpr float kTalkFocusSpeaker = 0.35f; //2人のまん中から話す人へ、画面のまん中をずらす割合
	inline constexpr float kTalkZoom = 0.72f; //いつもの映す大きさにかける倍率で、小さいほど大きく映る
	inline constexpr float kTalkLift = 1.8f; //目当てを下げて2人を画面の上寄りに映し、下にふきだしの場所を空ける高さ
	inline constexpr float kTalkShotSpeed = 2.5f; //話す人が変わったときに寄っていく速さ
	inline constexpr float kTalkBackTime = 0.6f; //会話を終えて、いつもの映し方へ戻す秒数
	inline constexpr float kBossLookMoveTime = 0.4f; //ボスに寄る時間とプレイヤー側へ戻る時間
	inline constexpr float kBossLookHoldTime = 0.55f; //ボスを画面のまん中に映しておく時間
	inline constexpr float kBossLookZoom = 0.85f; //会話中の映す大きさに対する倍率

	//威嚇のあと、プレイヤーがじっと呼吸してから、ぴょこっと跳ねてファイティングポーズで構える
	inline constexpr float kBreatheTime = 0.8f; //じっと呼吸している秒数
	inline constexpr float kFightTime = 1.0f; //構えてから白く光り始めるまでの秒数
	inline constexpr float kFightHopTime = 0.25f; //構えるときに跳ねている秒数
	inline constexpr float kFightHopHeight = 0.3f; //構えるときに跳ねる高さ

	//合体してからだけ使う遠近法のカメラ。威嚇はボスの正面の足元から見上げ、そのあとプレイヤーを斜め前から映す
	inline constexpr float kFovY = 1.0f; //縦の画角のラジアン
	inline constexpr float kShotSpeed = 4.0f; //カメラが目当ての位置へ寄っていく速さ
	inline constexpr float kBossShotDistance = 6.8f; //ボスの正面からの距離で、プレイヤーより手前にしてプレイヤーを映さない
	inline constexpr float kBossShotSide = 0.8f; //ボスの正面から横へずらす距離
	inline constexpr float kBossShotHeight = 0.8f; //床からの高さで、足元から見上げる
	inline constexpr float kBossShotTarget = 3.4f; //見上げる、ボスの足元からの高さ
	inline constexpr float kBossShotPush = 0.6f; //威嚇の間にゆっくり寄る距離
	inline constexpr float kPointPush = 0.4f; //指さしたときにぐっと寄る距離
	inline constexpr float kPointPushTime = 0.2f; //指さしたときに寄りきるまでの秒数
	inline constexpr float kPlayerShotFront = 4.2f; //プレイヤーから、ボスの方の前への距離
	inline constexpr float kPlayerShotSide = 1.6f; //プレイヤーから横へずらす距離で、斜め前にする
	inline constexpr float kPlayerShotHeight = 1.0f; //床からの高さで、少し低い所から映す
	inline constexpr float kPlayerShotLook = 1.4f; //見る、プレイヤーの足元からの高さで、体のまん中あたりにして全身を入れる
	inline constexpr float kPlayerShotPush = 0.5f; //構えたときに寄る距離
	inline constexpr float kPlayerShotPushTime = 0.3f; //構えたときに寄りきるまでの秒数

	//いつものカメラへ切り替える一瞬の白い光
	inline constexpr float kFlashInTime = 0.12f; //白くなるまでの秒数
	inline constexpr float kFlashOutTime = 0.35f; //白が消えるまでの秒数

	//威嚇のときに出すボスの名前
	inline constexpr const char* kNameTexture = "Resources/ApplicationResources/UI/Boss/tumikingtext.png"; //画面と同じ大きさで、下に名前がある絵
	inline constexpr RyoEngine::Vector2 kNameLeftTop = { 400.0f, 645.0f }; //絵の中の名前の左上
	inline constexpr RyoEngine::Vector2 kNameRightBottom = { 1520.0f, 950.0f }; //絵の中の名前の右下
	inline constexpr float kNameStartScale = 1.8f; //ドン！と出始める大きさ
	inline constexpr float kNameSlamTime = 0.14f; //元の大きさより少し小さく縮みきるまでの秒数
	inline constexpr float kNameSpringSpeed = 22.0f; //ぷるんと揺れる速さ
	inline constexpr float kNameSpringDamping = 6.0f; //ぷるんが収まる速さ
	inline constexpr float kNameSquash = 0.12f; //縮みきったときに縦につぶれる量
	inline constexpr float kNameShake = 10.0f; //出た瞬間に揺れるピクセル
	inline constexpr float kNameFadeTime = 0.35f; //消えるまでの秒数
}
