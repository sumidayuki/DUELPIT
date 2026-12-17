#pragma once
#include "Input/InputDeviceType/InputDeviceType.h"

class InputBind
{
private:
	// キーボードマウス用のバインドマップ
	std::unordered_map<std::string, KeyCode> m_keyBindMap;

	// ゲームパッド用のバインドマップ
	std::unordered_map<std::string, GamepadButton> m_buttonBindMap; 
	
	// それぞれ入力に合わせたスプライトマップ
	std::unordered_map<std::string, std::unordered_map<InputDeviceType, Sprite*>> m_spriteBindMap;

public:
	InputBind(const std::string& path);

	void BindKey(const std::string& inputKey, KeyCode keyCode) { m_keyBindMap[inputKey] = keyCode; }
	void BindButton(const std::string& inputKey, GamepadButton button) { m_buttonBindMap[inputKey] = button; }
	void BindSprite(const std::string& inputKey, InputDeviceType deviceType, Texture2D* texture);

	void UpdateSpriteBindMap();

	const std::unordered_map<std::string, KeyCode>& GetKeyBindMap() const { return m_keyBindMap; }
	const std::unordered_map<std::string, GamepadButton>& GetButtonMap() const { return m_buttonBindMap; }
	const std::unordered_map<std::string, std::unordered_map<InputDeviceType, Sprite*>>& GetSpriteBindMap() const { return m_spriteBindMap; }
};