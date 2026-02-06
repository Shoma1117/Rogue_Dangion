#pragma once
#include "SceneBase.h"
#include <memory>

/// <summary>
/// シーン管理クラス
/// </summary>
class ISceneManagerable
{
public:
	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual void ChangeScene(std::shared_ptr<SceneBase> nextScene) = 0;
};

class SceneManager : public ISceneManagerable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	SceneManager();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~SceneManager() = default;

	/// <summary>
	/// シーンの変更
	/// </summary>
	void ChangeScene(std::shared_ptr<SceneBase> nextScene) override;

public:
	/// <summary>
	/// 現在のシーンの更新
	/// </summary>
	void Update() override;

	/// <summary>
	/// 現在のシーンの描画
	/// </summary>
	void Draw() override;

private:
	/// <summary>
	/// 現在のシーン
	/// </summary>
	std::shared_ptr<SceneBase> currentScene;
};