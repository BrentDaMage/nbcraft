#include "ItemPack.hpp"
#include "Recipes.hpp"

int ItemPack::getIdForItemStack(const ItemStack& itemStack) const
{
	ItemStack::AuxValue auxValue;
	if (Recipes::IsAnyAuxValue(itemStack.getId()))
		auxValue = -1;
	else
		auxValue = itemStack.getAuxValue();

	return auxValue + (itemStack.getId() << 9);
}
