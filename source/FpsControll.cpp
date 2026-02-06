#include "FpsControll.h"
#include <Dxlib.h>

//コンストラクタ
FpsControll::FpsControll()
	:startTime(GetNowCount())
	, count(0)
	, nowFps(0)
{
}

//更新
void FpsControll::Update()
{
	//1フレーム目なら時刻を記憶
	if (count == 0)
	{
		startTime = GetNowCount();
	}

	if (count == N)		//60fps目なら平均を計算
	{
		int time = GetNowCount();
		nowFps = 1000.f / ((time - startTime) / static_cast<float>(N));
		count = 0;
		startTime = time;
	}
	count++;
}

//描画
void FpsControll::Draw()
{
	DrawFormatString(0, 0, GetColor(255, 255, 255), "%.1f %d", nowFps, count);
}

//待機
void FpsControll::Wait()
{
	int tookTime = GetNowCount() - startTime;		//かかった時間
	int waitTime = count * 1000 / fps - tookTime;	//待つべき時間

	if (waitTime > 0)
	{
		Sleep(waitTime);	//待機する
	}
}