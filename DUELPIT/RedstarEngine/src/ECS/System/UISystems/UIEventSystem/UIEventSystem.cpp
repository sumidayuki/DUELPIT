
#include "Application.h"
#include "Input/InputDeviceType/InputDeviceType.h"

EventSystem* UIEventSystem::m_eventSystem = nullptr;

void UIEventSystem::SetSelected(Entity entity)
{
	if (!m_eventSystem)
	{
		return;
	}

	m_eventSystem->currentSelected = entity;
}

Entity UIEventSystem::GetSelected() const
{
	if (!m_eventSystem)
	{
		return INVALID_ENTITY;
	}

	return m_eventSystem->currentSelected;
}

void UIEventSystem::RaycastPointer(World& world)
{
	Vector2Int mousePos = Mouse::GetPosition();

	float mx = (float)mousePos.x;
	float my = (float)mousePos.y;

	// ウィンドウを取得
	Windows::NativeWindow* win = Application::GetGameWindow();

	if (!win)
	{
		m_eventSystem->currentHovered = INVALID_ENTITY;
		m_eventSystem->currentPressed = INVALID_ENTITY;
		return;
	}

	// クライアントサイズ
	Vector2Int clientSize = win->GetClientSize();

	if (clientSize.x > 0 && clientSize.y > 0)
	{
		// クライアント座標をゲーム画面の座標に変換
		mx = mx * (float)Screen::GetWidth() / (float)clientSize.x;
		my = my * (float)Screen::GetHeight() / (float)clientSize.y;
	}

	// ヒット判定
	HitRecord bestHit;

	UIManager* uiManager = UIManager::GetInstance();

	if (uiManager && uiManager->HasOpenCanvas())
	{
		// 最前面のCanvasを入力対象にする
		Entity canvasEntity = uiManager->GetCanvasStack().back();
		Canvas* canvas = world.GetComponent<Canvas>(canvasEntity);

		if (canvas && canvas->renderMode == RenderMode::ScreenSpaceOverlay && canvas->canvasMode != UICanvasMode::HUD)
		{
			RaycastChildren(world, canvasEntity, canvas->sortingOrder, mx, my, bestHit);
		}
	}

	// ホバー中のUI
	m_eventSystem->currentHovered = bestHit.entity;

	// マウスの押下状態
	bool mouseDown = Mouse::GetButtonState(MouseButton::Left).IsPressed();
	bool mousePressed = Mouse::GetButtonState(MouseButton::Left).WasPressedThisFrame();
	bool mouseReleased = Mouse::GetButtonState(MouseButton::Left).WasReleasedThisFrame();

	// 押した瞬間のUIを記録
	if (mousePressed)
	{
		m_eventSystem->currentPressed = bestHit.entity;
	}

	// 押下中は最初に押したUIを保持する
	if (m_eventSystem->currentPressed != INVALID_ENTITY && !world.IsAlive(m_eventSystem->currentPressed))
	{
		m_eventSystem->currentPressed = INVALID_ENTITY;
	}

	// マウスを離したとき、押したUIと同じUI上ならクリック成立
	if (mouseReleased)
	{
		if (m_eventSystem->currentPressed != INVALID_ENTITY && m_eventSystem->currentPressed == bestHit.entity)
		{
			m_eventSystem->clickedEntity = m_eventSystem->currentPressed;
		}

		m_eventSystem->currentPressed = INVALID_ENTITY;
	}
	else if (!mouseDown && !mousePressed)
	{
		m_eventSystem->currentPressed = INVALID_ENTITY;
	}
}

void UIEventSystem::ProcessControllerNavigation(World& world)
{
	const Gamepad* gamepad = InputManager::GetGamepad(0);

	if (!gamepad)
	{
		return;
	}

	UIManager* uiManager = UIManager::GetInstance();

	if (!uiManager || !uiManager->HasOpenCanvas())
	{
		m_eventSystem->currentSelected = INVALID_ENTITY;
		return;
	}

	Entity current = m_eventSystem->currentSelected;

	if (current == INVALID_ENTITY)
	{
		return;
	}

	if (!world.IsAlive(current))
	{
		m_eventSystem->currentSelected = INVALID_ENTITY;
		return;
	}

	// 最前面のCanvasを操作対象にする
	Entity canvasEntity = uiManager->GetCanvasStack().back();
	Canvas* canvas = world.GetComponent<Canvas>(canvasEntity);

	if (!canvas || canvas->canvasMode == UICanvasMode::HUD)
	{
		m_eventSystem->currentSelected = INVALID_ENTITY;
		return;
	}

	Button* button = world.GetComponent<Button>(current);

	if (!button || button->state == UIButtonState::Disabled)
	{
		return;
	}

	UINavigation* navigation = world.GetComponent<UINavigation>(current);

	if (!navigation)
	{
		return;
	}

	uint64_t canvasID = HashString(canvasEntity.name.c_str());

	// 上
	if (gamepad->LeftStick().Up().WasPressedThisFrame())
	{
		MoveSelection(world, uiManager->GetUIObject(canvasID, navigation->up));
		return;
	}

	// 下
	if (gamepad->LeftStick().Down().WasPressedThisFrame())
	{
		MoveSelection(world, uiManager->GetUIObject(canvasID, navigation->down));
		return;
	}

	// 左
	if (gamepad->LeftStick().Left().WasPressedThisFrame())
	{
		MoveSelection(world, uiManager->GetUIObject(canvasID, navigation->left));
		return;
	}

	// 右
	if (gamepad->LeftStick().Right().WasPressedThisFrame())
	{
		MoveSelection(world, uiManager->GetUIObject(canvasID, navigation->right));
		return;
	}
}

