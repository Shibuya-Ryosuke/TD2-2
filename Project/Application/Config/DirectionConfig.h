#pragma once
#include <RyoEngine.h>
#include <array>
#include <cstddef>
#include <cstdint>

namespace App::DirectionConfig
{
	//演出の時間と色と強さの数値

	//場面切り替えの積み木
	inline constexpr const char* kTransitionBlockShader = "TransitionBlock"; //場面切り替えの積み木と床の欠片のシェーダー
	inline constexpr float kTransitionDepth = 20.0f; //遠近法のカメラから積み木の壁までの縮める前の距離
	inline constexpr float kTransitionNearScale = 0.05f; //遠近法のときに積み木をカメラの近くへ縮める倍率で、壁はカメラから1の所に来る
	inline constexpr float kTransitionOrthoDepth = 2.0f; //平行投影のカメラから積み木の壁までの距離で、床より手前
	inline constexpr float kTransitionOrthoFovY = 0.6f; //平行投影のカメラでも、ほかの場面と同じ立体に見せるために積み木だけに使う遠近法の縦の画角
	inline constexpr float kTransitionNearHide = 0.5f; //これよりカメラに近づいたブロックは消す
	inline constexpr float kTransitionMaxDeltaTime = 0.1f; //重いフレームで演出が飛ばないように進む秒数を制限する
	//ドン！の縁の光に使うパステルの色
	inline constexpr std::array<RyoEngine::Vector4, 6> kTransitionPopColors = { {
		{ 1.0f, 0.55f, 0.75f, 1.0f }, //ピンク
		{ 1.0f, 0.85f, 0.35f, 1.0f }, //きいろ
		{ 0.5f, 0.95f, 0.7f, 1.0f }, //ミント
		{ 0.5f, 0.8f, 1.0f, 1.0f }, //みずいろ
		{ 0.78f, 0.6f, 1.0f, 1.0f }, //むらさき
		{ 1.0f, 0.68f, 0.45f, 1.0f }, //オレンジ
	} };
	//積み木が外側から中央へ埋まり、切り替え後に下へ落ちる
	inline constexpr int32_t kTransitionColumns = 9; //画面を覆う最大の列数
	inline constexpr int32_t kTransitionRows = 5; //画面を覆う段数
	inline constexpr float kTransitionImpactTime = 2.20f; //中央の積み木がぶつかるまでの秒数
	inline constexpr float kTransitionCoverTime = 2.45f; //次のシーンへ切り替えるまでの秒数
	inline constexpr float kTransitionDropTime = 1.55f; //切り替え後に積み木が画面から落ちきるまでの秒数

	//床が崩れる演出
	//ハートがポンっ、ガン！でヒビ、ガン！でぱっかーん、ガタガタ、ひびにそって砕ける
	inline constexpr const char* kFloorTileShader = "FloorTile";
	inline constexpr RyoEngine::Vector3 kHeartColor = { 1.0f, 0.3f, 0.62f }; //飛び散る欠片の光の色
	inline constexpr float kHeartPopTime = 0.3f; //ハートがポンっと出て落ち着くまでの秒数
	inline constexpr std::array<float, 2> kHammerHits = { { 0.35f, 0.62f } }; //崩れるまでの時間に対するガン！2回のタイミング
	inline constexpr float kHeartCrackTime = 0.15f; //1回目のガン！でヒビが走りきるまでの秒数
	inline constexpr float kHeartBreakTime = 0.3f; //2回目のガン！でハートが割れて消えるまでの秒数
	inline constexpr float kTileCrackTime = 0.12f; //2回目のガン！でひびがタイル全体へ走りきるまでの秒数
	inline constexpr float kHammerFlashDecay = 12.0f; //ガン！の光が消える速さ
	inline constexpr float kHammerJolt = 0.1f; //ガン！でタイルがビクッと沈む量
	inline constexpr float kCrumbleShakeTime = 0.45f; //穴になる何秒前からガタガタ揺れるか
	inline constexpr float kCrumbleShakeDistance = 0.08f; //ガタガタのいちばん大きい揺れ幅
	inline constexpr float kCrumbleShakeSpeed = 55.0f; //ガタガタの速さ
	inline constexpr float kCrumblePuff = 0.12f; //穴になる直前にぷくっとふくらむ量
	inline constexpr float kDropPop = 0.15f; //落ち始めにぽんっとふくらむ量
	inline constexpr float kWearGrowTime = 0.35f; //穴のとなりになった床に細いヒビが広がりきるまでの秒数
	inline constexpr float kDropPopTime = 0.25f; //落ちる時間に対するぽんっの長さ
	inline constexpr float kIsolatedDissolveStart = 0.3f; //切り離された床がどこまで落ちたら砕け始めるか
	//砕けたときに飛び散るピンクの欠片
	inline constexpr size_t kShardPoolSize = 96; //使い回す欠片の数
	inline constexpr int32_t kWoodShardsPerTile = 8; //砕けた1マスから飛ぶ木片の数
	inline constexpr float kWoodShardSize = 0.14f; //タイルの幅に対する木片の基準サイズ
	inline constexpr float kWoodShardSpeed = 2.7f; //木片が外へ飛ぶ速さ
	inline constexpr float kWoodShardJump = 2.2f; //木片が上へはじける速さ
	inline constexpr float kWoodShardLife = 0.72f; //木片が消えるまでの秒数
	inline constexpr int32_t kShardsPerTile = 6; //1マスで飛ぶ欠片の数
	inline constexpr float kShardSize = 0.2f; //タイルの幅に対する欠片の大きさ
	inline constexpr float kShardSpeed = 3.0f; //外へ飛ぶ速さ
	inline constexpr float kShardJump = 5.0f; //上へはじける速さ
	inline constexpr float kShardGravity = 20.0f; //落ちる強さ
	inline constexpr float kShardLife = 0.6f; //消えるまでの秒数
	inline constexpr float kShardGlow = 0.8f; //欠片の光の強さ
	inline constexpr RyoEngine::Vector4 kShardColor = { 1.0f, 0.62f, 0.8f, 1.0f }; //欠片の色

