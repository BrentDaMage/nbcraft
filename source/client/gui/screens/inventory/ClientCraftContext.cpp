#include "ClientCraftContext.hpp"
#include "client/gui/screens/inventory/ContainerScreen.hpp"

bool ClientCraftContext::craft(const Recipe& recipe)
{
	Minecraft& mc = Minecraft::singleton();
	SoundEngine& soundEngine = *mc.m_pSoundEngine;

	if (CraftContext::craft(recipe)) 
	{
		soundEngine.playUI("random.pop");
		return true;
	}
	else
		soundEngine.playUI(C_SOUND_UI_CRAFTFAIL);

	return false;
}

void ClientCraftContext::setWarning(int id, bool warning)
{
	slotDisplays->at(id).isWarning = warning;
}
