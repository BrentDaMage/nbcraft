#pragma once

#include <map>
#include <vector>
#include "world/item/ItemStack.hpp"

class ItemPack
{
private:
	typedef std::map<int, ItemStack::Count> TheMap;

public:
	ItemStack::Count getCount(int id) const
	{
		TheMap::const_iterator it = m_idToCount.find(id);
		if (it != m_idToCount.end())
			return it->second;

		return 0;
	}

	ItemStack::Count getCount(const ItemStack& itemStack) const
	{
		return getCount(getIdForItemStack(itemStack));
	}

	ItemStack getItemStackForId(int id) const
	{
		int v2 = id + 256;
		int v3 = v2;

		if (v2 < 0)
			v3 += 0x1FF;

		return ItemStack(v3 >> 9, 1, (v2 & 0x1FF) - 256);
	}

	int getIdForItemStack(const ItemStack& itemStack) const;

	unsigned int getMaxMultipliesOf(const ItemPack& other) const
	{
		if (other.m_idToCount.empty())
			return 0;

		unsigned int result = 99;

		for (TheMap::const_iterator it = m_idToCount.begin(); it != m_idToCount.end(); it++)
		{
			int id = it->first;
			ItemStack::Count count = it->second;

			if (id <= 0)
				continue;

			TheMap::const_iterator itr = other.m_idToCount.find(id);
			if (itr == other.m_idToCount.end())
				return 0;

			if (count == 0)
				return 0;

			ItemStack::Count availableCount = itr->second;
			unsigned int multiples = availableCount / count;

			if (multiples == 0)
				return 0;

			result = Mth::Min(result, multiples);
		}

		return result;
	}

	size_t getItemStacks(std::vector<ItemStack>& result) const
	{
		size_t size = m_idToCount.size();
		if (result.size() < size)
			result.resize(size);

		size_t i = 0;
		for (TheMap::const_iterator it = m_idToCount.begin(); it != m_idToCount.end(); it++)
		{
			int id = it->first;
			ItemStack::Count count = it->second;

			result[i] = getItemStackForId(id);
			result[i].m_count = count;
			i++;
		}

		return size;
	}

	void add(const ItemStack& itemStack)
	{
		if (itemStack.isEmpty())
			return;

		int id = getIdForItemStack(itemStack);

		m_idToCount[id] += itemStack.m_count;
	}

private:
	TheMap m_idToCount;
};

