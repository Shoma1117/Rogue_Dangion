#pragma once

class FpsControll
{
	//コンストラクタ、デストラクタ
public:
	FpsControll();
	~FpsControll() = default;

	//処理
public:
	void Update();		//更新
	void Draw();		//描画
	void Wait();		//待機

private:
	int startTime;		//測定開始時間
	int count;			//カウンタ
	float nowFps;		//現在のfps
	const int N = 60;	//平均をとるサンプル数
	const int fps = 60;	//設定したFPS
};