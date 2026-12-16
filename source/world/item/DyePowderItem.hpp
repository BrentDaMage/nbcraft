#pragma once

#include "Item.hpp"

class DyePowderItem : public Item
{
public:
    DyePowderItem(int);

public:
	int getIcon(const ItemStack* itemStack = nullptr, int layer = 0) const override;
	std::string getDescriptionId() const override;
	std::string getDescriptionId(const ItemStack&) const override;
	bool useOn(ItemStack&, Player&, const TilePos& pos, Facing::Name face) const override;
	void interactEnemy(ItemStack&, Mob&) const override;
};