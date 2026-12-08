#include "Application.h"
#include "Scene/SceneSetup.h"
#include "Direction/Player/PlayerParticles.h"
#include "Object/Boss/Phase/BossPhaseTable.h"
#include "Scene/Game/TimeLimitTable.h"
#include "Scene/Clear/RankingTable.h"

using namespace RyoEngine;

namespace App
{
	void Application::Initialize()
	{
		//ImGuiで調整した値の保存先を設定して読み込む
		const std::string jsonFolder = "Resources/ApplicationResources/Json/";
		ParamEditor::SetFolderPath(jsonFolder);
		LightManager::SetFolderPath(jsonFolder);
		ParticleManager::SetFolderPath(jsonFolder);
		BossPhaseTable::SetFolderPath(jsonFolder);
		
		
		
		
		TimeLimitTable::SetFolderPath(jsonFolder);
		RankingTable::SetFolderPath(jsonFolder);
		ParamEditor::Load();
		LightManager::Load();
		ParticleManager::Load();
		PlayerParticles::Initialize();
		BossPhaseTable::Load();
		TimeLimitTable::Load();
		RankingTable::Load();

		//シーンを登録して起動時のシーンを決める
		SetupScenes();

		//ブルームとトーンマッピングを最初からオンにする
		PostProcess::SetBloomEnabled(true);
		PostProcess::SetACESEnabled(true);

		// デバッグカメラ初期オフ
		CameraManager::GetDebugCamera().SetAvailable(false);
	}

	void Application::Finalize()
	{
	}
}
