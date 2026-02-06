#include <DxLib.h>
#include "InventoryPotion.h"

InventoryPortion::InventoryPortion(ItemData itemData
	, std::shared_ptr<Texture> graphicHandle
	, std::shared_ptr<Player> player
	, std::shared_ptr<_MessageBox> messageBox
	, std::shared_ptr<ISoundManagerable> soundManager)
	:player(player)
	,messageBox(messageBox)
	,soundManager(soundManager)
{
	this->itemData = itemData;
	this->graphicHandle = graphicHandle;
}

void InventoryPortion::Draw(int x1, int y1, int x2, int y2)
{
	DrawExtendGraph(x1, y1, x2, y2, graphicHandle->GetHandle(), true);
}

void InventoryPortion::UseItem()
{
	//メッセージ追加
	messageBox->AddUseItemMessage(player->GetCahracterData().name, itemData.name);
	messageBox->AddHeelMessage(player->GetCahracterData().name, std::to_string(itemData.value));

	//効果音を鳴らす
	soundManager->PlaySe("heel");

	//回復する
	player->GetHeel(itemData.value);
}