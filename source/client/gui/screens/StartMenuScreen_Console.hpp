#pragma once

#include "../Screen.hpp"
#include "client/gui/components/Button.hpp"

class StartMenuScreen_Console : public Screen
{
public:
	StartMenuScreen_Console();

protected:
	void _setupPositions() override;
	void _buttonClicked(Button*) override;

public:
	void init() override;
	void render(float) override;
	bool validate(Minecraft*) override;

private:
	Button m_btnPlayGame;
	Button m_btnLeaderboards;
	Button m_btnAchievements;
	Button m_btnHelpAndOptions;
	Button m_btnDownload;
	Button m_btnExitGame;
	std::string m_splash;
};
