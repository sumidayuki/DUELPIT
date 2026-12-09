#include "Resource/Asset/UI/UIManager.h"

void UIManager::AddCanvas(Entity entity, uint64_t canvasID)
{
	m_canvasEntities[canvasID] = entity;
}

Entity UIManager::GetCanvas(uint64_t canvasID)
{
	auto it = m_canvasEntities.find(canvasID);
	if (it != m_canvasEntities.end())
	{
		return it->second;
	}
	return INVALID_ENTITY;
}

void UIManager::AddUIObject(Entity entity, uint64_t canvasID, uint64_t objectID)
{
	m_uiObjects[canvasID][objectID] = entity;
}

Entity UIManager::GetUIObject(uint64_t canvasID, uint64_t objectID)
{
	auto canvasIt = m_uiObjects.find(canvasID);
	if (canvasIt != m_uiObjects.end())
	{
		auto objectIt = canvasIt->second.find(objectID);
		if (objectIt != canvasIt->second.end())
		{
			
			return objectIt->second;
		}
	}
	return INVALID_ENTITY;
}

void UIManager::ShowCanvas(World& world, uint64_t canvasID)
{
	Entity canvas = GetCanvas(canvasID);

	if (canvas == INVALID_ENTITY)
	{
		return;
	}

	UIAPI::SetEnableCanvas(world, canvas, true);
}

void UIManager::HideCanvas(World& world, uint64_t canvasID)
{
	Entity canvas = GetCanvas(canvasID);

	if (canvas == INVALID_ENTITY)
	{
		return;
	}

	UIAPI::SetEnableCanvas(world, canvas, false);
}

bool UIManager::OpenCanvas(World& world, uint64_t canvasID)
{
	Entity canvas = GetCanvas(canvasID);

	if (canvas == INVALID_ENTITY)
	{
		return false;
	}

	Canvas* canvasData = world.GetComponent<Canvas>(canvas);

	if (!canvasData)
	{
		return false;
	}

	UIAPI::SetEnableCanvas(world, canvas, true);

	if (canvasData->canvasMode == UICanvasMode::HUD)
	{
		ShowCanvas(world, canvasID);
		return true;
	}

	if (IsCanvasOpen(canvas))
	{
		return false;
	}

	// このCanvasをスタックに追加する
	m_canvasStack.push_back(canvas);

	// Canvasに設定されているfirstSelectedを選択する
	Entity firstSelected = GetUIObject(HashString(canvas.name.c_str()), canvasData->firstSelected);
	if (firstSelected != INVALID_ENTITY && InputManager::GetCurrentInputDeviceType() == InputDeviceType::Gamepad)
	{
		// コントローラー操作時はfirstSelectedを選択する
		UIEventSystem::SetSelected(firstSelected);
	}

	if (canvasData->pauseGame)
	{
		SceneManager::GetCurrentScene()->SetGameMode(GameMode::UI);
	}

	return true;
}

bool UIManager::CloseCanvas(World& world)
{
	if (m_canvasStack.empty())
	{
		return false;
	}

	// スタックの一番上のCanvasを閉じる
	Entity canvas = m_canvasStack.back();
	m_canvasStack.pop_back();
	UIAPI::SetEnableCanvas(world, canvas, false);

	// 下にCanvasが残っているか
	if (!m_canvasStack.empty())
	{
		// 前のCanvasのfirstSelectedを選択する
		Entity previousCanvas = m_canvasStack.back();
		
		Canvas* canvasData = world.GetComponent<Canvas>(previousCanvas);
		if (canvasData)
		{
			// 前のCanvasのfirstSelectedを取得
			Entity firstSelected = GetUIObject(HashString(previousCanvas.name.c_str()), canvasData->firstSelected);
			if (firstSelected != INVALID_ENTITY && InputManager::GetCurrentInputDeviceType() == InputDeviceType::Gamepad)
			{
				UIEventSystem::SetSelected(firstSelected);
			}
		}
	}
	else
	{
		// UI操作対象がなくなった
		UIEventSystem::SetSelected(INVALID_ENTITY);
		SceneManager::GetCurrentScene()->SetGameMode(GameMode::Game);
	}

	return true;
}

void UIManager::CloseAllCanvas(World& world)
{
	while (!m_canvasStack.empty())
	{
		CloseCanvas(world);
	}
}

Entity UIManager::GetCurrentCanvas() const
{
	if (m_canvasStack.empty())
	{
		return INVALID_ENTITY;
	}

	return m_canvasStack.back();
}

bool UIManager::HasOpenCanvas() const
{
	return !m_canvasStack.empty();
}

bool UIManager::IsCanvasOpen(Entity canvas) const
{
	for (const Entity& entity : m_canvasStack)
	{
		if (entity == canvas)
		{
			return true;
		}
	}

	return false;
}