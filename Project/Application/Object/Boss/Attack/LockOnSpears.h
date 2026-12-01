#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <vector>
#include "../BossTuning.h"

namespace App {
	//プレイヤーの周りを回る槍を、間隔をあけて1本ずつプレイヤーへ撃つ
	//床を崩した直後に正面で受けると跳ね返り、ボスに当たるとボスにダメージ
	class LockOnSpears {
	public:
		//1本の槍
		struct Spear {
			RyoEngine::Vector3 position{};  // 今の位置
			RyoEngine::Vector3 direction{}; // 向き。撃つ前はプレイヤーの方を向いている
			RyoEngine::Vector3 origin{};    // 撃った位置
			float lifetime = 0.0f;          // 消えるまでの残り秒数
			int32_t index = 0;              // 回っているときの並び順
			bool isFired = false;           // もう撃ったか
			bool isReflected = false;       // 跳ね返されたか
			bool isBlinking = false;        // 撃つ前の点滅で光っているか
		};

		//槍の数や速さ。使う攻撃が今の形態の値から作って渡す
		struct Settings {
			int32_t count = 5;            // 槍の本数
			float distance = 7.0f;        // プレイヤーから何マス離れて回るか
			float orbitSpeed = 45.0f;     // 回る速さ。1秒に何度
			float interval = 1.0f;        // 撃つ間隔の秒数
			float speed = 14.0f;          // 飛ぶ速さ
			float blinkTime = 0.65f;      // 撃つ前に点滅する秒数
			int32_t reflectDamage = 20;   // 跳ね返した槍がボスに当たったときのダメージ
			bool isVolley = false;        // trueなら1回目は奇数番号、2回目は偶数番号の槍をまとめて撃つ
		};

		//プレイヤーが槍を跳ね返せるか
		struct Guard {
			bool isActive = false;        // 床を崩した直後で跳ね返せるか
			RyoEngine::Vector3 forward{}; // プレイヤーの正面の向き
		};

		//槍をプレイヤーの周りに並べて始める。tileSizeは1マスの大きさ
		void Start(const RyoEngine::Vector3& player, float tileSize, const Settings& settings);
		//槍を回して撃って進める。プレイヤーに当たったらダメージを返す
		//damageはプレイヤーに当たったときのダメージ
		int32_t Update(const RyoEngine::Vector3& player, const RyoEngine::Vector3& bossPos, const Guard& guard, int32_t damage, float deltaTime);
		//槍を全部消してやめる
		void Cancel();

		//槍が残っているか
		bool IsActive() const { return isActive_; }
		//このフレームで跳ね返した槍がボスに当たったダメージ
		int32_t GetReflectedDamageThisTick() const { return reflectedDamageThisTick_; }
		//今ある槍
		const std::vector<Spear>& GetSpears() const { return spears_; }

	private:
		//まだ撃っていない槍をプレイヤーの周りで回す
		void UpdateFollowers(const RyoEngine::Vector3& player);
		//槍をプレイヤーの体のまん中へ向けて撃つ
		void Fire(Spear& spear, const RyoEngine::Vector3& player);
		//次に撃つ槍を撃つ。一斉射撃なら番号の奇数か偶数の槍をまとめて撃つ
		void FireNext(const RyoEngine::Vector3& player);
		//一斉射撃で次に撃つ槍の番号が奇数なら1、偶数なら0
		int32_t GetVolleyParity() const;
		//次に撃つ槍か。撃つ前の点滅に使う
		bool IsNextShot(const Spear& spear) const;
		//プレイヤーの正面の箱に当たったら跳ね返す。当たった位置をpointに入れる
		bool TryReflect(const RyoEngine::Vector3& start, const RyoEngine::Vector3& end, const RyoEngine::Vector3& direction,
			const RyoEngine::Vector3& player, const Guard& guard, RyoEngine::Vector3& point) const;
		//跳ね返した槍がボスの体に当たったか
		bool HitsBoss(const RyoEngine::Vector3& start, const RyoEngine::Vector3& end, const RyoEngine::Vector3& direction, const RyoEngine::Vector3& bossPos) const;
		//槍がプレイヤーの体に当たったか
		bool HitsPlayer(const RyoEngine::Vector3& start, const RyoEngine::Vector3& end, const RyoEngine::Vector3& player) const;

		//startからendへの線が、原点が真ん中で半分の大きさがhalfの箱に当たるか。当たったら線の割合をhitRateに入れる
		static bool SegmentHitsBox(const RyoEngine::Vector3& start, const RyoEngine::Vector3& end, const RyoEngine::Vector3& half, float& hitRate);
		//1つの軸について、線が箱の幅に入っている割合の範囲を狭める
		static bool ClipAxis(float start, float delta, float half, float& enter, float& exit);

	private:
		Settings settings_{};                // 槍の数や速さ。Startで受け取る
		std::vector<Spear> spears_;          // 今ある槍
		float clock_ = 0.0f;                 // 始めてからの秒数
		float nextShot_ = 0.0f;              // 次に撃つ時刻
		int32_t fired_ = 0;                  // 撃った本数
		int32_t shotCount_ = 0;              // 撃った回数。一斉射撃でどちらの組を撃つかに使う
		int32_t count_ = 0;                  // 全部の本数
		float tileSize_ = 1.0f;              // 1マスの大きさ
		bool isActive_ = false;              // 槍が残っているか
		int32_t reflectedDamageThisTick_ = 0;// このフレームでボスに当たったダメージ

		//Unity版と同じ当たりの大きさ
		float orbitHeight_ = 1.1f;           // 回っている槍のプレイヤーの足元からの高さ
		float aimHeight_ = 0.65f;            // 回っている槍が向くプレイヤーの足元からの高さ
		float hitExtend_ = 1.1f;             // 槍の長さぶん当たりの線をのばす量
		float hitPadding_ = 0.24f;           // 当たりの箱を大きくする量
		float guardReach_ = 1.25f;           // 跳ね返す箱の真ん中がプレイヤーの前にどれだけ出ているか
		float guardHeight_ = 0.8f;           // 跳ね返す箱の真ん中の高さ
		RyoEngine::Vector3 guardHalf_ = { 0.9f, 0.85f, 1.05f }; // 跳ね返す箱の半分の大きさ。横、上下、前後
		float guardFacing_ = 0.1f;           // 正面から来る槍だけ跳ね返す。向きの内積がこれ以下なら正面から来ている
	};
}
