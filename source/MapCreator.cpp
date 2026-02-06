#include "MapCreator.h"
#include "Map.h"
#include <algorithm>

MapCreator::MapCreator(Map* map)
	:lineMinDirection(8)
	,lineRandMaxDirection(3)
	,roomMinSize(3)
	,roomRandMax(5)
	,roomNum(0)
	,roomRandStartPos(2)
	,mapWidht(map->GetMapHeight())
	,mapHeight(map->GetMapWidth())
{
	//マップの配列確保
	creatingMap.resize(mapHeight);
	for (int i = 0; i < mapHeight; ++i)
	{
		creatingMap[i].resize(mapWidht);
		for (int j = 0; j < mapWidht; ++j)
		{
			//一面壁で埋めておく
			creatingMap[i][j] = mapChipLooks::wall;
		}
	}
}

void MapCreator::Init()
{
	for (int i = 0; i < mapHeight; ++i)
	{
		for (int j = 0; j < mapWidht; ++j)
		{
			creatingMap[i][j] = mapChipLooks::wall;
		}
	}

	verLine.clear();
	horiLine.clear();

	roomStartPos.clear();
	roomEndPos.clear();

	upHoriRoadPos.clear();
	lowHoriRoadPos.clear();

	leftVerRoadPos.clear();
	rightVerRoadPos.clear();

	roomNum = 0;
}

std::vector<std::vector<mapChipLooks>> MapCreator::CreateMap()
{
	Init();
	CreateLine();
	CreateRoom();
	CreatRoad();
	CreatStairs();

	return creatingMap;
}

void MapCreator::AddRoom()
{
	++roomNum;
}

void MapCreator::CreateLine()
{
	//縦線生成
	int vertical = 0;
	int verLineCount = 0;
	while (true)
	{
		vertical += GetRand(lineRandMaxDirection) + lineMinDirection;
		if (vertical >= mapWidht)
		{
			break;
		}
		else if (verLineCount == 2)
		{
			break;
		}

		verLine.push_back(vertical);
		++verLineCount;
	}

	//横線生成
	int horizontality = 0;
	int horiLineCount = 0;
	while (true)
	{
		horizontality += GetRand(lineRandMaxDirection) + lineMinDirection;
		if (horizontality >= mapHeight)
		{
			break;
		}
		else if (horiLineCount == 2)
		{
			break;
		}

		horiLine.push_back(horizontality);
		++horiLineCount;
	}
}

