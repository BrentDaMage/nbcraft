/********************************************************************
	Minecraft: Pocket Edition - Decompilation Project
	Copyright (C) 2023 iProgramInCpp
	
	The following code is licensed under the BSD 1 clause license.
	SPDX-License-Identifier: BSD-1-Clause
 ********************************************************************/

#pragma once

#include "RolledSelectionList.hpp"

class WorldSelectionList : public RolledSelectionList
{
public:
	WorldSelectionList(Minecraft*);

	bool capXPosition() override;
	void tick() override;
	int getNumberOfItems() override;
	void selectItem(int, bool) override;
	bool isSelectedItem(int) override;
	float getPos(float) override;
	void touched() override;
	void renderItem(int, int, int, int, Tesselator&) override;
	void renderBackground() override;

	void setPositions(int width, int height);
	void commit();
	void stepLeft();
	void stepRight();
	void tweenInited();

public:
	float field_54;
	float field_58;
	float field_5C;
	float field_60;
	int m_selectedIndex;
	std::vector<LevelSummary> m_items;
	std::vector<std::vector<std::string> > m_vvs;
	std::vector<std::string> m_previewImages;
	bool field_90;
	LevelSummary m_levelSummary;
	int field_D8;
};

