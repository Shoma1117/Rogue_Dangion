#pragma once
#include <memory>
#include <vector>
#include "TextureManager.h"
#include "Direction.h"

//前方宣言
class Player;
class IMapCreatable;

/// <summary>
/// マップチップの見た目
/// </summary>
enum class mapChipLooks
{
	Tile,
	wall,
	stairs
};

class Map
{
public:
	Map();
	~Map() = default;

	/// <summary>
	/// 描画
	/// </summary>
	void Draw(std::shared_ptr<Player>);

	/// <summary>
	/// マップ生成
	/// </summary>
	/// <returns></returns>
	void CreateMap();

	/// <summary>
	/// 移動先が移動可能か
	/// </summary>
	/// <param name="currntPosX"></param>
	/// <param name="currentPosY"></param>
	/// <param name="currentDirection"></param>
	/// <returns></returns>
	bool IsMoveOk(int currntPosX, int currentPosY, Direction moveDirection);

	/// <summary>
	/// 指定の座標に階段があるかチェック
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns></returns>
	bool IsStairs(int x, int y);

	/// <summary>
	/// 元の位置を移動可能にし、移動先の位置を移動不可にする
	/// </summary>
	/// <param name="currentPosX"></param>
	/// <param name="currentPosY"></param>
	/// <param name="currentDiection"></param>
	void SetDestinationCollison(int currentPosX, int currentPosY, Direction currentDiection);

	/// <summary>
	/// 指定した座標の当たり判定を消す
	/// </summary>
	/// <param name="posX"></param>
	/// <param name="posX"></param>
	void ClearCollision(int posX, int posY);

	//ゲッター
	inline int GetMapHeight() const
	{
		return mapHeight;
	}

	inline int GetMapWidth() const
	{
		return mapWidth;
	}

	inline int GetMapChipSize() const
	{
		return mapChipSize;
	}

	inline int GetMapDrawPointX() const
	{
		return mapDrawPointX;
	}

	inline int GetMapDrawPointY() const
	{
		return mapDrawPointY;
	}

	inline int GetDrawMapChipNumY() const
	{
		return drawMapChipNumY;
	}

	inline int GetDrawMapChipNumX() const
	{
		return drawMapChipNumX;
	}

private:
	/// <summary>
	/// マップの幅
	/// </summary>
	const int mapHeight;
	const int mapWidth;

	/// <summary>
	/// マップの一マスのサイズ
	/// </summary>
	const int mapChipSize;

	/// <summary>
	/// 描画する左上の座標
	/// </summary>
	int mapDrawPointX;
	int mapDrawPointY;

	/// <summary>
	/// 描画するマップチップの数
	/// </summary>
	int drawMapChipNumX;
	int drawMapChipNumY;

	/// <summary>
	/// 画像ハンドル
	/// </summary>
	std::shared_ptr<DivTexture> divTexture;
	
	/// <summary>
	/// マップの見た目データ
	/// </summary>
	std::vector<std::vector<mapChipLooks>> mapData;

	/// <summary>
	/// 当たり判定
	/// </summary>
	std::vector<std::vector<bool>> mapCollision;
	
	/// <summary>
	/// マップ生成クラス
	/// </summary>
	std::shared_ptr<IMapCreatable> mapCreator;
};