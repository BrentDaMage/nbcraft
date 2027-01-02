#pragma once

#include "client/renderer/Textures.hpp"
#include "world/inventory/Container.hpp"
#include "world/item/crafting/Recipe.hpp"
#include "ScrollingPane.hpp"

// "CraftItem", but "CItem" for short
struct CItem
{
	struct IngredientDisplay
	{
		ItemStack itemStack;
		ItemStack::Count count;
	};

	const ItemStack* pItemStack;
	const Recipe* pRecipe;
	std::string name;
	unsigned int maxCraftCount;
	int count;
	std::vector<IngredientDisplay> ingredients;
};

class ItemPane : public ScrollingPane
{
public:
	class ICallback
	{
	public:
		virtual void onItemSelected(const ItemPane& itemPane, Container::StackID stackId) = 0;
		virtual std::vector<CItem*>& getItems(const ItemPane& itemPane) = 0;
	};

public:
	ItemPane(ICallback& callback, Minecraft& mc, int itemCount, bool isVertical);

protected:
	void _drawScrollBar(ScrollBar& scrollBar);

public:
	void renderBatch(std::vector<GridItem>& items, float a) override;
	void onSelect(int id, bool isSelected) override;

public:
	void setPosition(const IntRectangle& areaRect, int bottom, int screenHeight);

protected:
	Minecraft& m_minecraft;
	ICallback& m_callback;
	int m_screenHeight;
	bool m_bVertical;
};
