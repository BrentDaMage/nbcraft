#include "ScreenChooser_Pocket.hpp"
#include "client/app/Minecraft.hpp"

#include "screens/StartMenuScreen_Pocket.hpp"
#include "screens/inventory/CraftingScreen_Pocket.hpp"
#include "screens/inventory/InventoryScreen_Pocket.hpp"

ScreenChooser_Pocket::ScreenChooser_Pocket(Minecraft* mc) : ScreenChooser(mc, UI_POCKET)
{
}

ScreenChooser_Pocket::~ScreenChooser_Pocket()
{
}

void ScreenChooser_Pocket::pushStartScreen()
{
	m_pMinecraft->setScreen(new StartMenuScreen_Pocket);
}

void ScreenChooser_Pocket::pushInventoryScreen(Player* player)
{
	m_pMinecraft->setScreen(new InventoryScreen_Pocket(player));
}

void ScreenChooser_Pocket::pushPlayerCraftingScreen(Player* player)
{
	m_pMinecraft->setScreen(new CraftingScreen_Pocket(*player->m_pInventory, 2, 2));
}

void ScreenChooser_Pocket::pushCreativeScreen(Player* player)
{
	m_pMinecraft->setScreen(new InventoryScreen_Pocket(player));
}

void ScreenChooser_Pocket::pushCraftingScreen(Player* player, const TilePos& tilePos)
{
	m_pMinecraft->setScreen(new CraftingScreen_Pocket(*player->m_pInventory, 3, 3));
}
