#pragma once

#include "ItemPack.hpp"
#include "world/inventory/Container.hpp"

class Recipe
{
public:
    virtual ~Recipe() {}

    virtual bool matches(Container* container) const = 0;
    virtual const std::vector<ItemStack>& getIngredients() const = 0;
    virtual const ItemPack& getItemPack() const = 0;
    virtual const ItemStack& getResultItem() const = 0;
    virtual unsigned int getMaxCraftCount(const ItemPack& other) const { return getItemPack().getMaxMultipliesOf(other); }
    //@NOTE: This should be use for Custom Recipes, these have their result based on the items in the container
    virtual const ItemStack& assemble(Container* container) { return getResultItem(); }
    virtual int size() const = 0;
    virtual bool isShaped() const { return false; }
    //@NOTE: Special Recipes can't be displayed correctly, as their ingredients and result depends completely on the item in the container
    virtual bool isSpecial() const { return false; }
};
