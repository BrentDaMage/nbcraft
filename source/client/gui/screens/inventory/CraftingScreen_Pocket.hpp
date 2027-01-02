#pragma once

#include <vector>

#include "client/gui/Screen.hpp"
#include "client/gui/components/CraftButton_Pocket.hpp"
#include "client/gui/components/Button.hpp"
#include "client/gui/components/ImageButton.hpp"
#include "client/gui/components/ItemPane.hpp"
#include "world/inventory/CraftContext.hpp"
#include "world/item/crafting/Recipes.hpp"

// originally called CraftAutoScreen
class CraftingScreen_Pocket : public Screen, public ItemPane::ICallback
{
protected:
    class CategoryButton : public ImageButton
    {
    public:
        CategoryButton();

    protected:
        void _applySelectFromHover(Minecraft&, const MenuPointer& pointer) override;
        Color _getImageColor() const override { return Color::WHITE; }

    public:
        void renderBg(Minecraft*, const MenuPointer& pointer) override;
        bool isSecondImage(bool isPressed) const override { return false; }
    };

public:
    CraftingScreen_Pocket(Inventory& inventory, int gridWidth, int gridHeight);
    ~CraftingScreen_Pocket();

protected:
    void _clearCategoryItems();
    void _recheckRecipes();
    void _selectCategory(int categoryId);
    void _onItemSelected(CItem* pCItem, int categoryId);
    void _craftSelectedItem();
    void _addItem(const Recipe& recipe, Recipes::Group_Pocket group);

    void _setupPositions() override;
    void _buttonClicked(Button* pButton) override;

public:
    std::string getDescriptionString(const ItemStack& itemStack) const;

    void render(float a) override;
    void init() override;

    bool renderGameBehind() const override { return false; }
    bool closeOnPlayerHurt() const override { return true; }
    bool isPauseScreen() const override { return false; }

    // ItemPane::ICallback members
    void onItemSelected(const ItemPane& itemPane, Container::StackID stackId) override;
    std::vector<CItem*>& getItems(const ItemPane& itemPane) override;

protected:
    std::vector<CategoryButton*> m_categoryButtons;
    std::vector<CItem*> m_items;
    std::vector<std::vector<CItem*>> m_itemsByCategory;
    int m_categoryId;
    CItem* m_pSelectedItem;
    std::string m_description;
    //std::vector m_categoryItems;
    ImageButton m_btnExit;
    CraftButton_Pocket m_btnCraft;
    int m_gridWidth;
    int m_gridHeight;
    ItemPane* m_pItemPane;
    IntRectangle m_itemPaneRect;
    CraftContext m_craftContext;
};
