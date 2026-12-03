#pragma once

//飛ばせる演出の間に出す「Aボタンでスキップ」の値
namespace App::SkipGuideConfig
{
	inline constexpr const char* kTexture = "Resources/ApplicationResources/UI/Skip/skipguide.png"; //画面と同じ大きさで、左上に案内がある絵
	inline constexpr float kDelay = 0.5f; //演出が始まってから出始めるまでの秒数
	inline constexpr float kFadeInTime = 0.4f; //ふわっと出る秒数
	inline constexpr float kFadeOutTime = 0.2f; //消える秒数
	inline constexpr float kBlinkSpeed = 2.4f; //ゆっくり明滅する速さ
	inline constexpr float kBlinkMin = 0.55f; //明滅でいちばんうすいときの濃さ
}
