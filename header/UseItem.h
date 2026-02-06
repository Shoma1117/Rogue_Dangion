#pragma once
#include <memory>
#include "IItemUsable.h"
#include "Inventory.h"

class UseItem : public IItemUsable
{
public:
	UseItem(std::shared_ptr<Inventory> inventory);
	~UseItem() = default;

	bool Use(int inventoryIndex) override;

private:
	/// <summary>
	/// 使用を開始してからの経過フレーム
	/// </summary>
	int useCounter;

	/// <summary>
	/// 使用にかかる時間
	/// </summary>
	const int useFrame;

	/// <summary>
	/// インベントリ
	/// </summary>
	std::shared_ptr<Inventory> inventory;
};