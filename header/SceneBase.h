#pragma once
#include <memory>

/// <summary>
/// シーン基底クラス
/// </summary>
class SceneBase : public std::enable_shared_from_this<SceneBase>
{
public:
	virtual ~SceneBase() = default;

	/// <summary>
	/// シーンに入った際の処理
	/// </summary>
	virtual void OnScene() = 0;

	/// <summary>
	/// シーン更新処理
	/// </summary>
	virtual std::shared_ptr<SceneBase> Update() = 0;

	/// <summary>
	/// シーン描画処理
	/// </summary>
	virtual void Draw() = 0;

	/// <summary>
	/// シーン終了処理
	/// </summary>
	virtual void EndScene() = 0;
};