	//見た目だけのプレイヤーの着地のピカッとほこり
	inline constexpr const char* kPlayerPopShader = "PlayerPop"; //着地でふちがピカッと光るシェーダー
	inline constexpr float kPlayerLandSpeedRef = 10.0f; //この速さの着地をふつうの着地にする
	inline constexpr float kPlayerLandMinSpeed = 3.0f; //これより遅い着地はピカッとしない
	inline constexpr float kPlayerStopSpeed = 2.0f; //着地したとみなす止まった速さ
	inline constexpr float kPlayerTeleportDistance = 2.0f; //1フレームでこれより動いたら置き直しとみなす
	inline constexpr float kPlayerLandGlow = 0.0f; //着地のピカッの強さで、移動で光らないように0
	inline constexpr float kPlayerLandGlowDecay = 7.0f; //ピカッが消える速さ
	//向きが変わったときにクルッと回る
	inline constexpr float kPlayerTurnSpeed = 1800.0f; //1秒に回る度数で、半回転が0.1秒

	//プレイヤーのアニメーションで、名前はglbの中のアニメーションの名前
	inline constexpr const char* kPlayerJumpFile = "Model/player/animation/Player/playerJump.glb"; //移動のアニメーションのファイル
	inline constexpr const char* kPlayerSwingFile = "Model/player/animation/Player/playerSwingDown.glb"; //足場を壊すアニメーションのファイル
	inline constexpr const char* kPlayerPoseFile = "Model/player/animation/Player/playerPice.glb"; //クリアのポーズのファイル
	inline constexpr const char* kPlayerIdleClip = "Animation"; //モデルのplayerIdol.glbに入っている、片側を見てから反対側を見る待機
	inline constexpr float kPlayerIdleSpeed = 0.85f; //待機を行きと帰りで流す速さ
	inline constexpr float kPlayerIdleHold = 0.4f; //待機の行きと帰りのはしで止まる秒数
	inline constexpr float kPlayerIdleEase = 0.6f; //待機のはしでゆっくり止まって動き出す強さで、0で一定の速さ
	inline constexpr const char* kPlayerJumpClip = "Jump"; //移動で1回跳ぶ
	inline constexpr const char* kPlayerSwingClip = "Swing"; //ハンマーを振り下ろして首をかしげる
	inline constexpr const char* kPlayerPoseClip = "Pose"; //クリアのポーズ
	inline constexpr float kPlayerAnimBlend = 0.12f; //アニメーションを切り替えるときに混ぜる秒数
	inline constexpr float kPlayerJumpLandTime = 0.69f; //ジャンプのアニメーションで足が床に着く秒
	inline constexpr float kPlayerSwingStartTime = 0.12f; //振るアニメーションの、腕がほとんど動かない最初をとばして始める秒
	inline constexpr float kPlayerSwingBlend = 0.04f; //振るアニメーションに切り替えるときに混ぜる秒数で、すぐ振り始める
	inline constexpr float kPlayerSwingSpeed = 5.1f; //振り上げてから振り下ろすまでの再生の速さで、押してから0.25秒で当たる
	inline constexpr float kPlayerSwingImpactTime = 1.39f; //振るアニメーションでハンマーが床に当たる秒
	inline constexpr float kPlayerSwingAfterSpeed = 4.2f; //当たってから首をかしげ終わるまでの再生の速さで、0.13秒で終わる
	inline constexpr float kSwingImpactDelay = (kPlayerSwingImpactTime - kPlayerSwingStartTime) / kPlayerSwingSpeed; //ボタンを押してからハンマーが当たるまでの秒数
	inline constexpr float kBreakRejectJiggle = 1.3f; //チュートリアルで壊せないマスを叩いたときのぷるるんの強さ

