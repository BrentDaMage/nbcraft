#include "PauseScreen_Console.hpp"
#include "client/locale/Language.hpp"
#include "client/renderer/LogoRenderer.hpp"

PauseScreen_Console::PauseScreen_Console() :
	m_btnResume(Language::get("pauseMenu.resume")),
	m_btnHelpAndOptions(Language::get("mainMenu.helpAndOptions")),
	m_btnLeaderboards(Language::get("mainMenu.leaderboards")),
	m_btnAchievements(Language::get("mainMenu.achievements")),
	m_btnSaveGame(Language::get("pauseMenu.saveGame")),
	m_btnExitGame(Language::get("mainMenu.exitGame"))
{
	m_bDeletePrevious = false;
	m_btnLeaderboards.setEnabled(false);
	m_btnAchievements.setEnabled(false);

	m_screenType = SCREEN_SPECIFIC;
	m_uiTheme = UI_CONSOLE;
}

void PauseScreen_Console::_setupPositions()
{
	constexpr int buttonsWidth = 400;
	constexpr int buttonsHeight = 40;
	constexpr int ySpacing = 50;
	int y = m_height / 3 + 10;

	const GuiElementList& buttons = _getElementsByType(GuiElement::TYPE_BUTTON);

	for (size_t i = 0; i < buttons.size(); ++i)
	{
		Button& btn = dynamic_cast<Button&>(*buttons[i]);

		btn.m_width = buttonsWidth;
		btn.m_height = buttonsHeight;
		btn.m_xPos = (m_width - btn.m_width) / 2;
		btn.m_yPos = y + ySpacing * i;
	}
}

void PauseScreen_Console::_buttonClicked(Button* btn)
{
	if (btn->getId() == m_btnResume.getId())
		m_pMinecraft->resumeGame();
	else if (btn->getId() == m_btnHelpAndOptions.getId())
		m_pMinecraft->getScreenChooser()->pushOptionsScreen(this);
	else if (btn->getId() == m_btnSaveGame.getId())
		m_pMinecraft->m_pLevel->saveGame(); // Minecraft auto-saves automatically when we hit the pause screen
	else if (btn->getId() == m_btnExitGame.getId())
		m_pMinecraft->leaveGame(false);
}

void PauseScreen_Console::init()
{
	_addElement(m_btnResume);
	_addElement(m_btnHelpAndOptions);
	_addElement(m_btnLeaderboards);
	_addElement(m_btnAchievements);
	_addElement(m_btnSaveGame);
	_addElement(m_btnExitGame);
}

void PauseScreen_Console::render(float f)
{
	renderBackground();
	LogoRenderer::singleton().render(f);
	Screen::render(f);
}

bool PauseScreen_Console::validate(Minecraft* mc)
{
	if (mc->getOptions()->getUiTheme() != UI_CONSOLE)
	{
		mc->getScreenChooser()->pushPauseScreen();
		return false;
	}
	return true;
}
