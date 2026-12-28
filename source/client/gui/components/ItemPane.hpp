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
	//_DWORD dword4;
	//_DWORD dword8;
	const Recipe* pRecipe;
	std::string subtext;
	std::string itemName2;
	unsigned int maxCraftCount;
	//_DWORD dword44;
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
	ItemPane(ICallback& callback, Minecraft& mc, const IntRectangle& areaRect, int itemCount, int bottom, int screenHeight, bool isVertical);

protected:
	void _drawScrollBar(ScrollBar& scrollBar);

public:
	void renderBatch(std::vector<GridItem>& items, float a) override;
	void onSelect(int id, bool isSelected) override;

protected:
	Minecraft& m_minecraft;
	ICallback& m_callback;
	int m_screenHeight;
	bool m_bVertical;
};
