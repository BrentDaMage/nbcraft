#pragma once

#include "ImageButton.hpp"

// @TODO: does this even really need to inherit ImageButton?
class CraftButton_Pocket : public ImageButton
{
public:
	CraftButton_Pocket();

public:
	void renderBg(Minecraft*, const MenuPointer& pointer) override;
};

