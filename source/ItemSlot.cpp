#include <DxLib.h>
#include "GameCommon.h"
#include "ItemSlot.h"

ItemSlot::ItemSlot(std::shared_ptr<Inventory> inventory)
	:inventory(inventory)
	,slotSize(80)
	,slotStartPosX(SCREEN_WIDTH / 2 - slotSize * 5)
	,slotStartPosY(SCREEN_HEIGHT - 100)
{

}

void ItemSlot::Draw()
{
	//É{ÉbÉNÉXÇÃîwåiï`âÊ
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
	for (int i = 0; i < inventory->GetInvectoryMax(); ++i)
	{
		DrawBox(slotStartPosX + i * slotSize,
			slotStartPosY,
			slotStartPosX + i * slotSize + slotSize,
			slotStartPosY + slotSize
			, colorBlack,
			true);
	}

	//ògê¸ï`âÊ
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	for (int i = 0; i < inventory->GetInvectoryMax(); ++i)
	{
		DrawBox(slotStartPosX + i * slotSize,
			slotStartPosY,
			slotStartPosX + i * slotSize + slotSize,
			slotStartPosY + slotSize
			, colorWhite,
			false);
	}

	//ÉAÉCÉeÉÄï`âÊ
	int i = 0;
	for (auto itr : inventory->GetList())
	{
		itr->Draw(slotStartPosX + i * slotSize,
			slotStartPosY,
			slotStartPosX + i * slotSize + slotSize,
			slotStartPosY + slotSize);
		++i;
	}
	i = 0;
}