#include "ECS/System/InputSystem/InputSystem.h"
#include "ECS/Component/Input/MoveInput.h"
#include "Input/InputCodeMap.h"

#define KEYCODE_IN_MOUSE(keyCode) (keyCode == KeyCode::Mouse0 || keyCode == KeyCode::Mouse1 || keyCode == KeyCode::Mouse2 || keyCode == KeyCode::Mouse3 || keyCode == KeyCode::Mouse4)
#define MOVE_INPUT_KEY(inputKey) ("MoveForward" == inputKey || "MoveBackward" == inputKey || "MoveLeft" == inputKey || "MoveRight" == inputKey)

void InputSystem::Update(World& world)
{
	View<Input, MoveInput> view(world);

	for (auto [entity, input, moveInput] : view)
	{
		InputDeviceType currentInputDeviceType = InputManager::GetCurrentInputDeviceType();

		const InputBind& inputBind = InputManager::GetInputBind(input.inputBindPath);

		// Releasedは1フレームのみ
		moveInput.releasedKey = "";

		switch (currentInputDeviceType)
		{
		case InputDeviceType::Keyboard_Mouse:
		{
			for (const auto& [inputKey, keyCode] : inputBind.GetKeyBindMap())
			{
				if (MOVE_INPUT_KEY(inputKey))
				{
					if(inputKey == "MoveForward") input.move[0] = Keyboard::GetKeyState(keyCode).IsPressed();
					if(inputKey == "MoveBackward") input.move[1] = Keyboard::GetKeyState(keyCode).IsPressed();
					if(inputKey == "MoveLeft") input.move[2] = Keyboard::GetKeyState(keyCode).IsPressed();
					if(inputKey == "MoveRight") input.move[3] = Keyboard::GetKeyState(keyCode).IsPressed();

					continue;
				}

				if (KEYCODE_IN_MOUSE(keyCode))
				{
					if (Mouse::GetButtonState(KeyCodeToMouseButton.at(keyCode)).WasPressedThisFrame())
					{
						moveInput.inputKey = inputKey;
						moveInput.timer = 0.0f;
					}

					if(Mouse::GetButtonState(KeyCodeToMouseButton.at(keyCode)).WasReleasedThisFrame())
					{
						moveInput.releasedKey = inputKey;
					}

					continue;
				}

				if (Keyboard::GetKeyState(keyCode).WasPressedThisFrame())
				{
					moveInput.inputKey = inputKey;
					moveInput.timer = 0.0f;
				}

				if (Keyboard::GetKeyState(keyCode).WasReleasedThisFrame())
				{
					moveInput.releasedKey = inputKey;
				}
			}

			break;
		}

		case InputDeviceType::Gamepad:
		{
			auto* gamepad = InputManager::GetGamepad(0);

			for (const auto& [inputKey, button] : inputBind.GetButtonMap())
			{
				if (MOVE_INPUT_KEY(inputKey))
				{
					if (inputKey == "MoveForward") input.move[0] = gamepad->LeftStick().Down().IsPressed();
					if (inputKey == "MoveBackward") input.move[1] = gamepad->LeftStick().Up().IsPressed();
					if (inputKey == "MoveLeft") input.move[2] = gamepad->LeftStick().Left().IsPressed();
					if (inputKey == "MoveRight") input.move[3] = gamepad->LeftStick().Right().IsPressed();
					continue;
				}

				if (gamepad->GetButton(button).WasPressedThisFrame())
				{
					moveInput.inputKey = inputKey;
					moveInput.timer = 0.0f;
				}

				if (gamepad->GetButton(button).WasReleasedThisFrame())
				{
					moveInput.releasedKey = inputKey;
				}
			}

			break;
		}

		default:
			break;
		}

		// 移動入力
		float vertical = 0.0f;

		if (input.move[0] && !input.move[1])
		{
			vertical = 1.0f;
		}
		else if (!input.move[0] && input.move[1])
		{
			vertical = -1.0f;
		}

		float horizontal = 0.0f;

		if (input.move[3] && !input.move[2])
		{
			horizontal = 1.0f;
		}
		else if (!input.move[3] && input.move[2])
		{
			horizontal = -1.0f;
		}

		input.direction = Vector2(horizontal, vertical);

		input.vartical = vertical;

		input.horizontal = horizontal;

		// 入力バッファ
		if (moveInput.inputKey != "")
		{
			moveInput.timer += Time::GetDeltaTime();

			if (moveInput.timer > 0.2f)
			{
				moveInput.inputKey = "";
				moveInput.timer = 0.0f;
			}
		}
	}
}