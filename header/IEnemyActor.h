#pragma once
#include "Character.h"

class IEnemyActor : public Character, public std::enable_shared_from_this<IEnemyActor>
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	IEnemyActor()
		:drawPointX(0)
		,drawPointY(0)
		,seachRange(10)
	{

	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~IEnemyActor() = default;

	/// <summary>
	/// セッター
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	void SetDrawPoint(int x, int y)
	{
		drawPointX = x;
		drawPointY = y;
	}

	inline int GetSeachRange() const
	{
		return seachRange;
	}

protected:
	/// <summary>
	/// 描画上の座標
	/// </summary>
	int drawPointX, drawPointY;

	/// <summary>
	/// プレイヤーを発見する範囲
	/// </summary>
	int seachRange;
};