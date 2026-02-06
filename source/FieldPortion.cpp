#include <DxLib.h>
#include "FieldPortion.h"
#include "SceneContext.h"
#include "InventoryPotion.h"
#include "ProjectContext.h"
#include "SceneContext.h"

FieldPortion::FieldPortion(std::shared_ptr<Map> map, std::shared_ptr<Player> player, ItemData data)
	:map(map)
	,player(player)
{
	itemData = data;
	graphicHandle = SceneContext::instance().GetClass<ITextureManager>()->GetTexture(itemData.graphicPath);

	Spawn();
}

std::shared_ptr<InventoryItem> FieldPortion::AddInventoryItem()
{
	return std::make_shared<InventoryPortion>(itemData
											, graphicHandle
											, player
											, SceneContext::instance().GetClass<_MessageBox>()
											, ProjectContext::instance().GetClass<ISoundManagerable>());
}

void FieldPortion::Spawn()
{
	//ランダムな座標を取得し、スポーン可能ならスポーン
	while (true)
	{
		x = GetRand(map->GetMapWidth() - 1);
		y = GetRand(map->GetMapHeight() - 1);

		if (map->IsMoveOk(x, y, Direction::non))
		{
			break;
		}
	}
}

void FieldPortion::Draw()
{
	//複数回使うものをキャッシュしておく
	int drawMapChipNumX = map->GetDrawMapChipNumX();
	int drawMapChipNumY = map->GetDrawMapChipNumY();

	int mapDrawPointX = map->GetMapDrawPointX();
	int mapDrawPointY = map->GetMapDrawPointY();

	int mapChipSize = map->GetMapChipSize();

	int scrollX = player->GetScrollX();
	int scrollY = player->GetScrollY();

	for (int i = -1; i < drawMapChipNumY; ++i)
	{
		for (int j = -1; j < drawMapChipNumX; ++j)
		{
			if (j + mapDrawPointX < 0 || i + mapDrawPointY < 0 ||
				j + mapDrawPointX >= map->GetMapWidth() || i + mapDrawPointY >= map->GetMapHeight()) continue;

			if ((i + mapDrawPointY == y) && (j + mapDrawPointX == x))
			{
				DrawExtendGraph(j * mapChipSize + scrollX,
					i * mapChipSize + scrollY,
					j * mapChipSize + mapChipSize + scrollX,
					i * mapChipSize + mapChipSize + scrollY,
					graphicHandle->GetHandle(),
					true
				);
			}
		}
	}
}