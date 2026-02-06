#include "TurnEnd.h"
#include "TurnManager.h"
#include "SceneContext.h"
#include "FieldManager.h"

TurnEnd::TurnEnd(std::shared_ptr<Player> player
	, std::weak_ptr<TurnManager> turnManager)
	:turnManager(turnManager)
	,player(player)
{

}

void TurnEnd::Update()
{
	//‘«Œ³‚ÉƒAƒCƒeƒ€‚ª‚ ‚é‚È‚çŽæ“¾‚·‚é
	player->GetItem();

	turnManager.lock()->NextState("awake");
}