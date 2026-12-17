#include "ECS/System/UISystems/UIAPI.h"
#include "Resource/Asset/UI/UILayout.h"

namespace UIAPI
{
	Entity CreateCanvas(World& world, RenderMode mode, int sortingOrder)
	{
		Entity e = world.CreateEntity("Canvas");

		Canvas canvas;
		canvas.renderMode = mode;
		canvas.sortingOrder = sortingOrder;
		world.AddComponent<Canvas>(e, canvas);

		return e;
	}

	Entity CreateCanvas(World& world, const std::string& name, const Canvas& canvas)
	{
		Entity e = world.CreateEntity(name);
		world.AddComponent<Canvas>(e, canvas);
		return e;
	}

	static Entity CreateUIChild(World& world, Entity canvasEntity, const char* name, Vector2 pos, Vector2 size, Color color, int depth)
	{
		Entity e = world.CreateEntity(name);

		Transform* parentTransform = world.GetComponent<Transform>(canvasEntity);
		Transform* childTransform = world.GetComponent<Transform>(e);

		if (parentTransform && childTransform)
		{
			childTransform->parent = canvasEntity;

			if (parentTransform->firstChild.id == (EntitySize)-1)
			{
				parentTransform->firstChild = e;
			}
			else
			{
				Entity sibling = parentTransform->firstChild;
				Transform* siblingTrans = world.GetComponent<Transform>(sibling);
				while (siblingTrans && siblingTrans->nextSibling.id != (EntitySize)-1)
				{
					sibling = siblingTrans->nextSibling;
					siblingTrans = world.GetComponent<Transform>(sibling);
				}
				if (siblingTrans)
				{
					siblingTrans->nextSibling = e;
					childTransform->prevSibling = sibling;
				}
			}
		}

		RectTransform rect;
		rect.anchorMin = Vector2(0.0f, 0.0f);
		rect.anchorMax = Vector2(0.0f, 0.0f);
		rect.pivot = Vector2(0.0f, 0.0f);
		rect.sizeDelta = size;
		rect.anchoredPosition = pos;

		rect.rectMin = pos;
		rect.rectMax = pos + size;
		world.AddComponent<RectTransform>(e, rect);

		UIGraphic graphic;
		graphic.color = color;
		graphic.depth = depth;
		world.AddComponent<UIGraphic>(e, graphic);

		return e;
	}

	static Entity CreateUIChild(World& world, Entity canvasEntity, const char* name, const RectTransform& rect, const UIGraphic& graphic, bool addGraphic = true)
	{
		Entity e = world.CreateEntity(name);
		Transform* parentTransform = world.GetComponent<Transform>(canvasEntity);
		Transform* childTransform = world.GetComponent<Transform>(e);
		if (parentTransform && childTransform)
		{
			childTransform->parent = canvasEntity;
			if (parentTransform->firstChild.id == (EntitySize)-1)
			{
				parentTransform->firstChild = e;
			}
			else
			{
				Entity sibling = parentTransform->firstChild;
				Transform* siblingTrans = world.GetComponent<Transform>(sibling);
				while (siblingTrans && siblingTrans->nextSibling.id != (EntitySize)-1)
				{
					sibling = siblingTrans->nextSibling;
					siblingTrans = world.GetComponent<Transform>(sibling);
				}
				if (siblingTrans)
				{
					siblingTrans->nextSibling = e;
					childTransform->prevSibling = sibling;
				}
			}
		}
		world.AddComponent<RectTransform>(e, rect);

		if (addGraphic)
		{
			world.AddComponent<UIGraphic>(e, graphic);
		}

		return e;
	}

	Entity CreateImage(World& world, Entity canvasEntity, Sprite* sprite, Vector2 pos, Vector2 size, int depth)
	{
		Entity e = CreateUIChild(world, canvasEntity, "UIImage", pos, size, Color::white, depth);

		Image image;
		image.sprite = sprite;
		world.AddComponent<Image>(e, image);

		return e;
	}

	Entity CreateImage(World& world, const std::string& name, Entity canvasEntity, const RectTransform& rect, const UIGraphic& graphic, const Image& image)
	{
		Entity e = CreateUIChild(world, canvasEntity, name.c_str(), rect, graphic);
		world.AddComponent<Image>(e, image);
		return e;
	}

	Entity CreatePanel(World& world, Entity canvasEntity, Color color, Vector2 pos, Vector2 size, int depth)
	{
		Entity e = CreateUIChild(world, canvasEntity, "UIPanel", pos, size, color, depth);
		return e;
	}

	Entity CreatePanel(World& world, const std::string& name, Entity canvasEntity, Color color, const RectTransform& rect, const UIGraphic& graphic)
	{
		Entity e = CreateUIChild(world, canvasEntity, name.c_str(), rect, graphic);
		return e;
	}

	Entity CreateButton(World& world, Entity canvasEntity, Sprite* sprite, Vector2 pos, Vector2 size, int depth)
	{
		Entity e = CreateUIChild(world, canvasEntity, "UIButton", pos, size, Color::white, depth);

		if (sprite)
		{
			Image image;
			image.sprite = sprite;
			world.AddComponent<Image>(e, image);
		}

		Button button;
		world.AddComponent<Button>(e, button);

		return e;
	}

