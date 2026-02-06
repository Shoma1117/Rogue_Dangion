#pragma once
#include <memory>
#include <functional>
#include "Player.h"
#include "IEnemyActor.h"

//前方宣言
class TurnState;

class TurnManager : public std::enable_shared_from_this<TurnManager>
{
public:
	TurnManager(std::shared_ptr<Player> player, std::list<std::shared_ptr<IEnemyActor>>& enemyList, std::function<void()> ChangeHierarchy);
	~TurnManager() = default;

public:

	//初期化
	void Init();

	//更新
	void Update();

	//ターンの状態を切り替える
	void NextState(std::string nextState);

private:
	//プレイヤー
	std::shared_ptr<Player> player;

	//すべてのエネミーのリスト
	std::list<std::shared_ptr<IEnemyActor>>& enemyList;

	//状態の更新が必要なエネミーのリスト
	std::list<std::shared_ptr<IEnemyActor>> needStateChangeEnemyList;

	//ターンの現在の状態
	std::shared_ptr<TurnState> turnState;

	//ターンの状態マップ
	std::map<std::string, std::shared_ptr<TurnState>> turnMap;

	//階層移動のコールバック
	std::function<void()> ChangeHierarchy;
};