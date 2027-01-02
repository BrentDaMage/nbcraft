/********************************************************************
	Minecraft: Pocket Edition - Decompilation Project
	Copyright (C) 2023 iProgramInCpp
	
	The following code is licensed under the BSD 1 clause license.
	SPDX-License-Identifier: BSD-1-Clause
 ********************************************************************/

#pragma once

#include "../Screen.hpp"
#include "client/gui/components/Button.hpp"

class PauseScreen : public Screen
{
public:
	PauseScreen();

protected:
	void _setupPositions() override;
	void _buttonClicked(Button*) override;

public:
	void init() override;
	void render(float f) override;
	bool validate(Minecraft*) override;
	
public:
	void updateServerVisibilityText();

private:
	Button m_btnBack;
	Button m_btnQuit;
	Button m_btnQuitAndCopy;
	Button m_btnVisible;

#ifdef ENH_ADD_OPTIONS_PAUSE
	Button m_btnOptions;
#endif
};

