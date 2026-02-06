#pragma once
#include <list>
#include <memory>
#include "TurnState.h"
#include "IEnemyActor.h"
#include "Player.h"

//前方宣言
class TurnManager;

/// <summary>
/// ターン開始処理
/// </summary>
class TurnStart : public TurnState
{
public:
	TurnStart(std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList
			, std::list<std::shared_ptr<IEnemyActor>>& enemyList
			, std::shared_ptr<Player> player
			, std::function<void()> ChangeHierarchy
			, std::weak_ptr<TurnManager> turnManager);

	void Update() override;

private:
	std::shared_ptr<Player> player;

	std::weak_ptr<TurnManager> turnManager;

	std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList;

	std::list<std::shared_ptr<IEnemyActor>>& enemyList;

	/// <summary>
	/// 階層移動
	/// </summary>
	std::function<void()> ChangeHierarchy;
};