#pragma once

class SceneManager;

class IGame
{
public:
	virtual void LoadShaders() {}
	virtual void Initialize() = 0;
	virtual void AddScenesAndStartupScene(SceneManager* sceneManager) = 0;
	virtual void Shutdown() = 0;
};