	//足場を壊すときに右手で振るハンマー
	inline constexpr const char* kHammerModel = "Model/hanmer/hanmer.obj"; //柄の下が原点で柄が上へのびるハンマー
	inline constexpr const char* kHammerJoint = "Hand.R"; //ハンマーを持つ右手のボーン
	inline constexpr RyoEngine::Vector3 kHammerRotateDeg = { -38.414f, -2.325f, -55.391f }; //右手のボーンから見たハンマーの向き
	inline constexpr RyoEngine::Vector3 kHammerOffset = { -0.2307f, -0.0285f, 0.2173f }; //右手のボーンから見たハンマーの柄の下の位置
	inline constexpr float kHammerGrip = 0.35f; //手で持つ所の柄の下からの高さで、床にめり込むときはここを中心に起こす
	inline constexpr RyoEngine::Vector3 kHammerHeadMin = { -0.94f, 1.78f, -0.5f }; //ハンマーの頭の箱のいちばん小さい角
	inline constexpr RyoEngine::Vector3 kHammerHeadMax = { 0.94f, 3.14f, 0.88f }; //ハンマーの頭の箱のいちばん大きい角
	inline constexpr float kHammerPopTime = 0.05f; //振り始めにポンっと出てくる秒数
	inline constexpr float kHammerHideTime = 0.1f; //首をかしげ終わってからしゅっと消える秒数で、消えたら動ける

	//クリアのときにプレイヤーをアップにしてポーズ
	inline constexpr float kClearZoomTime = 1.0f; //カメラがプレイヤーへ寄っていく秒数
	inline constexpr float kClearZoomOrthoSize = 3.55f; //寄ったときに画面の縦の半分に映す長さ
	inline constexpr float kClearFocusHeight = 1.2f; //画面の真ん中に来るプレイヤーの足元からの高さ
	inline constexpr float kClearHoldTime = 1.0f; //ポーズのあとクリア画面へ行くまで待つ秒数

