#include "TurnManager.h"
#include "TurnState.h"
#include "TurnAwake.h"
#include "TurnStart.h"
#include "TurnUpdate.h"
#include "TurnEnd.h"
#include "SceneContext.h"

TurnManager::TurnManager(std::shared_ptr<Player> player, std::list<std::shared_ptr<IEnemyActor>>& enemyList, std::function<void()> ChangeHierarchy)
	:player(player)
	,enemyList(enemyList)
	,ChangeHierarchy(ChangeHierarchy)
{
	
}

void TurnManager::Init()
{
	//ƒ}ƒbƒv‚É“o˜^
	turnMap["awake"] = std::make_shared<TurnAwake>(player, needStateChangeEnemyList, enemyList, shared_from_this());
	turnMap["start"] = std::make_shared<TurnStart>(needStateChangeEnemyList,enemyList, player, ChangeHierarchy, shared_from_this());
	turnMap["Update"] = std::make_shared<TurnUpdate>(needStateChangeEnemyList, shared_from_this());
	turnMap["end"] = std::make_shared<TurnEnd>(player, shared_from_this());

	//Å‰‚Íawake‚É‚µ‚Ä‚¨‚­
	turnState = turnMap["awake"];
}

void TurnManager::Update()
{
	turnState->Update();
}

void TurnManager::NextState(std::string nextState)
{
	turnState = turnMap[nextState];
}