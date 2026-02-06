#pragma once
#include <DxLib.h>
#include <string>

const int SCREEN_WIDTH = 1080;	// 画面解像度：横
const int SCREEN_HEIGHT = 720;	// 画面解像度：縦
const int COLOR_BIT = 32;		// カラービット数

const int FONT_SIZE = 32;		// デフォルトのフォントサイズ

//色
const int colorWhite = GetColor(255, 255, 255);
const int colorBlack = GetColor(0, 0, 0);
const int colorRed = GetColor(255, 0, 0);
const int colorBlue = GetColor(0, 0, 255);
const int colorGreen = GetColor(0, 255, 0);
const int colorYellow = GetColor(255, 255, 0);

const int colorNum = 3;

//extern int fontHandle;


//文字を中央ぞろえで描画
void DrawStringCenter(int x, int y, std::string str, int color);

//フォント設定
void FontSetting(std::string fontPath);