	//やられ演出で寄ってから吹っ飛ばし、倒れて二度跳ねる
	inline constexpr float kDefeatZoomTime = 0.48f; //プレイヤーへ寄りきるまでの秒数
	inline constexpr float kDefeatOrthoSize = 3.75f; //寄ったときに画面の縦の半分に映す長さ
	inline constexpr float kDefeatFlightTime = 0.82f; //となりのマスへ吹っ飛ぶ秒数
	inline constexpr float kDefeatHopHeight = 1.08f; //吹っ飛ぶときの山の高さ
	//HPが1で穴に落ちて尻もちをついたとき、吹っ飛ぶかわりにその場でふらふらしてからあおむけに倒れる
	inline constexpr float kDefeatDizzySpeed = 7.0f; //上半身をぐるぐる回す速さで、1秒に進むラジアン
	inline constexpr float kDefeatDizzyTwist = 12.0f; //上半身を左右にひねる度
	inline constexpr float kDefeatDizzyLean = 6.0f; //上半身を前後にゆらす度
	inline constexpr float kDefeatDizzyHead = 14.0f; //頭をかしげる度
	inline constexpr float kStuckBossHopTime = 0.45f; //詰んで足場が揺れ始めたときに、ボスがプレイヤーから離れた足場へ跳びのく秒数
	inline constexpr float kStuckBossHopHeight = 1.6f; //跳びのくときの山の高さ
	inline constexpr int32_t kStuckBossKeepAway = 1; //跳びのく先にしない、プレイヤーのまわりのマスの広さ
	inline constexpr float kFatalSitTime = 0.35f; //HPが1で落ちて尻もちをついてから、やられ演出を始めるまでの秒数
	inline constexpr float kDefeatTipTime = 0.64f; //着いてから仰向けに倒れきるまでの秒数
	inline constexpr float kDefeatBounceTime = 0.23f; //倒れて1回目に跳ねる秒数
	inline constexpr float kDefeatBounceHeight = 0.21f; //1回目に跳ねる高さ
	inline constexpr float kDefeatSecondBounceTime = 0.16f; //2回目に跳ねる秒数
	inline constexpr float kDefeatSecondBounceHeight = 0.075f; //2回目に跳ねる高さ
	inline constexpr float kDefeatHoldTime = 0.30f; //止まってから積み木の切り替えを始めるまでの秒数
	inline constexpr float kDefeatMaxDeltaTime = 0.08f; //重いフレームで演出が飛ばないように進む秒数を制限する
	inline constexpr float kDefeatFocusHeight = 1.4f; //吹っ飛ぶ間に画面の真ん中に来る足元からの高さ
	inline constexpr float kDefeatDownFocusHeight = 0.7f; //倒れたあとに画面の真ん中に来る足元からの高さ
	inline constexpr float kDefeatBounceTilt = 7.0f; //1回目に跳ねたときに起き上がる度数
	inline constexpr float kDefeatSecondBounceTilt = 3.0f; //2回目に跳ねたときに起き上がる度数
	//寄りながらカメラを斜め横へ回り込ませて、ボスが画面の上で重なったら透かす
	inline constexpr float kDefeatOrbitDeg = 35.0f; //回り込む度数で、吹っ飛ぶ向きが横から見える方へ回る
	inline constexpr float kDefeatOrbitAxisMargin = 20.0f; //回った先がマスの線の向きからこの度数より近いと、タイルのすき間から奥の空が線に見えるので選ばない
	inline constexpr float kDefeatBossFadeTime = 0.25f; //ボスが透けきるまでの秒数
	inline constexpr float kDefeatBossFadeAlpha = 0.0f; //透けきったときのボスの濃さで、0で消えて0.3くらいなら半透明で残る
	inline constexpr float kDefeatBossViewRadius = 2.7f; //重なりを見るときのボスの横の半分で、腕を広げたモデルの端まで入れる
	inline constexpr float kDefeatBossViewHeight = 6.0f; //重なりを見るときのボスの高さ
	inline constexpr float kDefeatPlayerViewHalfWidth = 0.7f; //重なりを見るときのプレイヤーの横の半分
	inline constexpr float kDefeatPlayerViewHeight = 1.9f; //重なりを見るときのプレイヤーの高さ
	//じたばたと尻もちの姿勢
	inline constexpr float kPoseBlendSpeed = 10.0f; //姿勢が切りかわる速さ
	inline constexpr float kSitDropSpeed = 25.0f; //尻もちでどすんと座る速さ
	inline constexpr float kBreatheSpeed = 3.2f; //じっと立って呼吸する速さ
	inline constexpr float kBreatheBob = 0.025f; //呼吸で体が上下する高さ
	inline constexpr float kFightBlendSpeed = 22.0f; //ファイティングポーズになるまでの速さ
	inline constexpr float kFightBounceSpeed = 7.0f; //ファイティングポーズでぴょこぴょこはずむ速さ
	inline constexpr float kFightBounce = 0.06f; //ファイティングポーズではずむ高さ
	inline constexpr float kCheerWaveSpeed = 12.0f; //わーいで両手をふりふりする速さ
	inline constexpr float kFlailSpeed = 22.0f; //じたばたで手足を振る速さ
	inline constexpr float kSitSink = 1.0f; //尻もちで沈む高さで、プレイヤーの倍率をかける前の長さ

