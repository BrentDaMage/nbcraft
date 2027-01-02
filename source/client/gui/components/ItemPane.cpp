#include "ItemPane.hpp"
#include "client/app/Minecraft.hpp"
#include "client/gui/Gui.hpp"
#include "client/renderer/entity/ItemRenderer.hpp"
#include "renderer/EnableScissorTest.hpp"
#include "renderer/ShaderConstants.hpp"

static const TextureAtlasSprite SPRITE_BUTTON          = TextureAtlasSprite(20, 32, 8, 8, "gui/spritesheet.png", 128, 128);
static const TextureAtlasSprite SPRITE_BUTTON_SELECTED = TextureAtlasSprite(28, 32, 8, 8, "gui/spritesheet.png", 128, 128);

ItemPane::ItemPane(ICallback& callback, Minecraft& mc, int itemCount, bool isVertical)
    : ScrollingPane(
        (isVertical ? FLAG_NOSCROLLH : FLAG_NOSCROLLV) | FLAG_SCROLLFADE,
        isVertical ? 1 : itemCount,
        itemCount
    )
    , m_minecraft(mc)
    , m_callback(callback)
    , m_screenHeight(0)
    , m_bVertical(isVertical)
{
}

void ItemPane::_drawScrollBar(ScrollBar& scrollBar)
{
    if (scrollBar.alpha <= 0.0f)
        return;

    fill(
         scrollBar.pos.x + 2.0f,
         scrollBar.pos.y,
        (scrollBar.pos.x + 2.0f) + scrollBar.size.x,
         scrollBar.pos.y + scrollBar.size.y,
        Color(1.0f, 1.0f, 1.0f, scrollBar.alpha)
    );
}

