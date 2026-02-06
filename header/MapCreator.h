#pragma once
#include "Map.h"
#include <vector>
#include <memory>

/// <summary>
/// マップ生成クラスのインターフェイス
/// </summary>
class IMapCreatable
{
public:
	virtual ~IMapCreatable() = default;

	/// <summary>
	/// マップ作製関数
	/// </summary>
	/// <returns>作成したマップの二次元配列</returns>
	virtual std::vector<std::vector<mapChipLooks>> CreateMap() = 0;
};

class MapCreator : public IMapCreatable
{
public:
	MapCreator(Map* map);
	~MapCreator() = default;

	std::vector<std::vector<mapChipLooks>> CreateMap() override;

private:
	/// <summary>
	/// マップの初期化
	/// </summary>
	void Init();

	/// <summary>
	/// 部屋数の追加
	/// </summary>
	void AddRoom();

	/// <summary>
	/// 分割線生成
	/// </summary>
	void CreateLine();

	/// <summary>
	/// 部屋を生成
	/// </summary>
	void CreateRoom();

	/// <summary>
	/// 通路を生成
	/// </summary>
	void CreatRoad();

	/// <summary>
	/// 階段生成
	/// </summary>
	void CreatStairs();

private:
	//---------------------------------------------------------------
	//分割線関係

	/// <summary>
	/// 分割線の幅の最低
	/// </summary>
	int lineMinDirection;

	/// <summary>
	/// 分割線の距離の乱数幅
	/// </summary>
	int lineRandMaxDirection;

	/// <summary>
	/// 縦の分割線 verticalの略でver
	/// </summary>
	std::vector<int> verLine;

	/// <summary>
	/// 横の分割線 horizontalの略でhori
	/// </summary>
	std::vector<int> horiLine;

	//---------------------------------------------------------------
	//部屋関係

	/// <summary>
	/// 部屋の数
	/// </summary>
	int roomNum;

	/// <summary>
	/// 部屋の幅の最低値
	/// </summary>
	const int roomMinSize;

	/// <summary>
	/// 部屋の幅の乱数幅
	/// </summary>
	const int roomRandMax;

	/// <summary>
	/// 部屋の左上座標の乱数幅
	/// </summary>
	const int roomRandStartPos;

	/// <summary>
	/// 部屋の左上座標。firstがy、secondがx
	/// </summary>
	std::vector<std::pair<int, int>> roomStartPos;
	
	/// <summary>
	/// 部屋の右下座標。firstがy、secondがx
	/// </summary>
	std::vector<std::pair<int, int>> roomEndPos;

	//---------------------------------------------------------------
	//通路関係

	/// <summary>
	/// 上へ伸びる通路。firstがy、secondがx
	/// </summary>
	std::vector<std::pair<int, int>> upHoriRoadPos;

	/// <summary>
	/// 下に伸びる通路。firstがy、secondがx
	/// </summary>
	std::vector<std::pair<int, int>> lowHoriRoadPos;

	/// <summary>
	/// 左へ伸びる通路。firstがy、secondがx
	/// </summary>
	std::vector<std::pair<int, int>> leftVerRoadPos;

	/// <summary>
	/// 右へ伸びる通路。firstがy、secondがx
	/// </summary>
	std::vector<std::pair<int, int>> rightVerRoadPos;

	//---------------------------------------------------------------
	
	/// <summary>
	/// マップの横幅
	/// </summary>
	int mapWidht;

	/// <summary>
	/// マップの立幅
	/// </summary>
	int mapHeight;

	/// <summary>
	/// 作成するマップ
	/// </summary>
	std::vector<std::vector<mapChipLooks>> creatingMap;
};