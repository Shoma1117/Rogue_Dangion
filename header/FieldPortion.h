#pragma once
#include "FieldItem.h"
#include "Map.h"
#include "Player.h"

class FieldPortion : public FieldItem
{
public:
	FieldPortion(std::shared_ptr<Map> map
				,std::shared_ptr<Player> player
				,ItemData data);
	~FieldPortion() = default;

	/// <summary>
	/// インベントリにアイテムを追加
	/// </summary>
	/// <returns></returns>
	std::shared_ptr<InventoryItem> AddInventoryItem() override;

	/// <summary>
	/// 出現させる
	/// </summary>
	void Spawn() override;

	/// <summary>
	/// 描画
	/// </summary>
	void Draw() override;

private:
	std::shared_ptr<Map> map;

	std::shared_ptr<Player> player;
};