	//ボス戦で穴に落ちたとき
	inline constexpr float kFallTime = 1.3f; //じたばたしながら下の層へ落ちる秒数
	inline constexpr float kFallZoomTime = 0.45f; //プレイヤーへ寄りきるまでの秒数
	inline constexpr float kFallZoomOrthoSize = 6.0f; //寄ったときに画面の縦の半分に映す長さ
	inline constexpr float kFallFloorShrinkTime = 0.5f; //落ちた層の床が小さくなって消えるまでの秒数
	inline constexpr float kFallLandJiggle = 1.6f; //尻もちで足場が揺れる強さ
	//ハンマーが足場に当たった瞬間にパキッと飛ぶ、ほんとに小さい木のかけら
	inline constexpr int32_t kHammerChipCount = 7; //1回で飛ぶかけらの数
	inline constexpr float kHammerChipSize = 0.07f; //かけらの基準の大きさ
	inline constexpr float kHammerChipSpeedMin = 2.2f; //かけらが横へ飛ぶいちばんおそい速さ
	inline constexpr float kHammerChipSpeedMax = 4.0f; //かけらが横へ飛ぶいちばん速い速さ
	inline constexpr float kHammerChipUpMin = 3.0f; //かけらが上へはじけるいちばんおそい速さ
	inline constexpr float kHammerChipUpMax = 5.0f; //かけらが上へはじけるいちばん速い速さ
	inline constexpr float kHammerChipSpread = 70.0f; //プレイヤーから遠ざかる向きを中心に、左右へ散らばる度
	inline constexpr float kHammerChipBackRate = 0.25f; //プレイヤーの方へも飛ぶかけらの割合
	inline constexpr float kHammerChipGravity = 22.0f; //かけらを下へ引く強さ
	inline constexpr float kHammerChipBounce = 0.35f; //床でコツンとはねる上向きの速さで、上へはじけるいちばんおそい速さに対する割合
	inline constexpr float kHammerChipFriction = 0.55f; //床ではねるときに残る横の速さの割合
	inline constexpr float kHammerChipLife = 0.6f; //かけらが消えるまでの秒数
	inline constexpr float kHammerChipShrinkRate = 0.4f; //消えるまでの終わりのこの割合で小さくなる
	inline constexpr float kHammerImpactHearts = 1.15f; //打撃で足場から出るハートの強さ
	inline constexpr float kHammerHeartSizeScale = 1.25f; //打撃で出るハートの大きさの倍率
	inline constexpr float kFallLandHearts = 1.6f; //尻もちで出るハートの強さ
	inline constexpr float kFallLandShake = 0.35f; //尻もちで画面が揺れる強さ
	inline constexpr float kFallSitTime = 0.9f; //尻もちをついている秒数
	inline constexpr float kFallBossDropTime = 0.6f; //ボスが上から降りてくる秒数
	inline constexpr float kFallBossDropHeight = 14.0f; //ボスが降り始める高さ
	inline constexpr float kFallBossLandShake = 0.6f; //ボスが着いたときに画面が揺れる強さ
	inline constexpr float kFallZoomOutTime = 0.5f; //ボスが着いてからカメラが戻りきるまでの秒数

	//跳んだときと着地で足場からはじけて舞い上がるハート
	inline constexpr const char* kHeartPopShader = "HeartPop";
	inline constexpr size_t kHeartPoolSize = 64; //使い回すハートの数
	inline constexpr float kHeartMaxPower = 1.4f; //強い着地でも数と高さがこれ以上ふえない強さ
	inline constexpr int32_t kHeartPerBurst = 5; //ふつうの着地で出る数で、控えめにする
	inline constexpr float kHeartSize = 0.5f; //大きさで、形はわかるけど主張しすぎない大きさ
	inline constexpr float kHeartRingRadius = 0.4f; //足元のどれくらい外から出るか
	inline constexpr float kHeartOutSpeed = 1.0f; //外へ広がる速さ
	inline constexpr float kHeartUpSpeed = 1.8f; //上へはじける速さで、足元の少し上までにする
	inline constexpr float kHeartBuoyancy = 0.3f; //ふわっと浮いていく強さ
	inline constexpr float kHeartDrag = 2.6f; //だんだん遅くなる強さ
	inline constexpr float kHeartSwaySpeed = 7.0f; //左右にゆれる速さ
	inline constexpr float kHeartSwayWidth = 0.1f; //左右にゆれる幅
	inline constexpr float kHeartBurstPopTime = 0.18f; //ぽんっと出てくる秒数
	inline constexpr float kHeartLife = 0.8f; //消えるまでの秒数
	inline constexpr float kHeartTilt = 0.35f; //ハートが左右に傾くいちばん大きいラジアン
	inline constexpr float kHeartTiltSpeed = 1.5f; //ハートが傾いていく速さのいちばん大きい値
	inline constexpr float kHeartGlow = 0.8f; //光の強さ
	inline constexpr std::array<RyoEngine::Vector4, 6> kHeartColors = { { //ホットピンク、桃、ミント、ラベンダー、水色、ピーチ
		{ 1.0f, 0.18f, 0.55f, 1.0f },
		{ 1.0f, 0.55f, 0.75f, 1.0f },
		{ 0.45f, 0.95f, 0.75f, 1.0f },
		{ 0.75f, 0.55f, 1.0f, 1.0f },
		{ 0.45f, 0.85f, 1.0f, 1.0f },
		{ 1.0f, 0.7f, 0.5f, 1.0f } } };