	Entity CreateButton(World& world, const std::string& name, Entity canvasEntity, const RectTransform& rect, const UIGraphic& graphic, const Button& button)
	{
		Entity e = CreateUIChild(world, canvasEntity, name.c_str(), rect, graphic);
		world.AddComponent<Button>(e, button);
		return e;
	}

	Entity CreateSlider(World& world, Entity canvasEntity, Vector2 pos, Vector2 size, Sprite* backgroundSprite, Sprite* fillSprite, float initialValue, int depth)
	{
		Entity e = CreateUIChild(world, canvasEntity, "UISlider", pos, size, Color::white, depth);

		Slider slider;
		slider.value = initialValue;
		slider.backgroundSprite = backgroundSprite;
		slider.fillSprite = fillSprite;
		world.AddComponent<Slider>(e, slider);

		return e;
	}

	Entity CreateSlider(World& world, const std::string& name, Entity canvasEntity, const RectTransform& rect, const UIGraphic& graphic, const Slider& slider)
	{
		Entity e = CreateUIChild(world, canvasEntity, name.c_str(), rect, graphic);
		world.AddComponent<Slider>(e, slider);
		return e;
	}

	void SetSprite(Image* uiImage, Sprite* sprite)
	{
		if (!uiImage)
		{
			return;
		}

		uiImage->sprite = sprite;
	}

	void SetEnableCanvas(World& world, Entity canvas, bool isEnable)
	{
		Transform* transform = world.GetComponent<Transform>(canvas);
		if (transform)
		{
			transform->isActive = isEnable;
		}
	}

	bool IsCanvasEnabled(World& world, Entity canvas)
	{
		Transform* transform = world.GetComponent<Transform>(canvas);

		return transform && transform->isActive;
	}

	Entity CreateLayout(World& world, const std::wstring& layoutPath, Entity parentEntity, LayerMask layer, bool isEnable)
	{
		UILayout* layout = AssetManager::GetInstance()->GetAsset<UILayout>(AssetType::UILayout, layoutPath);
		if (!layout)
		{
			return INVALID_ENTITY;
		}

		const CanvasData* canvasData = layout->GetCanvasData();
		if (!canvasData)
		{
			return INVALID_ENTITY;
		}

		Entity canvas = CreateCanvas(world, canvasData->name, canvasData->canvas);
		if (canvas == INVALID_ENTITY)
		{
			return INVALID_ENTITY;
		}

		UIManager::GetInstance()->AddCanvas(canvas, HashString(canvasData->name.c_str()));

		// Canvas の有効状態を設定
		if (isEnable)
		{
			UIManager::GetInstance()->OpenCanvas(world, HashString(canvasData->name.c_str()));
		}
		else
		{
			UIAPI::SetEnableCanvas(world, canvas, false);
		}

		// UI 要素を生成
		for (const auto& element : canvasData->uiElements)
		{
			if (!element)
			{
				continue;
			}

			CreateUIElementRecursive(world, canvas, HashString(canvasData->name.c_str()), element.get(), layer);
		}

		// 生成した Canvas を返す
		return canvas;
	}

	Entity CreateUIElementRecursive(World& world, Entity parentEntity, uint64_t canvasID, UIElement* element, LayerMask layer)
	{
		if (!element || !element->component || !element->rectTransform)
		{
			return INVALID_ENTITY;
		}

		Entity e = INVALID_ENTITY;

		// Image
		if (const Image* image = std::get_if<Image>(element->component.get()))
		{
			if (!element->graphic)
			{
				return INVALID_ENTITY;
			}

			e = CreateImage(world, element->name, parentEntity, *element->rectTransform, *element->graphic, *image);
		}
		// Button
		else if (const Button* button = std::get_if<Button>(element->component.get()))
		{
			if (!element->graphic)
			{
				return INVALID_ENTITY;
			}

			e = CreateButton(world, element->name, parentEntity, *element->rectTransform, *element->graphic, *button);
		}
		// Slider
		else if (const Slider* slider = std::get_if<Slider>(element->component.get()))
		{
			if (!element->graphic)
			{
				return INVALID_ENTITY;
			}

			e = CreateSlider(world, element->name, parentEntity, *element->rectTransform, *element->graphic, *slider);
		}
		// VerticalLayoutGroup
		else if (const VerticalLayoutGroup* vlg = std::get_if<VerticalLayoutGroup>(element->component.get()))
		{
			UIGraphic graphic;
			if (element->graphic)
			{
				graphic = *element->graphic;
			}

			e = CreateUIChild(world, parentEntity, element->name.c_str(), *element->rectTransform, graphic, false);
			if (e != INVALID_ENTITY)
			{
				world.AddComponent<VerticalLayoutGroup>(e, *vlg);
			}
		}

		if (e == INVALID_ENTITY)
		{
			return INVALID_ENTITY;
		}

		// ナビゲーション設定
		if (element->navigation)
		{
			world.AddComponent<UINavigation>(e, *element->navigation);
		}

		UIManager::GetInstance()->AddUIObject(e, canvasID, HashString(element->name.c_str()));

		// 子要素を再帰的に生成
		for (const auto& child : element->children)
		{
			if (child)
			{
				CreateUIElementRecursive(world, e, canvasID, child.get(), layer);
			}
		}

		return e;
	}
}