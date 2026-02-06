#include "TurnAwake.h"
#include "TurnManager.h"
#include "Player.h"

TurnAwake::TurnAwake(std::shared_ptr<Player> player
					, std::list<std::shared_ptr<IEnemyActor>>& needStateChangeEnemyList
					, std::list<std::shared_ptr<IEnemyActor>>& enemyList
					, std::weak_ptr<TurnManager> turnManager)
	:player(player)
	,needStateChangeEnemyList(needStateChangeEnemyList)
	,enemyList(enemyList)
	,turnManager(turnManager)
{
	
}

void TurnAwake::Update()
{
	player->SetActionFinishd(false);

	//ƒ^[ƒ“Œo‰ß‚ÅXV‚·‚é“G‚ð“o˜^
	for (auto itr : enemyList)
	{
		// ƒvƒŒƒCƒ„[‚ª“G‚Ì’T’m”ÍˆÍ“à‚É‚¢‚é‚©ƒ`ƒFƒbƒN
		bool searchRange = (std::abs(player->GetPosX() - itr->GetPosX()) < itr->GetSeachRange()) &&
			(std::abs(player->GetPosY() - itr->GetPosY()) < itr->GetSeachRange());

		if (searchRange)
		{
			//s“®‚Å‚«‚éó‘Ô‚Ö
			itr->SetActionFinishd(false);

			//“o˜^
			needStateChangeEnemyList.push_back(itr);
		}
	}

	turnManager.lock()->NextState("start");
}