	//クリアのポーズが決まった瞬間に肩の外で弾けるハートと星
	inline constexpr float kVictoryForward = 0.5f; //胸からカメラの方へ出す長さで、顔より手前にする
	inline constexpr float kVictoryLift = 0.43f; //胸から上へずらす高さ
	inline constexpr float kVictoryParticleScale = 1.5f; //ハートと白い星の大きさの倍率
	inline constexpr float kVictoryShoulder = 2.1f; //胸から肩の外まで横へ離す長さで、大きくしたハートが顔にかからないようにする
	inline constexpr float kVictoryStarOut = 0.6f; //ハートからさらに外へ星を離す長さ
	inline constexpr float kVictoryHandOut = 0.3f; //手から外へハートを離す長さ
	inline constexpr float kVictoryHandForward = 0.3f; //手からカメラの方へ出す長さで、手より手前にする
	inline constexpr int32_t kVictoryHeartsPerSide = 4; //片側に出すハートの数
	inline constexpr float kVictoryHeartSpacing = 0.29f; //ハートを縦にずらす間かく
	inline constexpr float kVictoryHeartOutMin = 0.06f; //外へずらして出す長さの最小
	inline constexpr float kVictoryHeartOutRange = 0.46f; //外へずらして出す長さのばらつき
	inline constexpr float kVictoryHeartSpeedMin = 0.55f; //外へ飛ぶ速さの最小
	inline constexpr float kVictoryHeartSpeedRange = 0.95f; //外へ飛ぶ速さのばらつき
	inline constexpr float kVictoryHeartRiseMin = 0.38f; //上へ飛ぶ速さの最小
	inline constexpr float kVictoryHeartRiseRange = 0.75f; //上へ飛ぶ速さのばらつき
	inline constexpr float kVictoryHeartSizeMin = 0.28f; //大きさの最小
	inline constexpr float kVictoryHeartSizeRange = 0.20f; //大きさのばらつき
	inline constexpr float kVictoryHeartLifeMin = 0.62f; //消えるまでの秒数の最小
	inline constexpr float kVictoryHeartLifeRange = 0.22f; //消えるまでの秒数のばらつき
	inline constexpr float kVictoryHeartPopSkip = 0.55f; //ぽんっと出る時間をどれだけとばして始めるか
	inline constexpr RyoEngine::Vector4 kVictoryHeartPale = { 1.0f, 0.63f, 0.84f, 1.0f }; //いちばん濃い淡いピンク
	inline constexpr RyoEngine::Vector4 kVictoryHeartPaleRange = { 0.0f, 0.17f, 0.12f, 0.0f }; //白っぽくなる方へのばらつき
	//エンジンのパーティクルで出す着地の光と勝利の星で、エディターに保存した値があるとそちらが優先
	inline constexpr const char* kLandingSparkName = "PlayerLandingSpark"; //着地の火花の名前
	inline constexpr const char* kLandingGlowName = "PlayerLandingGlow"; //着地の丸い光の名前
	inline constexpr const char* kVictoryStarName = "GalPeaceWhiteStar"; //勝利の白い星の名前
	inline constexpr float kLandingLift = 0.12f; //床に埋まらないように足元から上げる高さ
	inline constexpr uint32_t kLandingMaxParticles = 96; //着地の火花の最大の数
	inline constexpr uint32_t kLandingSparkCount = 16; //1回の着地で出す火花の数
	inline constexpr float kLandingRadius = 0.46f; //火花が出る輪の半径
	inline constexpr float kLandingInnerRatio = 0.5f; //輪の内側の空ける割合
	inline constexpr RyoEngine::Vector3 kLandingVelocityMin = { -2.45f, 0.9f, -2.45f }; //火花の速さの最小
	inline constexpr RyoEngine::Vector3 kLandingVelocityMax = { 2.45f, 3.1f, 2.45f }; //火花の速さの最大
	inline constexpr float kLandingGravity = 4.5f; //火花が落ちる強さ
	inline constexpr float kLandingDrag = 1.8f; //火花が遅くなる強さ
	inline constexpr float kLandingLifeMin = 0.27f; //火花が消えるまでの秒数の最小
	inline constexpr float kLandingLifeMax = 0.51f; //火花が消えるまでの秒数の最大
	inline constexpr float kLandingScaleMin = 0.14f; //火花の大きさの最小
	inline constexpr float kLandingScaleMax = 0.30f; //火花の大きさの最大
	inline constexpr float kLandingEndScale = 0.15f; //消えるときの大きさの割合
	inline constexpr RyoEngine::Vector4 kLandingColorA = { 1.0f, 0.18f, 0.53f, 0.72f }; //火花の濃いピンク
	inline constexpr RyoEngine::Vector4 kLandingColorB = { 1.0f, 0.64f, 0.85f, 0.94f }; //火花の淡いピンク
	inline constexpr float kLandingIntensity = 2.1f; //火花の明るさ
	inline constexpr uint32_t kLandingGlowCount = 10; //火花に重ねる丸い光の数
	inline constexpr float kLandingGlowScaleMin = 0.225f; //丸い光の大きさの最小
	inline constexpr float kLandingGlowScaleMax = 0.46f; //丸い光の大きさの最大
	inline constexpr float kLandingGlowLifeMin = 0.18f; //丸い光が消えるまでの秒数の最小
	inline constexpr float kLandingGlowLifeMax = 0.35f; //丸い光が消えるまでの秒数の最大
	inline constexpr float kLandingGlowAlphaA = 0.32f; //丸い光の濃いピンクの濃さ
	inline constexpr float kLandingGlowAlphaB = 0.53f; //丸い光の淡いピンクの濃さ
	inline constexpr uint32_t kVictoryStarMaxParticles = 96; //勝利の星の最大の数
	inline constexpr uint32_t kVictoryStarCount = 13; //1回に出す星の数
	inline constexpr float kVictoryStarRadius = 0.48f; //星が出る輪の半径
	inline constexpr float kVictoryStarInnerRatio = 0.35f; //輪の内側の空ける割合
	inline constexpr float kVictoryStarSpeedMin = 0.65f; //外へ飛ぶ速さの最小
	inline constexpr float kVictoryStarSpeedMax = 1.45f; //外へ飛ぶ速さの最大
	inline constexpr float kVictoryStarDrag = 2.3f; //星が遅くなる強さ
	inline constexpr float kVictoryStarLifeMin = 0.4f; //星が消えるまでの秒数の最小
	inline constexpr float kVictoryStarLifeMax = 0.81f; //星が消えるまでの秒数の最大
	inline constexpr float kVictoryStarScaleMin = 0.08f; //星の大きさの最小
	inline constexpr float kVictoryStarScaleMax = 0.20f; //星の大きさの最大
	inline constexpr float kVictoryStarEndScale = 0.35f; //消えるときの大きさの割合
	inline constexpr float kVictoryStarSpin = 50.0f; //1秒に回るいちばん大きい度数
	inline constexpr RyoEngine::Vector4 kVictoryStarColorA = { 1.0f, 0.97f, 0.99f, 0.60f }; //ほんのりピンクの白
	inline constexpr RyoEngine::Vector4 kVictoryStarColorB = { 1.0f, 1.0f, 1.0f, 0.90f }; //まっ白
	inline constexpr float kVictoryStarIntensity = 2.10f; //星の明るさ
	//ゲームシーンの色の仕上げ
	inline constexpr bool kGameUsesAces = false; //trueで明るい所をなめらかに詰めるACESを使い、falseで画像の色のまま出す

