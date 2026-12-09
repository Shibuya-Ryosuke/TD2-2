#pragma once
#include <RyoEngine.h>

namespace App
{
	//影を落とす範囲を、シーンで見ている所のまわりだけにしぼって影を細かくする
	//範囲が狭いほど影はなめらかになるが、範囲の外には影が出なくなる
	class ShadowArea
	{
	public:
		//範囲の広さをParamEditorのgroupに出す。halfSizeは最初の範囲の1辺の半分
		void Initialize(const char* group, float halfSize);
		//centerを中心にした範囲に影を落とす。毎フレーム呼ぶ
		void Apply(const RyoEngine::Vector3& center);
		//カメラの正面の向きが高さgroundYの面に当たる所を中心にした範囲に影を落とす。毎フレーム呼ぶ
		void ApplyFromCamera(const RyoEngine::Camera& camera, float groundY);
		//シーンを出るときに、エンジンの最初の設定に戻す
		static void Restore();

	private:
		//ParamEditorでずらす値
		float halfSize_ = 15.0f; //影を落とす範囲の1辺の半分
		RyoEngine::Vector3 centerOffset_{}; //範囲の中心をずらす量
		float fallbackDistance_ = 20.0f; //カメラの向きが面に当たらないときに、カメラの前のどこを中心にするか
	};
}
