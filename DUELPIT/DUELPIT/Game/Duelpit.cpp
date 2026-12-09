#include "Duelpit.h"
#include "Resource/Asset/Shader/ShaderRegistry.h"

void Duelpit::LoadShaders()
{
    ShaderRegistry::LoadShader(L"DUELPIT/Assets/Shaders/PBR.shader");
    ShaderRegistry::LoadShader(L"DUELPIT/Assets/Shaders/ScreenSpaceOverlay.shader");
    ShaderRegistry::LoadShader(L"DUELPIT/Assets/Shaders/ProceduralSky.shader");
}

void Duelpit::Initialize()
{
	AIRuleRegistry::CreateSingleton();
	InputManager::RegisterInputBind("Assets/Json/Input/InputBind.json");
}

void Duelpit::AddScenesAndStartupScene(SceneManager* sceneManager)
{
	sceneManager->AddScene("Title", std::make_unique<TitleScene>());

	sceneManager->AddScene("Main", std::make_unique<MainScene>());

	sceneManager->ChangeScene("Title");
}

void Duelpit::Shutdown()
{
	AIRuleRegistry::DestroySingleton();
}