	//ダメージを受けたときに赤くぎらっと光る画面のふち
	inline constexpr const char* kDamageVignetteShader = "DamageVignette";
	inline constexpr float kDamageFlashRise = 0.04f; //パッと光るまでの秒数
	inline constexpr float kDamageFlashTime = 0.75f; //光り始めてからすっと消えるまでの秒数
	inline constexpr float kDamageFlashStrength = 1.0f; //シェーダーの値に掛ける強さ
	inline constexpr float kDamageShakePower = 0.45f; //ダメージで画面が揺れる強さ

	//画面の揺れ
	inline constexpr float kShakeTime = 0.35f; //強さ1で揺れが収まるまでの秒数
	inline constexpr float kShakeSpeed = 55.0f; //揺れの速さ

	//層を降りるときに下から上へ流れる線
	inline constexpr const char* kFallLinesShader = "FallLines";
	inline constexpr float kFallLinesRise = 0.15f; //線が出きるまでの秒数
	inline constexpr float kFallLinesFade = 0.3f; //降り終わってから消えるまでの秒数
	inline constexpr float kFallLinesStrength = 1.0f; //線の強さ

	//着地したときの足場のぷるるん
	inline constexpr float kJiggleRadius = 1.5f; //揺れが広がるマスの数
	inline constexpr float kJiggleRippleDelay = 0.05f; //1マス離れるごとに揺れ始めが遅れる秒数
	inline constexpr float kJiggleDepth = 0.12f; //沈む深さ
	inline constexpr float kJiggleSquash = 0.35f; //縦につぶれる量
	inline constexpr float kJiggleWiden = 0.08f; //横にふくらむ量
	inline constexpr float kJiggleDamping = 7.0f; //ぷるぷるが収まる速さ
	inline constexpr float kJiggleSpeed = 32.0f; //ぷるぷるの速さ
	inline constexpr float kJigglePlayerMax = 1.8f; //プレイヤーの着地の強さの上限
	inline constexpr float kJiggleBossPower = 1.6f; //重いボスの着地の強さ

