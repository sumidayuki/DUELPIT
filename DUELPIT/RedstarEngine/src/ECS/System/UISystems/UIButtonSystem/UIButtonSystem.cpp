
#include "ECS/System/UISystems/UIButtonSystem/UIButtonSystem.h"

void UIButtonSystem::Update(World& world)
{
	// イベントシステムの状態を取得
	EventSystem* eventState = nullptr;

	View<EventSystem> evtView(world);

	for (auto [entity, evt] : evtView)
	{
		eventState = &evt;
		break;
	}

	if (!eventState)
	{
		return;
	}

	View<Button, UIGraphic> btnView(world);

	for (auto [entity, button, graphic] : btnView)
	{
		// クリックフラグのリセット
		button.wasClicked = false;

		// 無効なUIは操作できない
		if (!graphic.isEnabled)
		{
			button.state = UIButtonState::Disabled;
			graphic.color = button.disabledColor;
			continue;
		}

		UIButtonState nextState = UIButtonState::Normal;

		if (button.state == UIButtonState::Disabled)
		{
			// Disabled状態から復帰した場合は通常状態へ戻す
			nextState = UIButtonState::Normal;
		}

		if (button.state == UIButtonState::Disabled)
		{
			nextState = UIButtonState::Disabled;
		}
		else if (eventState->currentPressed == entity)
		{
			nextState = UIButtonState::Pressed;
		}
		else if (eventState->currentHovered == entity)
		{
			nextState = UIButtonState::Hovered;
		}
		else if (eventState->currentSelected == entity)
		{
			nextState = UIButtonState::Selected;
		}

		// イベントシステムからの通知でクリックを判定
		if (button.state != UIButtonState::Disabled)
		{
			if (eventState->clickedEntity == entity || eventState->submittedEntity == entity)
			{
				button.wasClicked = true;
			}
		}

		button.state = nextState;

		// 色の更新
		switch (nextState)
		{
		case UIButtonState::Normal:
			graphic.color = button.normalColor;
			break;

		case UIButtonState::Hovered:
			graphic.color = button.hoveredColor;
			break;

		case UIButtonState::Pressed:
			graphic.color = button.pressedColor;
			break;

		case UIButtonState::Selected:
			graphic.color = button.selectedColor;
			break;

		case UIButtonState::Disabled:
			graphic.color = button.disabledColor;
			break;
		}

		// クリック処理
		if (button.wasClicked && button.onClick)
		{
			button.onClick();
		}
	}
}

