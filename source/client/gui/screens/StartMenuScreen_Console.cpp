#include "StartMenuScreen_Console.hpp"
#include "client/locale/Language.hpp"
#include "client/renderer/LogoRenderer.hpp"
#include "client/resources/SplashManager.hpp"
#include "SelectWorldScreen_Console.hpp"

StartMenuScreen_Console::StartMenuScreen_Console() :
	m_btnPlayGame(Language::get("mainMenu.playGame")),
	m_btnLeaderboards(Language::get("mainMenu.leaderboards")),
	m_btnAchievements(Language::get("mainMenu.achievements")),
	m_btnHelpAndOptions(Language::get("mainMenu.helpAndOptions")),
	m_btnDownload(Language::get("mainMenu.download")),
	m_btnExitGame(Language::get("mainMenu.exitGame"))
{
	m_bDeletePrevious = false;
	m_btnLeaderboards.setEnabled(false);
	m_btnAchievements.setEnabled(false);
	m_btnDownload.setEnabled(false);

	m_screenType = SCREEN_SPECIFIC;
	m_uiTheme = UI_CONSOLE;

	m_splash = SplashManager::singleton().getSplash();
}

void StartMenuScreen_Console::_setupPositions()
{
	constexpr int buttonsWidth = 450;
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

void StartMenuScreen_Console::_buttonClicked(Button* btn)
{
	if (btn->getId() == m_btnPlayGame.getId())
	{
		m_pMinecraft->locateMultiplayer();
		m_pMinecraft->setScreen(new SelectWorldScreen_Console(m_pMinecraft, this));
	}
	else if (btn->getId() == m_btnHelpAndOptions.getId())
		m_pMinecraft->getScreenChooser()->pushOptionsScreen(this);
	else if (btn->getId() == m_btnExitGame.getId())
		m_pMinecraft->quit();
}

void StartMenuScreen_Console::init()
{
	_addElement(m_btnPlayGame);
	_addElement(m_btnLeaderboards);
	_addElement(m_btnAchievements);
	_addElement(m_btnHelpAndOptions);
	_addElement(m_btnDownload);
	_addElement(m_btnExitGame);
}

void StartMenuScreen_Console::render(float f)
{
	renderBackground();
	LogoRenderer::singleton().render(f);
	MatrixStack::Ref mtx = MatrixStack::World.push();

	int textWidth = m_pFont->width(m_splash);
	mtx->translate(Vec3(float(m_width) / 2.0f + 230.0f, 170.0f, 0.0f));
	mtx->rotate(-15.0f, Vec3::UNIT_Z);
	float timeMS = float(getTimeMs() % 1000) / 1000.0f;
	float scale = 1.8f - Mth::abs(0.1f * Mth::sin(2.0f * float(M_PI) * timeMS));
	scale = (scale * 100.0f) / (32.0f + textWidth) * 3;
	mtx->scale(scale);

	drawCenteredString(*m_pFont, m_splash, 0, -8, Color::YELLOW);
	mtx.release();
	Screen::render(f);
}

bool StartMenuScreen_Console::validate(Minecraft* mc)
{
	if (mc->getOptions()->getUiTheme() != UI_CONSOLE)
	{
		mc->getScreenChooser()->pushStartScreen();
		return false;
	}
	return true;
}
