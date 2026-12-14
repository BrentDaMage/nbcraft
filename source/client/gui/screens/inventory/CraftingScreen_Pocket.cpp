#include "CraftingScreen_Pocket.hpp"
#include "common/Util.hpp"

static const TextureAtlasSprite SPRITE_BUTTON          = TextureAtlasSprite(8, 32,  8,  8,  "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_BUTTON_SELECTED = TextureAtlasSprite(0, 32,  8,  8,  "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_PANEL           = TextureAtlasSprite(0,  0, 16, 16,  "gui/spritesheet.png", 128, 128);

CraftingScreen_Pocket::CategoryButton::CategoryButton()
	: ImageButton(Util::EMPTY_STRING)
{
    m_ppActiveBtn = nullptr;
}

void CraftingScreen_Pocket::CategoryButton::_renderBg(Minecraft* pMinecraft, const MenuPointer& pointer)
{
    Minecraft& mc = *pMinecraft;
    const TextureAtlasSprite* pSprite;

    // budget TButton or something
    if (isEnabled() && mc.useTouchscreen() && isSelected() || *m_ppActiveBtn == this)
    {
        pSprite = &SPRITE_BUTTON_SELECTED;
    }
    else
    {
        pSprite = &SPRITE_BUTTON;
    }

    blitNineSlice(*mc.m_pTextures, *pSprite, m_xPos, m_yPos, m_width, m_height, 2, &m_materials.ui_textured);
}

CraftingScreen_Pocket::CraftingScreen_Pocket(Inventory& inventory, int gridWidth, int gridHeight)
    : m_categoryId(-1)
    , m_pSelectedItem(nullptr)
    , m_btnExit(Util::EMPTY_STRING)
    , m_gridWidth(gridWidth)
    , m_gridHeight(gridHeight)
    , m_pItemPane(nullptr)
    , m_pActiveCategoryBtn(nullptr)
{
}

CraftingScreen_Pocket::~CraftingScreen_Pocket()
{
    _clearCategoryItems();
    SAFE_DELETE(m_pItemPane);
}

void CraftingScreen_Pocket::_clearCategoryItems()
{
    //m_categoryItems.clear();
}

void CraftingScreen_Pocket::_onItemSelected(CItem* pCItem)
{
    m_pSelectedItem = pCItem;
    m_description = getDescriptionString(*pCItem->m_pItemStack);

    // wtf? when would this ever be the case?
    int itemCategory = 0; //*(pCItem->m_pRecipe->);
    if (m_categoryId != itemCategory)
    {
        _clearCategoryItems();
        SAFE_DELETE(m_pItemPane);
        m_pItemPane = new ItemPane(*this, *m_pMinecraft,
                m_itemPaneRect,
                m_itemsByCategory[itemCategory].size(),
                m_height,
                Minecraft::GetHeightL(),
                true);
        m_categoryId = itemCategory;
    }
}

void CraftingScreen_Pocket::_craftSelectedItem()
{

}

void CraftingScreen_Pocket::_setupPositions()
{

}

void CraftingScreen_Pocket::_buttonClicked(Button* pButton)
{
    if (pButton == &m_btnCraft)
        _craftSelectedItem();
    else if (pButton == &m_btnExit)
        m_pMinecraft->setScreen(nullptr);
    else
    {
        int categoryId = pButton->getId() - 100;
        if (categoryId <= 99)
        {
            std::vector<CItem*>& items = m_itemsByCategory[categoryId];
            if (!items.empty())
            {
                _onItemSelected(items[0]);
                m_pItemPane->setSelected(0, true);
            }
            m_categoryId = categoryId;
            m_pActiveCategoryBtn = pButton;
        }
    }
}

std::string CraftingScreen_Pocket::getDescriptionString(const ItemStack& itemStack) const
{
    return "";
}

void CraftingScreen_Pocket::onItemSelected(const ItemPane& itemPane, Container::StackID stackId)
{
    std::vector<CItem*>& items = getItems(itemPane);
    if (stackId >= items.size())
        return;

    _onItemSelected(items[stackId]);
}

std::vector<CItem*>& CraftingScreen_Pocket::getItems(const ItemPane& itemPane)
{
    return m_itemsByCategory[m_categoryId];
}
