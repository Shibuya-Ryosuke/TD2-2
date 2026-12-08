#pragma once
#include <RyoEngine.h>
#include <cstdint>
#include <memory>
#include <vector>

namespace App
{
	//プレイヤーが歩くと、決まった距離ごとに左右の足もとから小さなほこりを立てる
	class FootDust
	{
	public:
		FootDust() = default;
		~FootDust() = default;

		//モデルを持つのでコピーとムーブを禁止する
		FootDust(const FootDust&) = delete;
		FootDust& operator=(const FootDust&) = delete;
		FootDust(FootDust&&) = delete;
		FootDust& operator=(FootDust&&) = delete;

		void Initialize(); //ほこりの板を作る
		//足もとfeetと、床の上を歩けているかisWalkingから、歩いた距離をためてほこりを立て、出ているほこりを動かす
		void Update(const RyoEngine::Vector3& feet, bool isWalking, float deltaTime);
		void Draw();

	private:
		//ほこりの1つ
		struct Puff
		{
			RyoEngine::Vector3 position{}; //まん中のワールドの位置
			RyoEngine::Vector3 drift{}; //1秒に流れる量
			float age = 0.0f; //立ってからの秒数
			bool isAlive = false; //出ているか
		};

		//positionに、awayの向きへ流れるほこりを1つ立てる
		void Spawn(const RyoEngine::Vector3& position, const RyoEngine::Vector3& away);
		void PlacePuff(size_t index); //ほこりの板を置く

		std::vector<Puff> puffs_; //ほこり
		std::vector<std::unique_ptr<RyoEngine::Model>> models_; //ほこりごとの板
		RyoEngine::Vector3 lastFeet_{}; //前のフレームの足もと
		float walked_ = 0.0f; //前のほこりから歩いた距離
		bool hasLastFeet_ = false; //前のフレームの足もとを覚えているか
		bool isRightFoot_ = false; //次のほこりを右足から立てるか
		size_t next_ = 0; //次に使うほこり
	};
}
