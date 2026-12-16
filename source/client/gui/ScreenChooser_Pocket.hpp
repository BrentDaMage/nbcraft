#pragma once

#include "ScreenChooser.hpp"

class ScreenChooser_Pocket : public ScreenChooser
{
public:
    ScreenChooser_Pocket(Minecraft*);
    ~ScreenChooser_Pocket();

public:
    void pushStartScreen() override;
    void pushInventoryScreen(Player*) override;
    void pushPlayerCraftingScreen(Player*) override;
    void pushCreativeScreen(Player*) override;
    void pushCraftingScreen(Player*, const TilePos&) override;
};
