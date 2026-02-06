#include "Map.h"
#include "GameCommon.h"
#include "Player.h"
#include "SceneContext.h"
#include "MapCreator.h"

Map::Map()
    :mapHeight(30)
    , mapWidth(30)
    , mapDrawPointX(0)
    , mapDrawPointY(0)
    , drawMapChipNumX(SCREEN_WIDTH / mapChipSize + 2)
    , drawMapChipNumY(SCREEN_HEIGHT / mapChipSize + 2)
    , mapChipSize(75)
    , divTexture(SceneContext::instance().GetClass<ITextureManager>()->GetDivTexture("./res/MapChip.png"))
    , mapCreator(std::make_shared<MapCreator>(this))
{
    
}

void Map::Draw(std::shared_ptr<Player> player)
{
    // 画面左上に描画するマップ座標をセット
    mapDrawPointX = player->GetPosX() - (drawMapChipNumX / 2 - 1);
    mapDrawPointY = player->GetPosY() - (drawMapChipNumY / 2 - 1);

    //必要なものをキャッシュしておく
    int scrollX = player->GetScrollX();
    int scrollY = player->GetScrollY();

    // マップを描く
    for (int i = -1; i < drawMapChipNumY; ++i)
    {
        for (int j = -1; j < drawMapChipNumX; ++j)
        {
            // 画面からはみ出た位置は描画しない
            if (j + mapDrawPointX < 0 || i + mapDrawPointY < 0 ||
                j + mapDrawPointX >= mapWidth || i + mapDrawPointY >= mapHeight) continue;

            if (mapData[i + mapDrawPointY][j + mapDrawPointX] == mapChipLooks::wall)
            {
                DrawExtendGraph(j * mapChipSize + scrollX,
                    i * mapChipSize + scrollY,
                    j * mapChipSize + mapChipSize + scrollX,
                    i * mapChipSize + mapChipSize + scrollY,
                    divTexture->GetHandle()[1], true);
            }
            else if (mapData[i + mapDrawPointY][j + mapDrawPointX] == mapChipLooks::Tile)
            {
                DrawExtendGraph(j * mapChipSize + scrollX,
                    i * mapChipSize + scrollY,
                    j * mapChipSize + mapChipSize + scrollX,
                    i * mapChipSize + mapChipSize + scrollY,
                    divTexture->GetHandle()[0], true);
            }
            else if (mapData[i + mapDrawPointY][j + mapDrawPointX] == mapChipLooks::stairs)
            {
                DrawExtendGraph(j * mapChipSize + scrollX,
                    i * mapChipSize + scrollY,
                    j * mapChipSize + mapChipSize + scrollX,
                    i * mapChipSize + mapChipSize + scrollY,
                    divTexture->GetHandle()[2], true);
            }
        }
    }
}

void Map::CreateMap()
{
    //見た目データ作成
    mapData = mapCreator->CreateMap();

    //見た目に合わせて当たり判定作成
    mapCollision.resize(mapHeight);

    //当たり判定を付ける
    for (int i = 0; i < mapHeight; ++i)
    {
        mapCollision[i].resize(mapWidth);
        for (int j = 0; j < mapWidth; ++j)
        {
            if (mapData[i][j] == mapChipLooks::Tile || mapData[i][j] == mapChipLooks::stairs)
            {
                mapCollision[i][j] = true;
            }
            else 
            {
                mapCollision[i][j] = false;
            }
        }
    }
}

bool Map::IsMoveOk(int currentPosX, int currentPosY, Direction moveDirection)
{
    //移動先の当たり判定をチェック
    switch (moveDirection)
    {
    case Direction::non:
        return mapCollision[currentPosY][currentPosX];
        break;

    case Direction::up:
        return mapCollision[currentPosY - 1][currentPosX];
        break;

    case Direction::down:
        return mapCollision[currentPosY + 1][currentPosX];
        break;

    case Direction::right:
        return mapCollision[currentPosY][currentPosX + 1];
        break;

    case Direction::left:
        return mapCollision[currentPosY][currentPosX - 1];
        break;

    default:
        throw "moveDirection Not Found";
        break;
    }
}

bool Map::IsStairs(int x, int y)
{
    if (mapData[y][x] == mapChipLooks::stairs)
    {
        return true;
    }

    return false;
}

void Map::SetDestinationCollison(int currentPosX, int currentPosY, Direction currentDiection)
{
    switch (currentDiection)
    {
    
    case Direction::up:
        //現在の座標を移動可能にし
        mapCollision[currentPosY][currentPosX] = true;

        //移動先の座標を移動不可にする
        mapCollision[currentPosY - 1][currentPosX] = false;
        break;

    case Direction::down:
        mapCollision[currentPosY][currentPosX] = true;

        mapCollision[currentPosY + 1][currentPosX] = false;
        break;

    case Direction::right:
        mapCollision[currentPosY][currentPosX] = true;

        mapCollision[currentPosY][currentPosX + 1] = false;
        break;

    case Direction::left:
        mapCollision[currentPosY][currentPosX] = true;

        mapCollision[currentPosY][currentPosX - 1] = false;
        break;

    case Direction::non:
        mapCollision[currentPosY][currentPosX] = false;
        break;

    default:
        throw "currentDirection Not Found";
        break;
    }
}

void Map::ClearCollision(int posX, int posY)
{
    mapCollision[posY][posX] = true;
}