#pragma once
#include <RyoEngine.h>
#include <array>
#include "../Boss/BossRig.h"
#include "../Boss/AngerSteam.h"

namespace App
{
	class Floor;
	class GameDirection;

	//ゲームの始まりのボスの登場
	//胴体だけが上から落ちてきてドスン、ぷるぷる震え、頭と両手と両足が降ってきてバタン、1つずつ飛んできてガシャンと合体し、両腕を広げて威嚇する
	class BossEntrance
	{
	public:
		//今の場面
		enum class Stage
		{
			Hidden, //見えない
			TorsoFall, //胴体が落ちてくる
			Tremble, //胴体がぷるぷる震える
			Rain, //パーツが降ってきて倒れる
			Assemble, //1つずつ合体する
			Roar, //威嚇する
			Done, //登場し終わって立っている
		};

		BossEntrance() = default;
		~BossEntrance() = default;

		//モデルを持つパーツのボスを持つのでコピーとムーブを禁止する
		BossEntrance(const BossEntrance&) = delete;
		BossEntrance& operator=(const BossEntrance&) = delete;
		BossEntrance(BossEntrance&&) = delete;
		BossEntrance& operator=(BossEntrance&&) = delete;

		void Initialize(); //パーツのボスと湯気を用意する
		//feetの位置にyawDeg度を向いて立つボスの、胴体を上から落とし始める
		void Begin(const RyoEngine::Vector3& feet, float yawDeg);
		void Update(float deltaTime, Floor& floor, GameDirection& direction);
		void Skip(); //全部つながって立っている所まで飛ばす
		void Draw();

		Stage GetStage() const { return stage_; }
		RyoEngine::Vector3 GetTorsoPosition() const { return torso_; } //胴体の下の位置で、カメラで追う
		RyoEngine::Vector3 GetChest() const; //合体したボスの胸のあたり

	private:
		//落ちてきて床に倒れているパーツ1つ
		struct Piece
		{
			BossPart part = BossPart::Head; //どのパーツか
			RyoEngine::Vector3 rest{}; //床に倒れている関節の位置
			RyoEngine::Vector3 restRotate{}; //床に倒れている回転
			bool isLanded = false; //床に着いたか
			bool isAttached = false; //体につながったか
		};
		static constexpr size_t kPieceCount = 5; //頭と両手と両足

		void SetStage(Stage stage); //場面を変える
		void UpdateTorso(Floor& floor, GameDirection& direction); //胴体の位置と震え
		void UpdateRain(Floor& floor, GameDirection& direction); //パーツを降らせてバタン
		void UpdateAssemble(Floor& floor, GameDirection& direction); //1つずつ飛ばしてガシャン
		BossPose MakeRoarPose() const; //両腕を広げて胸をそらす
		float GetAttachTime(size_t order) const; //order番目のパーツが飛んでいく秒数

		BossRig rig_; //6つのパーツに分けたボス
		AngerSteam steam_; //威嚇で吹く湯気
		std::array<Piece, kPieceCount> pieces_{}; //降ってくるパーツで、合体する順
		Stage stage_ = Stage::Hidden;
		RyoEngine::Vector3 feet_{}; //合体したボスの足元
		RyoEngine::Vector3 torso_{}; //今の胴体の下の位置
		float yawDeg_ = 0.0f; //向いている度数
		float timer_ = 0.0f; //今の場面に入ってからの秒数
		float squash_ = 0.0f; //縦につぶす量
		float flash_ = 0.0f; //白い光の強さ
		float rumbleTimer_ = 0.0f; //次に揺らし直すまでの秒数
		size_t attachIndex_ = 0; //今飛んでいるパーツの番号
	};
}
