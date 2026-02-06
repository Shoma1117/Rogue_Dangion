#include "PlayerHp.h"
#include "GameCommon.h"

PlayerHp::PlayerHp(std::shared_ptr<Player> player)
	:player(player)
	,baseX(8)
	,baseY(8)
	,gaugeHeight(50)
	,gaugeWidth(500)
	,color(colorWhite)
{

}

void PlayerHp::Draw()
{
	int hpRatio = player->GetMaxHp() * player->GetCahracterData().hp / player->GetMaxHp(); // Š„‡
	if (hpRatio > 70)
	{
		color = colorGreen;
	}
	else if (hpRatio > 30)
	{
		color = colorYellow;
	}
	else
	{
		color = colorRed;
	}

	DrawBox(baseX, baseY, baseX + gaugeWidth * player->GetCahracterData().hp / player->GetMaxHp(), baseY + gaugeHeight, color, TRUE);

	SetFontSize(24);
	DrawStringCenter(baseX + gaugeWidth / 2, baseY + gaugeHeight / 4, std::to_string(player->GetCahracterData().hp) + "/" + std::to_string(player->GetMaxHp()), colorWhite);
}