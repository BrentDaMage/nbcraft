#pragma once

#include "../Screen.hpp"
#include "client/gui/components/Button.hpp"

class CreditsScreen : public Screen
{
public:
	CreditsScreen(Screen* parent);
	~CreditsScreen();

private:
	void _initCreditsText();

protected:
	void _setupPositions() override;
	void _buttonClicked(Button* pButton) override;

public:
	void init() override;
	bool isInGameScreen() const override { return true; }
	void handleUserAction(const ActionInfo&) override;
	void tick() override;
	void render(float f) override;
	bool handleBackEvent(bool b) override;

private:
	Screen* m_pParent;
	std::vector<std::string> m_credits;

public:
	Button m_btnBack;
};