void MapCreator::CreateRoom()
{
	//部屋の座標を決定する

	//左上の部屋
	{
		//左上座標
		int upRoomPosY = 1 + GetRand(roomRandStartPos);
		int upRoomPosX = 1 + GetRand(roomRandStartPos);
		creatingMap[upRoomPosY][upRoomPosX] = mapChipLooks::Tile;
		roomStartPos.push_back(std::make_pair(upRoomPosY, upRoomPosX));

		//右下座標
		int lowRoomPosY = upRoomPosY + roomMinSize + GetRand(roomRandMax);
		while (lowRoomPosY >= horiLine[0] - 1)
		{
			--lowRoomPosY;
		}

		int lowRoomPosX = upRoomPosX + roomMinSize + GetRand(roomRandMax);
		while (lowRoomPosX >= verLine[0] - 1)
		{
			--lowRoomPosX;
		}

		creatingMap[lowRoomPosY][lowRoomPosX] = mapChipLooks::Tile;
		roomEndPos.push_back(std::make_pair(lowRoomPosY, lowRoomPosX));
		AddRoom();
	}

	for (int i = 0; i < verLine.size(); ++i)
	{
		//最上段の部屋
		//左上の座標を決める
		int upRoomPosY = 1 + GetRand(roomRandStartPos);
		int upRoomPosX = verLine[i] + GetRand(roomRandStartPos) + 2;
		creatingMap[upRoomPosY][upRoomPosX] = mapChipLooks::Tile;
		roomStartPos.push_back(std::make_pair(upRoomPosY, upRoomPosX));

		//左上の座標をもとに右下の座標を決める
		{
			int lowRoomPosY = upRoomPosY + roomMinSize + GetRand(roomRandMax);
			while (lowRoomPosY >= mapHeight - 1 || lowRoomPosY >= horiLine[0] - 1)
			{
				--lowRoomPosY;
			}

			int lowRoomPosX = upRoomPosX + roomMinSize + GetRand(roomRandMax);

			//分割線やマップ外だった場合補正する
			int maxPosX = mapWidht - 1;
			if (i + 1 < verLine.size())
			{
				maxPosX = verLine[i + 1] - 1;
			}

			while (maxPosX <= lowRoomPosX)
			{
				--lowRoomPosX;
			}

			creatingMap[lowRoomPosY][lowRoomPosX] = mapChipLooks::Tile;
			roomEndPos.push_back(std::make_pair(lowRoomPosY, lowRoomPosX));
			AddRoom();
		}

		//左の部屋
		int leftRoomPosY = horiLine[i] + GetRand(roomRandStartPos) + 2;
		int leftRoomPosX = 1 + GetRand(roomRandStartPos);
		creatingMap[leftRoomPosY][leftRoomPosX] = mapChipLooks::Tile;
		roomStartPos.push_back(std::make_pair(leftRoomPosY, leftRoomPosX));

		//右下の座標を決める
		{
			//Y座標
			int lowRoomPosY = leftRoomPosY + roomMinSize + GetRand(roomRandMax);

			int maxPosY = mapHeight - 1;
			if (i + 1 < horiLine.size())
			{
				maxPosY = horiLine[i + 1] - 1;
			}

			//補正する
			while (maxPosY <= lowRoomPosY)
			{
				--lowRoomPosY;
			}

			//X座標
			int lowRoomPosX = leftRoomPosX + roomMinSize + GetRand(roomRandMax);
			while (lowRoomPosX >= mapWidht - 1 || lowRoomPosX >= verLine[0] - 1)
			{
				--lowRoomPosX;
			}

			creatingMap[lowRoomPosY][lowRoomPosX] = mapChipLooks::Tile;
			roomEndPos.push_back(std::make_pair(lowRoomPosY, lowRoomPosX));
			AddRoom();
		}

		for (int j = 0; j < horiLine.size(); ++j)
		{
			//それ以外の部屋の左上座標
			int roomPosY = horiLine[j] + GetRand(roomRandStartPos) + 2;
			int roomPosX = verLine[i] + GetRand(roomRandStartPos) + 2;
			creatingMap[roomPosY][roomPosX] = mapChipLooks::Tile;
			roomStartPos.push_back(std::make_pair(roomPosY, roomPosX));

			//右下座標
			{
				//Y座標
				int lowRoomPosY = roomPosY + roomMinSize + GetRand(roomRandMax);

				//補正する
				int maxPosY = mapHeight - 1;
				if (j + 1 < horiLine.size())
				{
					maxPosY = horiLine[j + 1] - 1;
				}


				while (maxPosY <= lowRoomPosY)
				{
					--lowRoomPosY;
				}

				//X座標
				int lowRoomPosX = roomPosX + roomMinSize + GetRand(roomRandMax);

				//補正する
				int maxPosX = mapWidht - 1;
				if (i + 1 < verLine.size())
				{
					maxPosX = verLine[i + 1] - 1;
				}

				while (maxPosX <= lowRoomPosX)
				{
					--lowRoomPosX;
				}

				creatingMap[lowRoomPosY][lowRoomPosX] = mapChipLooks::Tile;
				roomEndPos.push_back(std::make_pair(lowRoomPosY, lowRoomPosX));
				AddRoom();
			}
		}
	}

	//部屋を埋める
	for (int i = 0; i < roomNum; ++i)
	{
		for (int j = roomStartPos[i].first; j <= roomEndPos[i].first; ++j)
		{
			for (int k = roomStartPos[i].second; k <= roomEndPos[i].second; ++k)
			{
				creatingMap[j][k] = mapChipLooks::Tile;
			}
		}
	}
}

