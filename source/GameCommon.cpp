#include "GameCommon.h"
#include <DxLib.h>
#include <string>

using namespace std;

//•¶š‚ğ’†‰›‚¼‚ë‚¦‚Å•`‰æ
void DrawStringCenter(int x, int y, std::string str, int color) {
	int strLen = static_cast<int>(strlen(str.c_str()));
	int strWidth = GetDrawStringWidth(str.c_str(), strLen);

	DrawString(x - (strWidth / 2), y, str.c_str(), color, true);
}

//ƒtƒHƒ“ƒgİ’è
void FontSetting(std::string fontPath)
{
	//fontHandle = CreateFontToHandle(fontPath.c_str(), FONT_SIZE, -1, DX_FONTTYPE_ANTIALIASING);

	//if (fontHandle == -1)
	{
		//throw "Font Not Found";
	}
}