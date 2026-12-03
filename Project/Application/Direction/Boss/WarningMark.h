#pragma once
#include <RyoEngine.h>
#include <memory>
#include <vector>

namespace App
{
	//ボスの攻撃の警告のマスに、床に寝かせた板でビックリマークを1マスずつ重ねる
	//槍のように床のマスがない警告は、カメラの方を向いた板を浮かべる
	//直前の警告のときは点滅させる
	class WarningMark
	{
	public:
		WarningMark() = default;
		~WarningMark() = default;

		//モデルを持つのでコピーとムーブを禁止する
		WarningMark(const WarningMark&) = delete;
		WarningMark& operator=(const WarningMark&) = delete;
		WarningMark(WarningMark&&) = delete;
		WarningMark& operator=(WarningMark&&) = delete;

		//調整する値をParamEditorに登録する
		void RegisterParams();
		//このフレームのマークを空にして、点滅の時間を進める
		void Begin(float deltaTime);
		//centersのマスそれぞれに、床に寝かせたマークを重ねる。tileSizeは1マスの大きさ
		void Add(const std::vector<RyoEngine::Vector3>& centers, const RyoEngine::Vector2& tileSize, bool isFinal);
		//positionの上に、カメラの方を向いたマークを浮かべる
		void AddAt(const RyoEngine::Vector3& position, bool isFinal);
		void Draw();

	private:
		//マークを1枚使えるようにして返す
		RyoEngine::Model& Next();
		//直前の警告で、今は消えている時間か
		bool IsBlinkHidden(bool isFinal) const;

		std::vector<std::unique_ptr<RyoEngine::Model>> marks_; //マークの板
		size_t count_ = 0;      //このフレームで使った板の数
		float elapsed_ = 0.0f;  //点滅に使う秒数

		// ParamEditorで調整する値
		float floorHeight_ = 0.08f;   //床のマークを床からどれだけ上に置くか。警告の板より少し上
		float floorSizeRate_ = 0.8f;  //床のマークの1マスに対する大きさ
		float floorYawDeg_ = 0.0f;    //床のマークの向きの度数。マークが逆さに見えるときに回す
		float height_ = 2.5f;         //槍の上に浮かべるマークの高さ
		float size_ = 1.2f;           //槍の上に浮かべるマークの1辺の長さ
		float blinkSpeed_ = 5.0f;     //直前の警告のときに1秒に何回点滅するか
		RyoEngine::Vector4 color_ = { 1.0f, 1.0f, 1.0f, 1.0f }; //マークにかける色
	};
}
