#pragma once
#include <memory>
#include <string>
#include "Texture.h"
#include "GameObject.h"
#include "InventoryItem.h"
#include "ItemData.h"

/// <summary>
/// フィールド上に落ちている状態のアイテム
/// 拾われるとインベントリにアイテムを追加する
/// </summary>
class FieldItem : public GameObject
{
public:
	FieldItem() = default;
	virtual ~FieldItem() = default;

	/// <summary>
	/// インベントリにアイテムを追加
	/// </summary>
	/// <returns></returns>
	virtual std::shared_ptr<InventoryItem> AddInventoryItem() = 0;

	/// <summary>
	/// 出現させる
	/// </summary>
	virtual void Spawn() = 0;

	/// <summary>
	/// 描画
	/// </summary>
	virtual void Draw() = 0;

	/// <summary>
	/// アイテム名取得
	/// </summary>
	/// <returns></returns>
	inline std::string GetItemName()
	{
		return itemData.name;
	}

protected:
	/// <summary>
	/// 画像ハンドル
	/// </summary>
	std::shared_ptr<Texture> graphicHandle;

	/// <summary>
	/// アイテムデータ
	/// </summary>
	ItemData itemData;
};