	//プレイヤーがやられたら、倒れた姿が見えるように突起を床へひっこめる
	inline constexpr float kSpikeSinkTime = 0.35f; //突起が床へひっこみきるまでの秒数

	//飛んでいるミサイルと槍の後ろに、キラキラと星を少しずつ置いて光の尾にする
	inline constexpr const char* kTrailShader = "PopShape"; //板に星とキラキラを描くシェーダー
	inline constexpr int32_t kTrailCount = 160; //同時に出せる光の粒の数
	inline constexpr float kTrailInterval = 0.04f; //1つの弾が光の粒を置く間の秒数
	inline constexpr float kTrailLife = 0.4f; //光の粒が消えるまでの秒数
	inline constexpr float kTrailSize = 0.6f; //光の粒の大きさ
	inline constexpr float kTrailSizeRandom = 0.25f; //光の粒の大きさのばらつき
	inline constexpr float kTrailJitter = 0.18f; //光の粒を置く所のばらつき
	inline constexpr float kTrailRise = 0.5f; //光の粒が1秒に浮く高さ
	inline constexpr float kTrailSpin = 220.0f; //光の粒が1秒に回る度
	inline constexpr float kTrailStarRate = 0.25f; //光の粒のうち星にする割合で、ほかはキラキラ
	inline constexpr float kTrailWhiten = 0.3f; //1粒ごとにばらばらにえらんだ虹色を白へ寄せる割合で、光の粒をやわらかい色にする

	//プレイヤーが歩くと、決まった距離ごとに左右の足もとから小さなほこりを立てる
	inline constexpr const char* kFootDustShader = "FootDust"; //板に小さなほこりを描くシェーダー
	inline constexpr int32_t kFootDustCount = 24; //同時に出せるほこりの数
	inline constexpr float kFootDustStep = 1.1f; //ほこりを立てる、歩いた距離の間
	inline constexpr float kFootDustTeleport = 1.5f; //1フレームでこれより動いたら、ワープとみなしてほこりを立てない
	inline constexpr float kFootDustSide = 0.35f; //左右の足の、まん中からの横のずれ
	inline constexpr float kFootDustBehind = 0.3f; //進む向きと反対へずらす量
	inline constexpr float kFootDustLift = 0.25f; //床から浮かせる高さ
	inline constexpr float kFootDustLife = 0.55f; //ほこりが消えるまでの秒数
	inline constexpr float kFootDustStartSize = 0.5f; //立ったときの大きさ
	inline constexpr float kFootDustEndSize = 1.1f; //消えるときの大きさ
	inline constexpr float kFootDustRise = 0.45f; //1秒に浮く高さ
	inline constexpr float kFootDustDrift = 0.5f; //1秒に進む向きと反対へ流れる量
	inline constexpr float kFootDustOpacity = 0.75f; //ほこりの濃さ
}
