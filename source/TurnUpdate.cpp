#include "TurnUpdate.h"
#include "TurnManager.h"

TurnUpdate::TurnUpdate(std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList
					 , std::weak_ptr<TurnManager> turnManager)
	:needStateChangeEnemyList(needStateChangeEnemyList)
	,turnManager(turnManager)
{

}

void TurnUpdate::Update()
{
	//敵更新処理
	for (auto itr : needStateChangeEnemyList)
	{
		itr->Update();
	}

	//処理が完了したら消す
	FinishObjectErase();

	//すべて行動したら次に進める
	if (ChackComplete())
	{
		turnManager.lock()->NextState("end");
	}
}

void TurnUpdate::FinishObjectErase()
{
	needStateChangeEnemyList.remove_if([](std::shared_ptr<IEnemyActor> enemy)
		{
			return enemy->GetActionFinishd();
		});
}

bool TurnUpdate::ChackComplete()
{
	return needStateChangeEnemyList.empty();
}