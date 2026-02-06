#include "SingleGridMove.h"
#include "IEnemyActor.h"

SingleGridMove::SingleGridMove(std::shared_ptr<IEnemyActor> enemy, std::shared_ptr<Map> map)
	:moveCounter(0)
	, moveFrame(20)
	,enemy(enemy)
	,map(map)
{

}

bool SingleGridMove::Move(int moveDistanceX, int moveDistanceY)
{
	++moveCounter;

	//移動が終わったら座標をセットする
	if (moveCounter == moveFrame)
	{
		enemy->SetPosX(enemy->GetPosX() + moveDistanceX);
		enemy->SetPosY(enemy->GetPosY() + moveDistanceY);

		moveCounter = 0;

		enemy->SetDrawPoint(0, 0);

		return true;
	}
	else
	{
		enemy->SetDrawPoint(-(moveDistanceX * map->GetMapChipSize() * moveCounter / moveFrame)
						  , -(moveDistanceY * map->GetMapChipSize() * moveCounter / moveFrame));


		return false;
	}
}