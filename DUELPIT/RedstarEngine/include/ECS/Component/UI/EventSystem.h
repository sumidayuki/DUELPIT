#pragma once

struct EventSystem : IComponentData
{
	// マウスカーソルが重なっているUI
	Entity currentHovered = INVALID_ENTITY;

	// マウスで押されているUI
	Entity currentPressed = INVALID_ENTITY;

	// キーボード・コントローラーで選択されているUI
	Entity currentSelected = INVALID_ENTITY;

	// クリックされたUI
	Entity clickedEntity = INVALID_ENTITY;

	// 決定入力されたUI
	Entity submittedEntity = INVALID_ENTITY;
};