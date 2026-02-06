#pragma once
#include <memory>
#include "SceneManager.h"
#include "InputManager.h"

//ゲームの状態を管理する
class GameManager
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="sceneManager"></param>
	GameManager(std::shared_ptr<ISceneManagerable> sceneManager, std::shared_ptr<IInputable> inputManager);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~GameManager() = default;

public:
	/// <summary>
	/// ゲームの更新
	/// </summary>
	void Update();

	/// <summary>
	/// ゲームの描画
	/// </summary>
	void Draw();

private:
	std::shared_ptr<ISceneManagerable> sceneManager;
	std::shared_ptr<IInputable> inputManager;
};
