#include "TurnStart.h"
#include "TurnManager.h"
#include "Player.h"
#include "SceneContext.h"
#include "FadeManager.h"
#include "ProjectContext.h"

TurnStart::TurnStart(std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList
					,std::list<std::shared_ptr<IEnemyActor>>& enemyList
					,std::shared_ptr<Player> player
					,std::function<void()> ChangeHierarchy
					,std::weak_ptr<TurnManager> turnManager)
	:player(player)
	,turnManager(turnManager)
	,needStateChangeEnemyList(needStateChangeEnemyList)
	,enemyList(enemyList)
	,ChangeHierarchy(ChangeHierarchy)
{

}

void TurnStart::Update()
{
	//プレーヤー更新処理
	player->StateSelect();
	player->Update();

	//プレーヤーが行動完了するまで待つ
	if (player->GetActionFinishd())
	{
		//足元が階段なら階層移動をする
		if (player->IsThisPosStairs())
		{
			ChangeHierarchy();
			
			turnManager.lock()->NextState("end");
		}

		//体力が0以下なら消す
		enemyList.remove_if([](std::shared_ptr<IEnemyActor> enemy)
			{	
				//死亡処理
				if (enemy->GetCahracterData().hp <= 0)
				{
					enemy->Death();
					return true;
				}
				else
				{
					return false;
				}
			});

		//敵の行動を決定する
		for (auto itr : needStateChangeEnemyList)
		{
			itr->StateSelect();
		}

		turnManager.lock()->NextState("Update");
	}
}