void ItemPane::renderBatch(std::vector<GridItem>& items, float a)
{
    const std::vector<CItem*> cItems = m_callback.getItems(*this);
    if (cItems.empty())
        return;

    currentShaderColor = Color::WHITE;

    Font& font = *m_minecraft.m_pFont;
    Textures& textures = *m_minecraft.m_pTextures;
    Tesselator& t = Tesselator::instance;

    {
        float renderScale = Minecraft::GetRenderScaleMultiplier();
        mce::EnableScissorTest scissor(
            renderScale * (m_scale * m_xPos),
            renderScale * (m_screenHeight - (m_scale * (m_height + m_yPos))),
            renderScale * (m_scale * m_width),
            renderScale * (m_scale * m_height));

        t.begin(36 * items.size());
        t.voidBeginAndEndCalls(true);

        for (size_t i = 0; i < items.size(); i++)
        {
            const GridItem& item = items[i];

            const TextureAtlasSprite* pSprite;
            if (item.isSelected)
                pSprite = &SPRITE_BUTTON_SELECTED;
            else
                pSprite = &SPRITE_BUTTON;

            float x = Gui::FloorAlignToScreenPixel(item.screenPos.x - 1.0f);
            float y = Gui::FloorAlignToScreenPixel(item.screenPos.y);
            blitNineSlice(textures, *pSprite, x, y, m_width + 4, 22, 3);
        }

        t.voidBeginAndEndCalls(false);
        t.draw(m_materials.ui_textured);


        // 0.12.1 got rid of the batching
        // in our case I don't know if we can do it since renderGuiItem does matrix translations
        //t.begin();
        //t.voidBeginAndEndCalls(true);

        for (size_t i = 0; i < items.size(); i++)
        {
            const GridItem& item = items[i];
            const CItem& cItem = *cItems[item.id];

            float x = Gui::FloorAlignToScreenPixel((m_itemRect.w + item.screenPos.x) - 16.0f);
            float y = Gui::FloorAlignToScreenPixel(item.screenPos.y + 2.0f);
            ItemRenderer::singleton().renderGuiItem(m_minecraft, *cItem.pItemStack, x, y);
        }

        //t.voidBeginAndEndCalls(false);
        //t.draw();

        // just a guess, since we can't easily tell how many vertices a string of text will be comprised of
        /*t.begin(200 * items.size());
        t.voidBeginAndEndCalls(true);*/

        for (size_t i = 0; i < items.size(); i++)
        {
            const GridItem& item = items[i];
            const CItem& cItem = *cItems[item.id];
            std::string countStr = Util::toString(cItem.count);
            int xOffs = item.screenPos.x - 1.0f;
            int yOffs = item.screenPos.y;
            int x, y;

            if (cItem.maxCraftCount > 0)
            {
                x = Gui::FloorAlignToScreenPixel(xOffs + 2.0f);
                y = Gui::FloorAlignToScreenPixel(yOffs + 6.0f);
                font.drawShadow(cItem.name, x, y, 0xFFF0F0F0);

                {
                    MatrixStack::Ref matrix = MatrixStack::World.push();
                    matrix->scale(Vec3(0.66667f, 0.66667f, 1.0f));

                    x = Gui::FloorAlignToScreenPixel((((float)m_itemRect.w + xOffs) - (float)(4 * countStr.size())) * 1.5f);
                    y = Gui::FloorAlignToScreenPixel((((float)m_itemRect.h + yOffs) - 8.0f) * 1.5f);
                    font.drawShadow(countStr, x, y, 0xFFF0F0F0);
                }
            }
            else
            {
                x = Gui::FloorAlignToScreenPixel(xOffs + 3.0f);
                y = Gui::FloorAlignToScreenPixel(yOffs + 7.0f);
                font.draw(cItem.name, x, y, 0xC0AAAAAA);

                x = Gui::FloorAlignToScreenPixel(xOffs + 2.0f);
                y = Gui::FloorAlignToScreenPixel(yOffs + 6.0f);
                font.draw(cItem.name, x, y, 0xC0635558);

                {
                    MatrixStack::Ref matrix = MatrixStack::World.push();
                    matrix->scale(Vec3(0.66667f, 0.66667f, 1.0f));

                    x = Gui::FloorAlignToScreenPixel((((float)m_itemRect.w + xOffs) - (float)(4 * countStr.size())) * 1.5f);
                    y = Gui::FloorAlignToScreenPixel((((float)m_itemRect.h + yOffs) - 8.0f) * 1.5f);
                    font.draw(countStr, x, y, 0xC0635558);
                }
            }
        }

        /*t.voidBeginAndEndCalls(false);
        t.draw(font.m_materials.ui_text);*/

        if (m_bVertical)
        {
            fillGradient(
                m_xPos,
                m_yPos,
                m_xPos + m_width,
                m_yPos + 28,
                0xBB000000,
                Color::NIL);
            fillGradient(
                m_xPos,
                m_yPos + m_height - 28,
                m_xPos + m_width,
                m_yPos + m_height,
                Color::NIL,
                0xBB000000);
        }
        else
        {
            fillHorizontalGradient(
                m_xPos,
                m_yPos,
                m_xPos + 28,
                m_yPos + m_height,
                0xBB000000,
                Color::NIL);
            fillHorizontalGradient(
                m_width + m_xPos - 28,
                m_yPos,
                m_xPos + m_width,
                m_yPos + m_height,
                Color::NIL,
                0xBB000000);
        }
    }

    _drawScrollBar(m_scrollBarH);
    _drawScrollBar(m_scrollBarV);
}

void ItemPane::onSelect(int id, bool isSelected)
{
    if (isSelected)
        m_callback.onItemSelected(*this, id);
}

void ItemPane::setPosition(const IntRectangle& areaRect, int bottom, int screenHeight)
{
    ScrollingPane::setPosition(
        areaRect,
        m_bVertical ? IntRectangle(0, 0, areaRect.w, 22) : IntRectangle(0, 0, 32, areaRect.h),
        Gui::GuiScale
    );

    m_screenHeight = screenHeight;

    m_area.left -= 4.0f;
    m_area.right += 4.0f;
    m_area.top = 0.0f;
    m_area.bottom = bottom;
}
