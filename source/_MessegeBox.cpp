#include "_MessageBox.h"
#include "GameCommon.h"
#include <DxLib.h>

_MessageBox::_MessageBox()
	:messageMax(8)
{
	SetFontSize(FONT_SIZE);
}

void _MessageBox::Draw()
{
	//ƒ{ƒbƒNƒX‚Ì”wŒi•`‰æ
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
	DrawBox(SCREEN_WIDTH - SCREEN_WIDTH / 2, 0, SCREEN_WIDTH, FONT_SIZE * messageMax, colorBlack, true);

	//˜gü•`‰æ
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	DrawLine(SCREEN_WIDTH - SCREEN_WIDTH / 2, 0, SCREEN_WIDTH - SCREEN_WIDTH / 2, FONT_SIZE * messageMax, colorWhite, true);		//cü
	DrawLine(SCREEN_WIDTH - SCREEN_WIDTH / 2, FONT_SIZE * messageMax, SCREEN_WIDTH, FONT_SIZE * messageMax, colorWhite, true);		//‰¡ü

	//ƒƒbƒZ[ƒW•`‰æ
	SetFontSize(32);
	int i = 0;
	for (auto itr : messageBox)
	{
		DrawString(SCREEN_WIDTH - SCREEN_WIDTH / 2, i * FONT_SIZE, itr.c_str(), colorWhite);
		++i;
	}
}

void _MessageBox::AddMessage(std::string message)
{
	messageBox.push_back(message);
	if (messageBox.size() > messageMax)
	{
		messageBox.pop_front();
	}
}

void _MessageBox::AddDamegeMessage(std::string attackrName, std::string targetName, int damegeValue)
{
	std::string message;

	message = attackrName + "‚Í" + targetName + "‚É" + std::to_string(damegeValue) + "—^‚¦‚½B";

	AddMessage(message);
}

void _MessageBox::AddDestroyMessage(std::string destroyCharacterName)
{
	std::string message;

	message = destroyCharacterName + "‚ğ“|‚µ‚½I";

	AddMessage(message);
}

void _MessageBox::AddGetItemMessage(std::string itemName)
{
	std::string message;

	message = itemName + "‚ğE‚Á‚½";

	AddMessage(message);
}

void _MessageBox::AddFullInventoryMessage()
{
	std::string message;

	message = "ƒCƒ“ƒxƒ“ƒgƒŠ‚ª‚¢‚Á‚Ï‚¢‚¾";

	AddMessage(message);
}

void _MessageBox::AddUseItemMessage(std::string characterName, std::string itemName)
{
	std::string message;

	message = characterName + "‚Í" + itemName + "‚ğg—p‚µ‚½I";

	AddMessage(message);
}

void _MessageBox::AddHeelMessage(std::string characterName, std::string heelValue)
{
	std::string message;

	message = characterName + "‚Í" + heelValue + "‰ñ•œ‚µ‚½I";

	AddMessage(message);
}
