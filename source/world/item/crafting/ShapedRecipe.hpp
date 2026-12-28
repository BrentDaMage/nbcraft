#pragma once

#include <vector>

#include "Recipe.hpp"
#include "world/inventory/CraftingContainer.hpp"

class ShapedRecipe : public Recipe
{
public:
    ShapedRecipe(int width, int height, const ItemStack& result, const std::vector<ItemStack>& ingredients);
    virtual ~ShapedRecipe();

    bool matches(Container* container) const override;
    const std::vector<ItemStack>& getIngredients() const override;
    const ItemPack& getItemPack() const override { return m_itemPack; }
    const ItemStack& getResultItem() const override;
    int size() const override;

    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

private:
    bool matches(CraftingContainer* container, int i, int j, bool lenient) const;

    bool isShaped() const override;

private:
    int m_width, m_height;
    ItemStack m_result;
    std::vector<ItemStack> m_ingredients;
    ItemPack m_itemPack;
};
