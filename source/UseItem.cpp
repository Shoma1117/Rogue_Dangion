#include "UseItem.h"

UseItem::UseItem(std::shared_ptr<Inventory> inventory)
	:useFrame(25)
	,useCounter(0)
	,inventory(inventory)
{

}

bool UseItem::Use(int inventoryIndex)
{
	++useCounter;

	if (useCounter == useFrame)
	{
		//indexと一致したアイテムを使う
		int i = 0;
		auto& list = inventory->GetList();
		for (auto itr = list.begin(); itr != list.end(); ++itr)
		{
			if (i == inventoryIndex)
			{
				(*itr)->UseItem();

				//使ったら消す
				list.erase(itr);

				break;
			}
			++i;
		}

		useCounter = 0;

		return true;
	}
	else
	{
		return false;
	}
}