void UIEventSystem::RaycastChildren(World& world, Entity parent, int sortingOrder, float mx, float my, HitRecord& bestHit)
{
	Transform* parentTransform = world.GetComponent<Transform>(parent);

	if (!parentTransform)
	{
		return;
	}

	int childCount = TransformAPI::GetChildCount(parentTransform);

	for (int i = 0; i < childCount; ++i)
	{
		Transform* childTransform = TransformAPI::GetChild(parentTransform, i);

		if (!childTransform)
		{
			continue;
		}

		Entity childEntity = childTransform->entity;

		if (!world.IsAlive(childEntity))
		{
			continue;
		}

		RectTransform* rect = world.GetComponent<RectTransform>(childEntity);
		UIGraphic* graphic = world.GetComponent<UIGraphic>(childEntity);

		if (rect && graphic && graphic->isEnabled && graphic->raycastTarget)
		{
			if (mx >= rect->rectMin.x && mx <= rect->rectMax.x &&
				my >= rect->rectMin.y && my <= rect->rectMax.y)
			{
				if (graphic->depth > bestHit.depth ||
					(graphic->depth == bestHit.depth &&
						sortingOrder > bestHit.sortingOrder))
				{
					bestHit.entity = childEntity;
					bestHit.sortingOrder = sortingOrder;
					bestHit.depth = graphic->depth;
				}
			}
		}

		// 子供も再帰的に調べる
		RaycastChildren(world, childEntity, sortingOrder, mx, my, bestHit);
	}
}

void UIEventSystem::MoveSelection(World& world, Entity target)
{
	if (target == INVALID_ENTITY || !world.IsAlive(target))
	{
		return;
	}

	UINavigation* navigation = world.GetComponent<UINavigation>(target);
	Button* button = world.GetComponent<Button>(target);

	if (!navigation || !button || button->state == UIButtonState::Disabled)
	{
		return;
	}

	m_eventSystem->currentSelected = target;
}

void UIEventSystem::Start(World& world)
{
	m_eventSystem = nullptr;
	m_previousInputDeviceType = InputDeviceType::Keyboard_Mouse;

	View<EventSystem> view(world);

	for (auto [entity, eventSystem] : view)
	{
		if (!m_eventSystem)
		{
			m_eventSystem = &eventSystem;
		}
		else
		{
			// EventSystemは1個だけ
			world.DestroyEntity(entity);
		}
	}

	// イベントシステムの作成
	if (!m_eventSystem)
	{
		Entity entity = world.CreateEntity("EventSystem", Layers::UI);
		world.AddComponent<EventSystem>(entity, EventSystem{});
		m_eventSystem = world.GetComponent<EventSystem>(entity);
	}
}

void UIEventSystem::Update(World& world)
{
	if (!m_eventSystem)
	{
		return;
	}

	// イベントは毎フレームリセットする
	m_eventSystem->clickedEntity = INVALID_ENTITY;
	m_eventSystem->submittedEntity = INVALID_ENTITY;

	if (SceneManager::GetCurrentScene()->GetGameMode() == GameMode::Game)
	{
		m_eventSystem->currentHovered = INVALID_ENTITY;
		m_eventSystem->currentPressed = INVALID_ENTITY;
		m_eventSystem->currentSelected = INVALID_ENTITY;
		return;
	}

	UIManager* uiManager = UIManager::GetInstance();

	if (!uiManager || !uiManager->HasOpenCanvas())
	{
		m_eventSystem->currentHovered = INVALID_ENTITY;
		m_eventSystem->currentPressed = INVALID_ENTITY;
		m_eventSystem->currentSelected = INVALID_ENTITY;
		return;
	}

	// 最前面のCanvasを確認する
	Entity canvasEntity = uiManager->GetCanvasStack().back();
	Canvas* canvas = world.GetComponent<Canvas>(canvasEntity);

	if (!canvas)
	{
		m_eventSystem->currentHovered = INVALID_ENTITY;
		m_eventSystem->currentPressed = INVALID_ENTITY;
		m_eventSystem->currentSelected = INVALID_ENTITY;
		return;
	}

	InputDeviceType currentDevice = InputManager::GetCurrentInputDeviceType();

	// デバイスが切り替わった瞬間
	if (currentDevice != m_previousInputDeviceType)
	{
		if (currentDevice == InputDeviceType::Keyboard_Mouse)
		{
			// マウス操作になったら選択を解除
			SetSelected(INVALID_ENTITY);
		}
		else if (currentDevice == InputDeviceType::Gamepad)
		{
			// コントローラー操作になったらfirstSelectedを選択
			Entity firstSelected = INVALID_ENTITY;

			if (!canvas->firstSelected)
			{
				firstSelected = uiManager->GetUIObject(HashString(canvasEntity.name.c_str()), canvas->firstSelected);
			}

			if (firstSelected != INVALID_ENTITY && world.IsAlive(firstSelected))
			{
				SetSelected(firstSelected);
			}
			else
			{
				SetSelected(INVALID_ENTITY);
			}
		}

		m_previousInputDeviceType = currentDevice;
	}

	switch (currentDevice)
	{
	case InputDeviceType::Keyboard_Mouse:
		RaycastPointer(world);
		break;

	case InputDeviceType::Gamepad:
	{
		ProcessControllerNavigation(world);

		const Gamepad* gamepad = InputManager::GetGamepad(0);

		// 決定入力されたUIを通知
		if (gamepad && gamepad->A().WasPressedThisFrame())
		{
			Entity selected = m_eventSystem->currentSelected;

			if (selected != INVALID_ENTITY && world.IsAlive(selected))
			{
				Button* button = world.GetComponent<Button>(selected);

				if (button && button->state != UIButtonState::Disabled)
				{
					m_eventSystem->submittedEntity = selected;
				}
			}
		}

		break;
	}

	default:
		break;
	}
}

