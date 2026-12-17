#include "CoalItem.hpp"

CoalItem::CoalItem(int id) : Item(id)
{
	m_maxDamage = 0;
	m_bStackedByData = true;

	setRealDescriptionId("item.coal.desc");
}

std::string CoalItem::getDescriptionId(const ItemStack& inst) const
{
	return (inst.getAuxValue() == 1) ? "item.charcoal" : "item.coal";
}
