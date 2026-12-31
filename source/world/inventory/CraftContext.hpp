#pragma once

#include <vector>

class Inventory;
class Recipe;
class ItemStack;

struct CraftContext
{
	Inventory& inventory;
	bool bIs2x2;

	CraftContext(Inventory& inv, bool is2x2)
		: inventory(inv)
		, bIs2x2(is2x2)
	{
	}

	static void HandleCompactItemStackList(std::vector<ItemStack>& compactList, const std::vector<ItemStack>& items);
	static void HandleCompactInventoryList(std::vector<ItemStack>& compactList, const Inventory& inventory, const ItemStack& carriedItem);

	std::vector<ItemStack> getShapedIngredients(const Recipe& recipe);

	virtual bool craft(const Recipe&);

	bool canCraft(const Recipe&);

	//Display methods, overriden by ClientCraftContext

	virtual bool shouldSetWarning(const Recipe&) { return false; }
	virtual void setWarning(int, bool) {}
};
