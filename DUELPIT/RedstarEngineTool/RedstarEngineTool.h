#pragma once

class RedstarEngineTool final : public IGame
{
public:
	void LoadShaders() override;
	void Initialize() override;
	void AddScenesAndStartupScene(SceneManager* sceneManager) override;
	void Shutdown() override;
};