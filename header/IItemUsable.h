#pragma once

/// <summary>
/// アイテムを使用するクラス
/// </summary>
class IItemUsable
{
public:
	virtual ~IItemUsable() = default;

	/// <summary>
	/// アイテムを使用
	/// </summary>
	/// <param name="item">インベントリの添え字</param>
	/// <returns></returns>
	virtual bool Use(int inventoryIndex) = 0;
};
