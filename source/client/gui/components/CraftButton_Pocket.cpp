#include "CraftButton_Pocket.hpp"
#include "GameMods.hpp"
#include "common/Util.hpp"

static const TextureAtlasSprite SPRITE_BUTTON          = TextureAtlasSprite(112, 0, 8, 67, "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_BUTTON_SELECTED = TextureAtlasSprite(120, 0, 8, 67, "gui/spritesheet.png", 128, 128);

CraftButton_Pocket::CraftButton_Pocket()
	: Button(Util::EMPTY_STRING)
{
#ifdef ENH_EXTRA_POCKET_CRAFT_SOUNDS
    m_bHasSound = false;
#endif
}

void CraftButton_Pocket::renderBg(Minecraft* pMinecraft, const MenuPointer& pointer)
{
    Minecraft& mc = *pMinecraft;
    const TextureAtlasSprite* pSprite;

    // budget TButton or something
    if (isEnabled() && mc.useTouchscreen() && isSelected() || hasFocus())
    {
        pSprite = &SPRITE_BUTTON_SELECTED;
    }
    else
    {
        pSprite = &SPRITE_BUTTON;
    }

    blitNineSlice(*mc.m_pTextures, *pSprite, m_xPos, m_yPos, m_width, m_height, 2, &m_materials.ui_textured);
}