#pragma once

#include <vector>

#include "Recipe.hpp"

class ShapelessRecipe : public Recipe
{
public:
    ShapelessRecipe(const ItemStack& result, const std::vector<ItemStack>& ingredients);
    virtual ~ShapelessRecipe();

    bool matches(Container* container) const override;
    const std::vector<ItemStack>& getIngredients() const override;
    const ItemPack& getItemPack() const override { return m_itemPack; }
    const ItemStack& getResultItem() const override;
    int size() const override;

private:
    ItemStack m_result;
    std::vector<ItemStack> m_ingredients;
    ItemPack m_itemPack;
};
