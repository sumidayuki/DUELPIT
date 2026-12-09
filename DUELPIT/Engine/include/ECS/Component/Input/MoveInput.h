#pragma once

#include "Input/InputBind.h"

struct MoveInput : IComponentData
{
	std::string inputKey = "";
	std::string releasedKey = "";
    float timer = 0.0f;
};
