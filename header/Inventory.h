#pragma once
#include <memory>
#include <list>
#include "InventoryItem.h"

class Inventory
{
public:
	Inventory();
	~Inventory() = default;

	/// <summary>
	/// インベントリにアイテムを追加
	/// </summary>
	/// <param name="item"></param>
	void AddItem(std::shared_ptr<InventoryItem> item);

	/// <summary>
	/// インベントリがいっぱいか確認する
	/// </summary>
	/// <returns>
	/// true = いっぱい
	/// false = 空きあり
	/// </returns>
	bool IsInventoryFull();

	inline int GetInvectoryMax() const
	{
		return inventoryMax;
	}

	inline std::list<std::shared_ptr<InventoryItem>>& GetList()
	{
		return inventoryItems;
	}

private:
	std::list<std::shared_ptr<InventoryItem>> inventoryItems;

	/// <summary>
	/// インベントリの最大
	/// </summary>
	const int inventoryMax;
};