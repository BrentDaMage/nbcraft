/********************************************************************
	Minecraft: Pocket Edition - Decompilation Project
	Copyright (C) 2023 iProgramInCpp
	
	The following code is licensed under the BSD 1 clause license.
	SPDX-License-Identifier: BSD-1-Clause
 ********************************************************************/

#include "PauseScreen.hpp"
#include "server/ServerSideNetworkHandler.hpp"
#include "client/renderer/LogoRenderer.hpp"

//#define SHOW_LAN_BUTTON

PauseScreen::PauseScreen() :
	m_btnBack("Back to game"),
	m_btnQuit("Quit to title"),
	m_btnQuitAndCopy("Quit and copy map"),
	m_btnVisible("")
#ifdef ENH_ADD_OPTIONS_PAUSE
	, m_btnOptions("Options")
#endif
{
}

void PauseScreen::_setupPositions()
{
	constexpr int buttonsWidth = 160;
	constexpr int buttonsHeight = 25;
	constexpr int y = 48;

	const GuiElementList& buttons = _getElementsByType(GuiElement::TYPE_BUTTON);

	int ySpacing = buttonsHeight + 7;
	bool cramped = m_height < y + ySpacing * int(buttons.size()) + 5; // also add some padding
	if (cramped)
		ySpacing = buttonsHeight + 1;

	for (size_t i = 0; i < buttons.size(); ++i)
	{
		Button& btn = dynamic_cast<Button&>(*buttons[i]);

		btn.m_width = buttonsWidth;
		btn.m_height = buttonsHeight;
		btn.m_xPos = (m_width - btn.m_width) / 2;
		btn.m_yPos = y + ySpacing * i;
	}
}

void PauseScreen::_buttonClicked(Button* pButton)
{
	if (pButton->getId() == m_btnBack.getId())
		m_pMinecraft->resumeGame();

	if (pButton->getId() == m_btnQuit.getId())
		m_pMinecraft->leaveGame(false);

	if (pButton->getId() == m_btnQuitAndCopy.getId())
		m_pMinecraft->leaveGame(true);

#ifdef SHOW_LAN_BUTTON
	if (pButton->getId() == m_btnVisible.getId())
	{
		if (m_pMinecraft->m_pRakNetInstance && m_pMinecraft->m_pRakNetInstance->m_bIsHost)
		{
			ServerSideNetworkHandler* pSSNH = (ServerSideNetworkHandler*)m_pMinecraft->m_pNetEventCallback;
			pSSNH->allowIncomingConnections(!pSSNH->m_bAllowIncoming);

			updateServerVisibilityText();
		}
	}
#endif

#ifdef ENH_ADD_OPTIONS_PAUSE
	if (pButton->getId() == m_btnOptions.getId())
	{
		m_pMinecraft->getScreenChooser()->pushOptionsScreen(this);
	}
#endif
}

void PauseScreen::init()
{
	_addElement(m_btnBack);
#ifdef ENH_ADD_OPTIONS_PAUSE
	_addElement(m_btnOptions);
#endif

#ifdef SHOW_LAN_BUTTON
	bool bAddVisibleButton = m_pMinecraft->m_pRakNetInstance && m_pMinecraft->m_pRakNetInstance->m_bIsHost;
	if (bAddVisibleButton)
	{
		updateServerVisibilityText();
		_addElement(m_btnVisible);
	}
#endif

	_addElement(m_btnQuit);

#ifdef SHOW_LAN_BUTTON
#ifndef FEATURE_NETWORKING
	m_btnVisible.setEnabled(false);
#endif
#endif
}

void PauseScreen::updateServerVisibilityText()
{
	if (!m_pMinecraft->m_pRakNetInstance) return;
	if (!m_pMinecraft->m_pRakNetInstance->m_bIsHost) return;

	ServerSideNetworkHandler* pSSNH = (ServerSideNetworkHandler*)m_pMinecraft->m_pNetEventCallback;

	if (pSSNH->m_bAllowIncoming)
		m_btnVisible.setMessage("Server is visible");
	else
		m_btnVisible.setMessage("Server is invisible");
}

void PauseScreen::render(float f)
{
	renderBackground();

	drawCenteredString(*m_pFont, "Game menu", m_width / 2, 24, 0xFFFFFF);

	Screen::render(f);
}

bool PauseScreen::validate(Minecraft* mc)
{
	if (mc->getOptions()->getUiTheme() == UI_CONSOLE)
	{
		mc->getScreenChooser()->pushPauseScreen();
		return false;
	}
	return true;
}
