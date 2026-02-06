#pragma once
#include <array>
#include <string>
#include <unordered_map>
#include <DxLib.h>
#include <future>
#include <memory>
#include <thread>
#include <chrono>
#include "TextureManager.h"

/// <summary>
/// アニメーションクラス
/// </summary>
class Animation
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="path">画像へのパス</param>
	/// <param name="allFrameNum">画像を分割した際の合計</param>
	/// <param name="xNum">横方向に何個分割するのか</param>
	/// <param name="yNum">縦方向に何個分割するのか</param>
	Animation(std::string path, std::shared_ptr<ITextureManager>textureManager)
		:animationSpeed(0)
		,currentAnimationFrame(0)
		,animationFuture(std::async(std::launch::async, &Animation::NextFrame, this))
		,stopAnimation(false)
	{
		std::shared_ptr<DivTexture> divTexture = textureManager->GetDivTexture(path);

		handle = divTexture->GetHandle();
	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Animation()
	{
		//マルチスレッド処理終了
		stopAnimation = true;
		if (animationFuture.valid())
		{
			animationFuture.wait();
		}
	}

	/// <summary>
	/// アニメーション登録
	/// </summary>
	/// <param name="animationName"></param>
	/// <param name="startFrame">開始フレーム</param>
	/// <param name="endFrame">終了フレーム</param>
	void RegisterAnimation(std::string animationName, int startFrame, int endFrame)
	{
		animationState[animationName] = std::make_pair(startFrame, endFrame);
		currentAnimationFrame = startFrame;
	}

	/// <summary>
	/// 再生スピード
	/// </summary>
	/// <param name="speed">再生スピード</param>
	void SetAnimationSpeed(int speed)
	{
		animationSpeed = speed;
	}

	/// <summary>
	/// アニメーション変更
	/// </summary>
	/// <param name="nextAnimation">次のアニメーション名</param>
	void ChangeAnimation(std::string nextAnimation)
	{
		currentAnimationName = nextAnimation;
		currentAnimationFrame = animationState[currentAnimationName].first;
	}

	/// <summary>
	/// アニメーション停止
	/// </summary>
	void StopAnimation()
	{
		currentAnimationFrame = animationState[currentAnimationName].first;

		//マルチスレッド処理終了
		stopAnimation = true;
		if (animationFuture.valid())
		{
			animationFuture.wait();
		}
	}

	/// <summary>
	/// アニメーションスタート
	/// </summary>
	void StartAnimation()
	{
		StopAnimation();
		stopAnimation = false;
		animationFuture = std::async(std::launch::async, &Animation::NextFrame, this);
	}

	/// <summary>
	/// 画像描画
	/// </summary>
	/// <param name="x1">画像左上のx座標</param>
	/// <param name="y1">座標左上のy座標</param>
	/// <param name="x2">画像右下のx座標</param>
	/// <param name="y2">座標右下のy座標</param>
	void Draw(int x1, int y1, int x2, int y2)
	{
		DrawExtendGraph(x1, y1, x2, y2, handle[currentAnimationFrame], true);
	}

private:
	/// <summary>
	/// 次のフレームへ進める
	/// </summary>
	/// <returns>進めるフレーム数</returns>
	void NextFrame()
	{
		while (!stopAnimation)
		{
			//aninmationSpeed分待機してフレームを進める
			std::this_thread::sleep_for(std::chrono::milliseconds(animationSpeed));

			++currentAnimationFrame;
			if (currentAnimationFrame > animationState[currentAnimationName].second)
			{
				currentAnimationFrame = animationState[currentAnimationName].first;
			}
		}
	}

	//アニメーションハンドル
	std::shared_ptr<int[]> handle;

	//現在のアニメーション
	std::string currentAnimationName;

	//現在のアニメーションのフレーム
	std::atomic<int> currentAnimationFrame;

	//アニメーションの進行を別スレッドで管理する
	std::future<void> animationFuture;

	//アニメーションをするかどうか
	std::atomic<bool> stopAnimation;

	//アニメーション名とアニメーションの開始フレームと終了フレーム
	std::unordered_map<std::string, std::pair<int, int>> animationState;

	//アニメーションの進行スピード
	int animationSpeed;
};