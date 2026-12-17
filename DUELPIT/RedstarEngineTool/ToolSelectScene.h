#pragma once

class ToolSelectScene : public Scene
{
public:
	ToolSelectScene();
	bool Load() override;
	void Unload() override;
	void Start() override;
	void Update() override;
	void Draw() override;
};