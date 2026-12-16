#pragma once

#include "Button.hpp"

class CraftButton_Pocket : public Button
{
public:
	CraftButton_Pocket();

public:
	void renderBg(Minecraft*, const MenuPointer& pointer) override;
};

