#include "SoundManager.h"
#include <string>
#include <DxLib.h>

SoundManager::SoundManager() 
	: bgmHandle(0)
{
	//効果音を読み込む
	seHandleMap["playerAttack"] = LoadSoundMem("./res/Sound/Se/PlayerAttack.mp3");
	seHandleMap["slimeAttack"] = LoadSoundMem("./res/Sound/Se/SlimeAttack.mp3");
	seHandleMap["snakeAttack"] = LoadSoundMem("./res/Sound/Se/SnakeAttack.mp3");
	seHandleMap["mokomokoAttack"] = LoadSoundMem("./res/Sound/Se/MokomokoAttack.mp3");
	seHandleMap["heel"] = LoadSoundMem("./res/Sound/Se/Heel.mp3");
	seHandleMap["stairs"] = LoadSoundMem("./res/Sound/Se/Stairs.mp3");
	seHandleMap["getItem"] = LoadSoundMem("./res/Sound/Se/GetItem.mp3");
	seHandleMap["gameClear"] = LoadSoundMem("./res/Sound/Se/GameClear.mp3");
	seHandleMap["gameOver"] = LoadSoundMem("./res/Sound/Se/GameOver.mp3");
}

SoundManager::~SoundManager()
{
	//音楽を読み込んでいたら解放する
	if (bgmHandle != -1)
	{
		DeleteSoundMem(bgmHandle);
	}

	//効果音を解放する
	for (auto itr : seHandleMap)
	{
		DeleteSoundMem(itr.second);
	}
}

//効果音を鳴らす
void SoundManager::PlaySe(std::string seName)
{
	PlaySoundMem(seHandleMap[seName], DX_PLAYTYPE_BACK);
}

//音楽を流す
void SoundManager::PlayBGM(std::string bgmPath)
{
	StopBGM();

	//音楽を読み込む
	bgmHandle = LoadSoundMem(bgmPath.c_str());

	//音楽を流す
	if (bgmHandle != -1)
	{
		PlaySoundMem(bgmHandle, DX_PLAYTYPE_LOOP);
	}
}

void SoundManager::StopBGM()
{
	if (bgmHandle != -1)
	{
		// 再生中だったら停止
		StopSoundMem(bgmHandle);
		DeleteSoundMem(bgmHandle);
	}
}