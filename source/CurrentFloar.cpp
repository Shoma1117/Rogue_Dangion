#include <DxLib.h>
#include "GameCommon.h"
#include "CurrentFloar.h"

CurrentFloar::CurrentFloar(int& currentFloar)
	:currentFloar(currentFloar)
	,drawPosX(6)
	,drawPosY(60)
{

}

void CurrentFloar::Draw()
{
	std::string text = std::to_string(currentFloar) + "‘w–Ú";

	DrawString(drawPosX, drawPosY, text.c_str(), colorWhite);
}