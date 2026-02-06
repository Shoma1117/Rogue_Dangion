#pragma once
#include "SceneBase.h"
#include "InputManager.h"
#include "SoundManager.h"

class GameOver : public SceneBase
{
public:
	GameOver() = default;
	~GameOver() = default;

	/// <summary>
	/// シーンに入った際の処理
	/// </summary>
	void OnScene() override;

	/// <summary>
	/// シーン更新処理
	/// </summary>
	std::shared_ptr<SceneBase> Update() override;

	/// <summary>
	/// シーン描画処理
	/// </summary>
	void Draw() override;

	/// <summary>
	/// シーン終了処理
	/// </summary>
	void EndScene() override;
		
private:
	std::shared_ptr<IInputable> inputManager;
	std::shared_ptr<ISoundManagerable> soundManager;
};