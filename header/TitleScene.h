#pragma once
#include <memory>
#include <functional>
#include "SceneBase.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "TextureManager.h"
#include "Texture.h"

class TitleScene : public SceneBase
{
public:
	TitleScene() = default;
	~TitleScene() = default;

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
	std::shared_ptr<IInputable> input;

	std::shared_ptr<ITextureManager> textureManager;

	std::shared_ptr<Texture> titleLogo;
};