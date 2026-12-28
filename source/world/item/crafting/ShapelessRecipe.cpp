#include "ShapelessRecipe.hpp"
#include "world/inventory/CraftingContainer.hpp"

ShapelessRecipe::ShapelessRecipe(const ItemStack& result, const std::vector<ItemStack>& ingredients) :
    m_result(result),
    m_ingredients(ingredients)
{
    for (size_t i = 0; i < m_ingredients.size(); i++)
    {
        const ItemStack& itemStack = m_ingredients[i];
        m_itemPack.add(itemStack);
    }
}

ShapelessRecipe::~ShapelessRecipe()
{
}

bool ShapelessRecipe::matches(Container* container) const
{
    CraftingContainer* craftingContainer = (CraftingContainer*)container;
    if (!craftingContainer) return false;

    std::vector<ItemStack> ings = m_ingredients;

    for (int y = 0; y < 3; ++y)
    {
        for (int x = 0; x < 3; ++x)
        {
            const ItemStack& item = craftingContainer->getItem(x, y);
            if (!item.isEmpty())
            {
                bool matches = false;

                for (std::vector<ItemStack>::iterator it = ings.begin(); it != ings.end(); ++it)
                {
                    if (item.sameIngredient(*it))
                    {
                        matches = true;
                        ings.erase(it);
                        break;
                    }
                }

                if (!matches)
                    return false;
            }
        }
    }

    return ings.empty();
}

const std::vector<ItemStack>& ShapelessRecipe::getIngredients() const
{
    return m_ingredients;
}

const ItemStack& ShapelessRecipe::getResultItem() const
{
    return m_result;
}

int ShapelessRecipe::size() const
{
	return int(m_ingredients.size());
}
