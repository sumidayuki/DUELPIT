#pragma once

/// <summary>
/// Inputを扱うコンポーネントです。
/// </summary>
struct Input : IComponentData
{
	std::string inputBindPath = ""; // 入力バインドのパス

	bool move[4] = { false, false, false, false }; // 前後左右の移動入力

	float horizontal;
	float vartical;
	Vector2 direction;
};