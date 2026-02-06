#pragma once
#include <list>
#include "SceneBase.h"
#include "InputManager.h"
#include "Player.h"
#include "Map.h"
#include "UiBase.h"
#include "IEnemyActor.h"
#include "TurnManager.h"
#include "EnemyFactory.h"
#include "SoundManager.h"
#include "FieldItem.h"

class MainScene : public SceneBase
{
public:
	MainScene();

	~MainScene() = default;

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
	/// <summary>
	/// 階層移動した際の処理
	/// </summary>
	void ChangeHierarchy();

private:
	/// <summary>
	/// プレイヤーオブジェクト
	/// </summary>
	std::shared_ptr<Player> player;

	/// <summary>
	/// ターン管理オブジェクト
	/// </summary>
	std::shared_ptr<TurnManager> turnManager;

	/// <summary>
	/// マップオブジェクト
	/// </summary>
	std::shared_ptr<Map> map;

	/// <summary>
	/// Uiのリスト
	/// </summary>
	std::list<std::shared_ptr<UIBase>> uiList;

	/// <summary>
	/// エネミーのリスト
	/// </summary>
	std::list<std::shared_ptr<IEnemyActor>> enemyList;

	/// <summary>
	/// エネミーの生成クラス
	/// </summary>
	std::shared_ptr<EnemyFactory> enemyFactory;

	/// <summary>
	/// フィールドに落ちているアイテムのリスト
	/// </summary>
	std::list<std::shared_ptr<FieldItem>> fieldItem;

	/// <summary>
	/// サウンド管理クラス
	/// </summary>
	std::shared_ptr<ISoundManagerable> soundManager;

	/// <summary>
	/// 現在の階層
	/// </summary>
	int currentFloar;

	/// <summary>
	/// ゴールの階層
	/// </summary>
	const int GoalFloar;
};