#pragma once
#include <memory>
#include "Texture.h"
#include "ItemData.h"

class InventoryItem
{
public:
	InventoryItem() = default;
	virtual ~InventoryItem() = default;

	/// <summary>
	/// 描画
	/// </summary>
	/// <param name="x1"></param>
	/// <param name="y1"></param>
	/// <param name="x2"></param>
	/// <param name="y2"></param>
	virtual void Draw(int x1, int y1, int x2, int y2) = 0;

	/// <summary>
	/// アイテムを使う
	/// </summary>
	virtual void UseItem() = 0;

protected:
	/// <summary>
	/// アイテムデータ
	/// </summary>
	ItemData itemData;

	/// <summary>
	/// 画像ハンドル
	/// </summary>
	std::shared_ptr<Texture> graphicHandle;
};