void MapCreator::CreatRoad()
{
	for (int i = 0; i < roomNum; ++i)
	{
		//縦の通路
		{
			//上から下に伸びる通路
			for (int j = 0; j < horiLine.size(); ++j)
			{
				if (roomEndPos[i].first < horiLine[j])
				{
					int roadPosX = GetRand(roomEndPos[i].second - roomStartPos[i].second) + roomStartPos[i].second;
					for (int k = roomEndPos[i].first; k <= horiLine[j]; ++k)
					{
						creatingMap[k][roadPosX] = mapChipLooks::Tile;
					}

					lowHoriRoadPos.push_back(std::make_pair(horiLine[j], roadPosX));
					break;
				}
			}

			//下から上に伸びる通路
			for (int j = static_cast<int>(horiLine.size()) - 1; j != -1; --j)
			{
				if (roomStartPos[i].first > horiLine[j])
				{
					int roadPosX = GetRand(roomEndPos[i].second - roomStartPos[i].second) + roomStartPos[i].second;
					for (int k = roomStartPos[i].first; k >= horiLine[j]; --k)
					{
						creatingMap[k][roadPosX] = mapChipLooks::Tile;

					}

					upHoriRoadPos.push_back(std::make_pair(horiLine[j], roadPosX));
					break;
				}
			}
		}
		//横の通路
		{
			//左から右
			for (int j = 0; j < verLine.size(); ++j)
			{
				if (roomEndPos[i].second < verLine[j])
				{
					int roadPosY = GetRand(roomEndPos[i].first - roomStartPos[i].first) + roomStartPos[i].first;

					for (int k = roomEndPos[i].second; k <= verLine[j]; ++k)
					{
						creatingMap[roadPosY][k] = mapChipLooks::Tile;
					}

					leftVerRoadPos.push_back(std::make_pair(roadPosY, verLine[j]));
					break;
				}
			}

			//右から左
			for (int j = static_cast<int>(verLine.size()) - 1; j != -1; --j)
			{
				if (roomStartPos[i].second > verLine[j])
				{
					int roadPosY = GetRand(roomEndPos[i].first - roomStartPos[i].first) + roomStartPos[i].first;

					for (int k = roomStartPos[i].second; k >= verLine[j]; --k)
					{
						creatingMap[roadPosY][k] = mapChipLooks::Tile;
					}

					rightVerRoadPos.push_back(std::make_pair(roadPosY, verLine[j]));
					break;
				}
			}
		}
	}

	//通路をソートして隣接する通路が同じインデックスになるようにする
	std::sort(upHoriRoadPos.begin(), upHoriRoadPos.end());
	std::sort(lowHoriRoadPos.begin(), lowHoriRoadPos.end());
	std::sort(rightVerRoadPos.begin(), rightVerRoadPos.end(), [](std::pair<int, int> s1, std::pair<int, int> s2) { return s1.second > s2.second; });
	std::sort(leftVerRoadPos.begin(), leftVerRoadPos.end(), [](std::pair<int, int> s1, std::pair<int, int> s2) { return s1.second > s2.second; });

	//通路同士をつなげる
	//縦の通路
	{
		for (int i = 0; i < upHoriRoadPos.size(); ++i)
		{
			if (upHoriRoadPos[i].second < lowHoriRoadPos[i].second)
			{
				for (int j = upHoriRoadPos[i].second; j < lowHoriRoadPos[i].second; ++j)
				{
					creatingMap[lowHoriRoadPos[i].first][j] = mapChipLooks::Tile;
				}
			}
			else if (upHoriRoadPos[i].second > lowHoriRoadPos[i].second)
			{
				for (int j = lowHoriRoadPos[i].second; j <= upHoriRoadPos[i].second; ++j)
				{
					creatingMap[lowHoriRoadPos[i].first][j] = mapChipLooks::Tile;
				}
			}
		}
	}
	//横の通路
	{
		for (int i = 0; i < rightVerRoadPos.size(); ++i)
		{
			if (rightVerRoadPos[i].first > leftVerRoadPos[i].first)
			{
				for (int j = leftVerRoadPos[i].first; j < rightVerRoadPos[i].first; ++j)
				{
					creatingMap[j][leftVerRoadPos[i].second] = mapChipLooks::Tile;

				}
			}
			else if (rightVerRoadPos[i].first < leftVerRoadPos[i].first)
			{
				for (int j = rightVerRoadPos[i].first; j < leftVerRoadPos[i].first; ++j)
				{
					creatingMap[j][leftVerRoadPos[i].second] = mapChipLooks::Tile;

				}
			}
		}
	}
}

void MapCreator::CreatStairs()
{
	int x, y;
	//部屋の中のランダムな座標に階段を生成
	int roomId = GetRand(roomNum - 1);
	while (true)
	{
		x = GetRand(roomEndPos[roomId].second - roomStartPos[roomId].second);
		y = GetRand(roomEndPos[roomId].first - roomStartPos[roomId].first);

		if (creatingMap[roomStartPos[roomId].first + y][roomStartPos[roomId].second + x] == mapChipLooks::Tile)
		{
			break;
		}
	}

	creatingMap[roomStartPos[roomId].first + y][roomStartPos[roomId].second + x] = mapChipLooks::stairs;
}