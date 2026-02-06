#pragma once
#include <Dxlib.h>

/// <summary>
/// 画像クラス
/// </summary>
class Texture
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="handle"></param>
	Texture(int handle)
		:handle(handle)
	{
		GetGraphSize(handle, &width, &height);
	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Texture()
	{
		//メモリ解放
		DeleteGraph(handle);
	}

	//ゲッター
	inline int GetHandle()
	{
		return handle;
	}

	inline int GetWidth()
	{
		return width;
	}

	inline int GetHeight()
	{
		return height;
	}

private:
	int handle;
	int width;
	int height;
};