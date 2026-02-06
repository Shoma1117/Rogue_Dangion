#pragma once
#include <memory>
#include "UiBase.h"
#include "Inventory.h"

class ItemSlot : public UIBase
{
public:
	ItemSlot(std::shared_ptr<Inventory> inventory);
	~ItemSlot() = default;

	void Draw() override;

private:
	/// <summary>
	/// インベントリ管理クラス
	/// </summary>
	std::shared_ptr<Inventory> inventory;

	/// <summary>
	/// スロット一マスの大きさ
	/// </summary>
	const int slotSize;

	/// <summary>
	/// スロットの一番目のX座標
	/// </summary>
	const int slotStartPosX;

	/// <summary>
	/// スロットの一番目のY座標
	/// </summary>
	const int slotStartPosY;
};