#pragma once

/// <summary>
/// ゲームオブジェクト基底クラス
/// </summary>
class GameObject
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	GameObject()
		:x(0)
		,y(0)
	{

	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~GameObject() = default;

	//ゲッター
	inline int	GetPosX() const
	{
		return x;
	}

	inline int	GetPosY() const
	{
		return y;
	}

	//セッター
	inline void	SetPosX(int posX)
	{
		x = posX;
	}

	inline void	SetPosY(int posY)
	{
		y = posY;
	}

protected:
	/// <summary>
	/// 座標
	/// </summary>
	int x, y;
};