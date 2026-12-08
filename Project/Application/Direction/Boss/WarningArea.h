#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>

namespace App
{
	//ボスの攻撃の警告のマスを、となり合うマスとひとつの範囲にまとめて床に描く
	//範囲のふちだけに線を引き、中はうすく光って脈打ち、突進の道には進む向きへ流れるしましまを出す
	//突進のほかの範囲には、まん中から外へ広がる波紋を流し、打つ直前ほど速くする
	class WarningArea
	{
	public:
		WarningArea() = default;
		~WarningArea() = default;

		//モデルを持つのでコピーとムーブを禁止する
		WarningArea(const WarningArea&) = delete;
		WarningArea& operator=(const WarningArea&) = delete;
		WarningArea(WarningArea&&) = delete;
		WarningArea& operator=(WarningArea&&) = delete;

		void Begin(); //このフレームの警告を空にする
		//centersのマスをひとつの範囲として、床からheightだけ上に色colorで出す。flowが0でなければその向きへ流れるしましまを出し、isLockedなら場所が決まったので濃く速く脈打つ
		//flowが0なら範囲のまん中から波紋を流し、urgencyが0から1へ上がるほど波紋を速くする
		void Add(const std::vector<RyoEngine::Vector3>& centers, const RyoEngine::Vector2& tileSize, float height, const RyoEngine::Vector4& color, const RyoEngine::Vector3& flow, bool isLocked = false, float urgency = 0.0f);
		void Draw();

	private:
		//板を1枚使えるようにして返す
		RyoEngine::Model& Next();

		std::vector<std::unique_ptr<RyoEngine::Model>> plates_; //警告の板
		size_t count_ = 0; //このフレームで使った板の数
		uint32_t shader_ = 0; //警告のシェーダー
	};
}
