#include "CraftingScreen_Pocket.hpp"
#include "GameMods.hpp"
#include "common/Util.hpp"
#include "client/locale/Language.hpp"
#include "client/renderer/entity/ItemRenderer.hpp"

#define C_CAT_BTN_START_ID 100

static const TextureAtlasSprite SPRITE_BUTTON          = TextureAtlasSprite(8, 32,  8,  8,  "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_BUTTON_SELECTED = TextureAtlasSprite(0, 32,  8,  8,  "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_PANEL           = TextureAtlasSprite(0,  0, 16, 16,  "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_INSET           = TextureAtlasSprite(0, 20,  8,  8,  "gui/spritesheet.png", 128, 128);

CraftingScreen_Pocket::CategoryButton::CategoryButton()
	: ImageButton(Util::EMPTY_STRING)
{
}

void CraftingScreen_Pocket::CategoryButton::_applySelectFromHover(Minecraft& mc, const MenuPointer& pointer)
{
    // @HACK: prevents the one frame the button will render while being unselected & enabled
    if (isSelected() && _isHovered(pointer) && !pointer.isPressed)
        setSelected(true);
    else
        Button::_applySelectFromHover(mc, pointer);
}

void CraftingScreen_Pocket::CategoryButton::renderBg(Minecraft* pMinecraft, const MenuPointer& pointer)
{
    Minecraft& mc = *pMinecraft;
    const TextureAtlasSprite* pSprite;

    // we're using enablement as a selected flag, like the tab buttons in the OptionsScreen
    if (!isEnabled() || (mc.useTouchscreen() && isSelected()))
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
    , m_craftContext(inventory, gridWidth == 2 && gridHeight == 2)
{
}

CraftingScreen_Pocket::~CraftingScreen_Pocket()
{
    for (size_t i = 0; i < m_categoryButtons.size(); i++)
    {
        SAFE_DELETE(m_categoryButtons[i]);
    }

    for (size_t i = 0; i < m_items.size(); i++)
    {
        SAFE_DELETE(m_items[i]);
    }

    _clearCategoryItems();
    SAFE_DELETE(m_pItemPane);
}

void CraftingScreen_Pocket::_clearCategoryItems()
{
    // Our version just doesn't have this, I don't remember why
    //m_categoryItems.clear();
}

void CraftingScreen_Pocket::_recheckRecipes()
{
    ItemPack itemPack;
    LocalPlayer* pPlayer = m_pMinecraft->m_pLocalPlayer;

    if (pPlayer && pPlayer->m_pInventory)
    {
        Inventory& inventory = *pPlayer->m_pInventory;
        size_t containerSize = inventory.getContainerSize();
        for (Container::StackID i = 0; i < containerSize; i++)
        {
            ItemStack& itemStack = inventory.getItem(i);
            itemPack.add(itemStack);
        }
    }
    else
    {
        // logic from 0.3.3
        for (int i = 0; i < 50; i++)
        {
            int id;
            do 
            {
                id = Mth::random(512);
            } while (!Item::items[id]);

            ItemStack itemStack(Item::items[id], 1, 0);
            int v49 = Mth::random(10);
            if (v49 > 0)
            {
                for (int j = 0; j != v49; ++j)
                    itemPack.add(itemStack);
            }
        }
    }
    //itemPack.print();

    std::vector<ItemStack> itemStacks;

    for (size_t i = 0; i < m_items.size(); i++)
    {
        CItem& cItem = *m_items[i];
        cItem.ingredients.clear();
        cItem.maxCraftCount = cItem.pRecipe->getMaxCraftCount(itemPack);
        cItem.count = itemPack.getCount(*cItem.pItemStack);

        size_t numItems = cItem.pRecipe->getItemPack().getItemStacks(itemStacks);

        for (size_t j = 0; j < numItems; j++)
        {
            const ItemStack& itemStack = itemStacks[j];
            CItem::IngredientDisplay disp;
            {
                disp.itemStack = itemStack;
                disp.count = itemPack.getCount(itemStack);
            }
            cItem.ingredients.push_back(disp);
        }
    }
}

void CraftingScreen_Pocket::_selectCategory(int categoryId)
{
    if (categoryId < 0 || categoryId >= m_itemsByCategory.size())
        return;

    std::vector<CItem*>& items = m_itemsByCategory[categoryId];
    if (!items.empty())
    {
        _onItemSelected(items[0], categoryId);
        m_pItemPane->setSelected(0, true);
    }

    m_categoryId = categoryId;

    for (size_t i = 0; i < m_categoryButtons.size(); i++)
    {
        CategoryButton* pBtn = m_categoryButtons[i];
        pBtn->setEnabled(i != categoryId);
    }
}

void CraftingScreen_Pocket::_onItemSelected(CItem* pCItem, int categoryId)
{
    m_pSelectedItem = pCItem;
    m_description = getDescriptionString(*pCItem->pItemStack);

    // dumb logic, blame Mojang
    if (m_categoryId != categoryId)
    {
        _clearCategoryItems();

        GuiElement::ID oldId;
        bool hadElement = m_pItemPane != nullptr;
        if (hadElement)
        {
            oldId = m_pItemPane->getId();
            delete m_pItemPane;
        }

        m_pItemPane = new ItemPane(*this, *m_pMinecraft,
                m_itemPaneRect,
                m_itemsByCategory[categoryId].size(),
                m_height,
                Minecraft::GetHeightL(),
                true);
        m_categoryId = categoryId;

        if (hadElement)
            _replaceElement(*m_pItemPane, oldId);
        else
            _addElement(*m_pItemPane);
    }
}

void CraftingScreen_Pocket::_craftSelectedItem()
{
    SoundEngine& soundEngine = *m_pMinecraft->m_pSoundEngine;

    if (m_pSelectedItem && m_pSelectedItem->pRecipe)
    {
        if (m_pSelectedItem->maxCraftCount > 0)
        {
            const Recipe& recipe = *m_pSelectedItem->pRecipe;

            if (m_craftContext.craft(recipe))
            {
#ifdef ENH_EXTRA_POCKET_CRAFT_SOUNDS
                soundEngine.playUI("random.pop");
#endif
                _recheckRecipes();
                return;
            }
        }
    }

#ifdef ENH_EXTRA_POCKET_CRAFT_SOUNDS
    static bool hasCraftFailSound = soundEngine.hasSound(C_SOUND_UI_CRAFTFAIL);
    if (hasCraftFailSound)
        soundEngine.playUI(C_SOUND_UI_CRAFTFAIL);
    else
        soundEngine.playUI(C_SOUND_BTN_CLICK);
#endif
}

void CraftingScreen_Pocket::_addItem(const Recipe& recipe, Recipes::Group_Pocket group)
{
    const ItemStack& resultItem = recipe.getResultItem();
    Item* pItem = resultItem.getItem();
    std::string itemName = Language::get(pItem->getHovertextName(resultItem));

    CItem* pCItem = new CItem();
    {
        pCItem->pItemStack = &resultItem;
        pCItem->pRecipe = &recipe;
        pCItem->name = itemName;
        pCItem->maxCraftCount = 0;
        pCItem->count = 0;
    }

    m_items.push_back(pCItem);
    m_itemsByCategory[group].push_back(pCItem);
}

void CraftingScreen_Pocket::_setupPositions()
{
    int v3 = m_height - 13;
    int v4 = m_height - 16;
    if (v4 >= 0)
        v3 = v4;
    int btnSize = v3 / 4;

    int yPos = 6;
    for (size_t i = 0; i < m_categoryButtons.size(); i++)
    {
        CategoryButton* pBtn = m_categoryButtons[i];
        pBtn->m_xPos = 6;
        pBtn->m_yPos = yPos;
        pBtn->m_width = btnSize;
        pBtn->m_height = btnSize;

        yPos += btnSize + 1;

        ImageDef catImg;
        {
            catImg.name = "gui/spritesheet.png";
            catImg.xOffset = 0;
            catImg.yOffset = 0;
            catImg.width = btnSize;
            catImg.height = btnSize;
            catImg.uv.x = 32 * (i >> 1);
            catImg.uv.y = 32 * ((i & 1) + 2);
            catImg.uv.w = 32;
            catImg.uv.h = 32;
            catImg.bUseCustomUV = true;
        }
        pBtn->setImageDef(catImg);
    }

    m_btnCraft.m_xPos = m_width - 95;
    m_btnCraft.m_yPos = 20;
    m_btnCraft.m_width = 88;
    m_btnCraft.m_height = 62;

    m_btnExit.m_height = 19;
    m_btnExit.m_width = 19;
    m_btnExit.m_xPos = m_width - 19;
    m_btnExit.m_yPos = 0;

    m_itemPaneRect.x = btnSize + 12;
    m_itemPaneRect.y = 8;
    m_itemPaneRect.w = m_width - 100 - (btnSize + 12);
    m_itemPaneRect.h = m_height - 16;

    int catId = m_categoryId;
    m_categoryId = -1;

    _buttonClicked(m_categoryButtons[m_pItemPane ? catId : 0]);
}

void CraftingScreen_Pocket::_buttonClicked(Button* pButton)
{
    if (pButton == &m_btnCraft)
        _craftSelectedItem();
    else if (pButton == &m_btnExit)
        m_pMinecraft->setScreen(nullptr);
    else
    {
        int categoryId = pButton->getId() - C_CAT_BTN_START_ID;
        if (categoryId < C_CAT_BTN_START_ID)
            _selectCategory(categoryId);
    }
}

std::string CraftingScreen_Pocket::getDescriptionString(const ItemStack& itemStack) const
{
    const Language& lang = Language::singleton();
    std::string key = itemStack.getItem()->getRealDescriptionId(itemStack);
    std::string shortKey = key + ".short";

    if (lang.has(shortKey))
        return Language::get(shortKey);

    if (!lang.has(key))
        return key + " : couldn't find desc";

    return Language::get(key);
}

void CraftingScreen_Pocket::render(float a)
{
    Minecraft& mc = *m_pMinecraft;

    blitNineSlice(*mc.m_pTextures, SPRITE_PANEL,
        0, 0,
        m_width, m_height,
        4, &m_materials.ui_textured
    );

    // @NOTE: the ItemPane must render AFTER the inset
    blitNineSlice(*mc.m_pTextures, SPRITE_INSET,
        m_itemPaneRect.x - 1, m_itemPaneRect.y - 2,
        m_itemPaneRect.w + 2, m_itemPaneRect.h + 4,
        2, &m_materials.ui_textured
    );

    Screen::render(a);

    if (!m_pSelectedItem)
        return;

    Tesselator& t = Tesselator::instance;
    Font& font = *mc.m_pFont;

    float v14 = float(m_btnCraft.m_width) * 0.5f;
    float v15 = float(m_btnCraft.m_height) * 0.5;
    float v16 = (float(m_btnCraft.m_xPos) + (v14 * 0.5f)) - 8.0f;
    float v17 = (float(m_btnCraft.m_yPos) + (v15 * 0.5f)) - 9.0f;

    const Recipe& recipe = *m_pSelectedItem->pRecipe;
    const std::vector<CItem::IngredientDisplay>& ingredients = m_pSelectedItem->ingredients;
    
    /*t.begin(0);
    t.voidBeginAndEndCalls(true);*/

    for (size_t i = 0; i < ingredients.size(); i++)
    {
        ItemStack itemStack = ingredients[i].itemStack;
        if (itemStack.getAuxValue() == -1)
            itemStack.setAuxValue(0);
        ItemRenderer::singleton().renderGuiItem(mc, itemStack, int(v16 + ((i & 1) * v14)), int(v17 + ((i >> 1) * v15)));
    }

    /*t.voidBeginAndEndCalls(false);
    t.draw(m_itemMaterials.ui_item);*/

    {
        MatrixStack::Ref matrix = MatrixStack::World.push();
        matrix->scale(Vec3(0.66667f, 0.66667f, 1.0f));

        /*t.begin(24 * ingredients.size());
        t.voidBeginAndEndCalls(true);*/

        for (size_t i = 0; i < ingredients.size(); i++)
        {
            const CItem::IngredientDisplay disp = ingredients[i];
            ItemStack::Count currentCount = disp.count;
            int x = (((v16 + ((i & 1) * v14)) * 1.5f) + 4.0f);
            int y = (((v17 + ((i >> 1) * v15)) * 1.5f) + 23.0f);

            std::string subText = Util::toString(currentCount) + "/" + Util::toString(disp.itemStack.m_count);
            if (currentCount >= disp.itemStack.m_count)
            {
                font.drawShadow(subText, x, y, 0xFFF0F0F0);
            }
            else
            {
                font.draw(subText, x + 1.0f, y + 1.0f, 0xC0AAAAAA);
                font.draw(subText, x, y, 0xC0635558);
            }
        }

        /*t.voidBeginAndEndCalls(false);
        t.draw(font.m_materials.ui_text);*/
    }

    font.drawWordWrap(
        m_description,
        m_btnCraft.m_xPos,
        (m_btnCraft.m_yPos + m_btnCraft.m_height + 6),
        0xFFF0F0F0,
        m_btnCraft.m_width,
        8,
        true);
}

void CraftingScreen_Pocket::init()
{
    ImageDef exitImg;
    {
        exitImg.name = "gui/spritesheet.png";
        exitImg.xOffset = 0;
        exitImg.yOffset = 1;
        exitImg.width = 18.0f;
        exitImg.height = 18.0f;
        exitImg.uv.x = 60;
        exitImg.uv.y = 0;
        exitImg.uv.w = 18;
        exitImg.uv.h = 18;
        exitImg.bUseCustomUV = true;
    }
    m_btnExit.setImageDef(exitImg);
    m_btnExit.m_bScaleOnPress = false;

    m_itemsByCategory.reserve(Recipes::GP_COUNT);
    for (size_t i = 0; i < Recipes::GP_COUNT; i++)
    {
        m_itemsByCategory.push_back(std::vector<CItem*>());
    }

    m_categoryButtons.reserve(Recipes::GP_COUNT);
    for (int id = C_CAT_BTN_START_ID; id < C_CAT_BTN_START_ID + Recipes::GP_COUNT; id++)
    {
        CategoryButton* pBtn = new CategoryButton();
        m_categoryButtons.push_back(pBtn);
        _addElement(*pBtn);
        pBtn->setId(id);
    }

    int gridSize = m_gridWidth * m_gridHeight;
    Recipes& recipes = Recipes::singleton();
    for (size_t i = 0; i < Recipes::GP_COUNT; i++)
    {
        const Recipes::RecipeList& recipeList = recipes.m_recipesByPocketGroup[i];
        for (size_t j = 0; j < recipeList.size(); j++)
        {
            Recipe* pRecipe = recipeList[j];
            if (!pRecipe)
                continue;

            Recipe& recipe = *pRecipe;

            if (recipe.size() > gridSize)
                continue;

            if (recipe.isShaped())
            {
                ShapedRecipe& shapedRecipe = (ShapedRecipe&)recipe;
                if (shapedRecipe.getWidth() > m_gridWidth || shapedRecipe.getHeight() > m_gridHeight)
                    continue;
            }

            _addItem(recipe, (Recipes::Group_Pocket)i);
        }
    }

    _recheckRecipes();

    _setupPositions();

    _addElement(m_btnExit);
    _addElement(m_btnCraft);
}

void CraftingScreen_Pocket::onItemSelected(const ItemPane& itemPane, Container::StackID stackId)
{
    std::vector<CItem*>& items = getItems(itemPane);
    if (stackId >= items.size())
        return;

    _onItemSelected(items[stackId], m_categoryId);
}

std::vector<CItem*>& CraftingScreen_Pocket::getItems(const ItemPane& itemPane)
{
    return m_itemsByCategory[m_categoryId];
}
