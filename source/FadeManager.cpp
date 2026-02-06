#include <DxLib.h>
#include "FadeManager.h"
#include "GameCommon.h"

FadeManager::FadeManager()
	:alpha(255)
	, fading(false)
{

}

FadeManager::~FadeManager()
{
	if(fading) 
	{
		fadeFuture.wait();
	}
}

void FadeManager::FadeIn() 
{
	if (fading) 
	{
		fadeFuture.wait();
	}

	fading = true;
	fadeFuture = std::async(std::launch::async, &FadeManager::RunFadeIn, this);
}

void FadeManager::FadeOut()
{
	if (fading) 
	{
		fadeFuture.wait();
	}

	fading = true;
	fadeFuture = std::async(std::launch::async, &FadeManager::RunFadeOut, this);
}

void FadeManager::RunFadeIn() 
{
	for (int i = 0; i < 255; ++i)
	{
		SetDrawBright(i, i, i);

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
	
	fading = false;
}

void FadeManager::RunFadeOut()
{
	for (int i = 0; i < 255; ++i)
	{
		SetDrawBright(255 - i, 255 - i, 255 - i);

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}

	fading = false;
}