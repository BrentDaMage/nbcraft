#pragma once

#include "Recipe.hpp"

class SingleInputRecipe : public Recipe
{
public:
    SingleInputRecipe(const ItemStack& ingredient, const ItemStack& result);
    virtual ~SingleInputRecipe();

    bool matches(Container* container) const override;
    bool matches(const ItemStack& input) const;

    const std::vector<ItemStack>& getIngredients() const override;
    const ItemPack& getItemPack() const override { return m_itemPack; }
    const ItemStack& getResultItem() const override;
    int size() const override;

private:
    ItemStack m_result;
    std::vector<ItemStack> m_ingredients;
    ItemPack m_itemPack;
};
