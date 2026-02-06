#pragma once
#include <Dxlib.h>
#include <memory>

/// <summary>
/// 分割画像クラス
/// </summary>
class DivTexture
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="handle"></param>
	DivTexture(int allChipNum, int size)
		:allChipNum(allChipNum)
		,handle(std::make_shared<int[]>(allChipNum))
		,width(size)
		,height(size)
	{
		
	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	~DivTexture()
	{
		//メモリ解放
		for (int i = 0; i <= allChipNum; ++i)
		{
			DeleteGraph(handle.get()[i]);
		}
	}

	//ゲッター
	std::shared_ptr<int[]> GetHandle()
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
	std::shared_ptr<int[]> handle;
	int width;
	int height;
	int allChipNum;
};