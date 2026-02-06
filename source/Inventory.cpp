#include "Inventory.h"

Inventory::Inventory()
	:inventoryMax(10)
{

}

void Inventory::AddItem(std::shared_ptr<InventoryItem> item)
{
	inventoryItems.push_back(item);
}

bool Inventory::IsInventoryFull()
{
	return inventoryItems.size() == inventoryMax ? true : false;
}