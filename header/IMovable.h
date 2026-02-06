#pragma once
#include <memory>

/// <summary>
/// 移動クラスのインターフェイス
/// </summary>
class IMovable
{
public:
	virtual ~IMovable() = default;
	virtual bool Move(int moveDistanceX, int moveDistanceY) = 0;
};

