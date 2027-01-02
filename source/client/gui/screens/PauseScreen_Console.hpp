#pragma once

#include "../Screen.hpp"
#include "client/gui/components/Button.hpp"

class PauseScreen_Console : public Screen
{
public:
	PauseScreen_Console();

protected:
	void _setupPositions() override;
	void _buttonClicked(Button*) override;

public:
	void init() override;
	void render(float) override;
	bool validate(Minecraft*) override;

private:
	Button m_btnResume;
	Button m_btnHelpAndOptions;
	Button m_btnLeaderboards;
	Button m_btnAchievements;
	Button m_btnSaveGame;
	Button m_btnExitGame;
};
