#pragma once

#include <vector>

#include "client/gui/Screen.hpp"
#include "client/gui/components/CraftButton_Pocket.hpp"
#include "client/gui/components/ImageButton.hpp"
#include "client/gui/components/ItemPane.hpp"

class CraftingScreen_Pocket : public Screen, public ItemPane::ICallback
{
protected:
    class CategoryButton : public ImageButton
    {
    public:
        CategoryButton();

    protected:
        void _renderBg(Minecraft*, const MenuPointer& pointer);

    public:
        bool isSecondImage(bool isPressed) const override { return false; }

    public:
        Button** m_ppActiveBtn;
    };

public:
    CraftingScreen_Pocket(Inventory& inventory, int gridWidth, int gridHeight);
    ~CraftingScreen_Pocket();

protected:
    void _clearCategoryItems();
    void _onItemSelected(CItem* pCItem);
    void _craftSelectedItem();

    void _setupPositions() override;
    void _buttonClicked(Button* pButton) override;

public:
    std::string getDescriptionString(const ItemStack& itemStack) const;

    bool renderGameBehind() const override { return false; }
    bool closeOnPlayerHurt() const override { return true; }

    // ItemPane::ICallback members
    void onItemSelected(const ItemPane& itemPane, Container::StackID stackId) override;
    std::vector<CItem*>& getItems(const ItemPane& itemPane) override;

protected:
    std::vector<CategoryButton> m_categoryButtons;
    std::vector<CItem*> m_itemSets2;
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
    Button* m_pActiveCategoryBtn;
};
