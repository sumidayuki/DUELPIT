#pragma once

#include "Utils.h"

/// <summary>
/// エンティティを表す構造体です。
/// 第一成分：EntitySize(uint32_t)型の ID エンティティ番号を表します。
/// 第二成分：EntitySize(uint32_t)型の generation 世代番号を表します。
/// </summary>
struct Entity
{
	EntitySize id = INVALID_ENTITYSIZE;
	EntitySize generation = INVALID_ENTITYSIZE;
	std::string name = "";
	bool enabled = true;
};