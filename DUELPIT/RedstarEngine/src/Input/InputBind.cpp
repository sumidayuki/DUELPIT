#include "Input/InputBind.h"
#include "Resource/AssetImporter/JSON/JSONImporter.h"
#include "Input/InputCodeMap.h"

InputBind::InputBind(const std::string& path)
{
	JSONImporter importer;
	Json json = importer.Import(UTF8toUTF16LE::Convert(path));

	const Json& inputBind = json.value("InputBind", Json::array());

	for (auto& bind : inputBind)
	{
		const std::string& inputKey = bind.value("InputKey", "");
		const std::string& key = bind.value("Key", "");
		const  std::string& gamepad = bind.value("Gamepad", "");

		if(StringToKeyCode.find(key) != StringToKeyCode.end())
		{
			m_keyBindMap.try_emplace(inputKey, StringToKeyCode.at(key));
		}
		if(StringToGamepadButton.find(gamepad) != StringToGamepadButton.end())
		{
			m_buttonBindMap.try_emplace(inputKey, StringToGamepadButton.at(gamepad));
		}

		for (int i = 0; i < (int)InputDeviceType::Touch + 1; i++)
		{
			InputDeviceType deviceType = (InputDeviceType)i;
			m_spriteBindMap.try_emplace(inputKey, std::unordered_map<InputDeviceType, Sprite*>());
			m_spriteBindMap[inputKey][deviceType] = nullptr;
		}
	}

	UpdateSpriteBindMap();
}

void InputBind::BindSprite(const std::string& inputKey, InputDeviceType deviceType, Texture2D* texture)
{
	if (!texture)
	{
		texture = AssetManager::GetInstance()->GetAsset<Texture2D>(AssetType::Texture, L"Assets/white.png");
	}

	Rect spriteRect = { 0, 0, (float)texture->GetWidth(), (float)texture->GetHeight() };

	Sprite* newSprite = Sprite::Create(
		texture, 
		spriteRect, 
		Vector2(0.5f, 0.5f), 
		1.0f, 
		1.0f
	);
	m_spriteBindMap[inputKey][deviceType] = newSprite;
}

void InputBind::UpdateSpriteBindMap()
{
	for (int i = 0; i < (int)InputDeviceType::Touch + 1; i++)
	{
		InputDeviceType deviceType = (InputDeviceType)i;
		switch (deviceType)
		{
		case InputDeviceType::Keyboard_Mouse:
			for (auto& [inputKey, keyCode] : GetKeyBindMap())
			{
				if (GetSpriteBindMap().at(inputKey).at(deviceType) == nullptr)
				{
					std::string keyName = KeyCodeToString.at(keyCode);

					if (keyName.find("mouse") != std::string::npos)
					{
						keyName = "Mouse_Icons/" + keyName;
					}
					else
					{
						keyName = "Key_Icons/keyboard_" + keyName;
					}

					keyName = "Assets/Images/InputDevice_Icons/" + keyName + ".png";

					// キーコードに対応するスプライトを取得してバインド
					Texture2D* texture = AssetManager::GetInstance()->GetAsset<Texture2D>(AssetType::Texture, UTF8toUTF16LE::Convert(keyName));
					BindSprite(inputKey, deviceType, texture);
				}
			}
			break;

		case InputDeviceType::Gamepad:
			for (auto& [inputKey, button] : GetButtonMap())
			{
				if (GetSpriteBindMap().at(inputKey).at(deviceType) == nullptr)
				{
					std::string buttonName = "Gamepad_Icons/xbox/" + GamepadButtonToString.at(button);
					buttonName = "Assets/Images/InputDevice_Icons/" + buttonName + ".png";
					// ボタンに対応するスプライトを取得してバインド
					Texture2D* texture = AssetManager::GetInstance()->GetAsset<Texture2D>(AssetType::Texture, UTF8toUTF16LE::Convert(buttonName));
					BindSprite(inputKey, deviceType, texture);
				}
			}
			break;
		}
	}
}

