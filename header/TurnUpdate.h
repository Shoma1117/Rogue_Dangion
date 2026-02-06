#pragma once
#include <list>
#include <memory>
#include "TurnState.h"
#include "IEnemyActor.h"

//前方宣言
class TurnManager;

class TurnUpdate : public TurnState
{
public:
	TurnUpdate(std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList
			 , std::weak_ptr<TurnManager> turnManager);

	void Update() override;

private:
	//行動済みのオブジェクトを消す
	void FinishObjectErase();

	//すべてのオブジェクトの処理が完了したかチェック
	bool ChackComplete();

private:
	std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList;

	std::weak_ptr<TurnManager> turnManager;
};