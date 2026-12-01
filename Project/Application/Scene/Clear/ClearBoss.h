#pragma once
#include <RyoEngine.h>
#include <array>
#include <memory>
#include <random>

namespace App
{
	//クリアで仰向けに倒れて目を回しているボスで、かっ飛ばされるとパーツごとにバラバラに回りながらお城へ飛んでいく
	class ClearBoss
	{
	public:
		ClearBoss() = default;
		~ClearBoss() = default;

		//モデルを持つのでコピーを禁止する
		ClearBoss(const ClearBoss&) = delete;
		ClearBoss& operator=(const ClearBoss&) = delete;
		ClearBoss(ClearBoss&&) = delete;
		ClearBoss& operator=(ClearBoss&&) = delete;

		void Initialize(); //6つのパーツを読みこんで仰向けに寝かせる
		//倒れてふらふらか、お城へ飛んでいくのを1フレーム進めて、progressは飛び始めの0から着く1まで
		void Update(float deltaTime, float progress);
		void Draw();

		//impactからtargetへパーツをバラバラにかっ飛ばす
		void Launch(const RyoEngine::Vector3& impact, const RyoEngine::Vector3& target);
		bool IsLaunched() const { return isLaunched_; }
		//お城にぶつかって消す
		void Hide() { isHidden_ = true; }
		//飛んでいるパーツのまとまりのまん中のワールドの位置
		const RyoEngine::Vector3& GetFlightCenter() const { return flightCenter_; }

	private:
		static constexpr size_t kPartCount = 6;

		//1つのパーツ
		struct Part
		{
			//モデルと親子のつながりを持つのでコピーを禁止する
			Part() = default;
			~Part() = default;
			Part(const Part&) = delete;
			Part& operator=(const Part&) = delete;
			Part(Part&&) = delete;
			Part& operator=(Part&&) = delete;

			RyoEngine::WorldTransform holder; //パーツのまん中にあって回す親
			std::unique_ptr<RyoEngine::Model> model;
			RyoEngine::Vector3 center{}; //モデルの中のまん中
			RyoEngine::Vector3 offset{}; //飛び始めにまとまりのまん中から離れている長さ
			RyoEngine::Vector3 spread{}; //着くまでに離れていく向き
			RyoEngine::Vector3 rotate{}; //飛んでいるときの度の回転
			RyoEngine::Vector3 spin{}; //1秒に回る度
		};

		void UpdateDizzy(); //目を回して頭がふらふら、体はすうすう
		void UpdateFlight(float deltaTime, float progress); //山なりにお城へ飛ばして、パーツを離しながら回す

		RyoEngine::WorldTransform root_; //倒れているボスの足元で仰向けの向き
		std::array<Part, kPartCount> parts_;
		RyoEngine::Vector3 rootRotate_{}; //仰向けの度の回転
		RyoEngine::Vector3 launchPoint_{}; //かっ飛ばされた所
		RyoEngine::Vector3 target_{}; //飛んでいく先
		RyoEngine::Vector3 flightCenter_{}; //飛んでいるパーツのまとまりのまん中
		std::mt19937 random_{ 5u };
		float timer_ = 0.0f;
		bool isLaunched_ = false;
		bool isHidden_ = false;
	};
}
