#pragma once
#include <RyoEngine.h>

//ボスの攻撃の警告を床に描く値
//となり合う警告のマスはひとつの範囲にまとめて、範囲のふちだけに線を引き、中はうすく光って脈打つ
namespace App::WarningConfig
{
	inline constexpr const char* kShader = "WarningArea"; //警告の範囲を描くシェーダー
	inline constexpr float kNeighborTolerance = 0.2f; //1マスの大きさに掛けて、となりのマスとみなすずれ
	inline constexpr RyoEngine::Vector4 kColor = { 1.0f, 0.12f, 0.1f, 1.0f }; //どの攻撃の警告もこの赤
	inline constexpr RyoEngine::Vector4 kLockedColor = { 0.7f, 0.0f, 0.04f, 1.0f }; //スタンプの落ちる所が決まったあとの濃い赤
	inline constexpr float kRippleRampTime = 1.0f; //攻撃の予告の残りがこの秒数より短くなると、範囲の波紋がだんだん速くなる
}
