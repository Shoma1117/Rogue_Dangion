#pragma once
#include <list>
#include <memory>
#include "TurnState.h"
#include "IEnemyActor.h"

//前方宣言
class TurnManager;
class Player;

/// <summary>
/// ターン開始前処理
/// </summary>
class TurnAwake : public TurnState
{
public:
	TurnAwake(std::shared_ptr<Player> player
			, std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList
			, std::list<std::shared_ptr<IEnemyActor>>& enemyList
			, std::weak_ptr<TurnManager> turnManager);

	~TurnAwake() = default;

public:
	void Update() override;

private:
	std::shared_ptr<Player> player;

	std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList;

	std::list<std::shared_ptr<IEnemyActor>>& enemyList;

	std::weak_ptr<TurnManager> turnManager;
};