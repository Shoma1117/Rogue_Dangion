#include "PlayerMove.h"
#include "Player.h"

PlayerMove::PlayerMove(std::shared_ptr<Player> player)
	:moveCounter(0)
	, moveFrame(25)
	,scrollSpeed(3)
	, player(player)
{

}

bool PlayerMove::Move(int moveDistanceX, int moveDistanceY)
{
	++moveCounter;

	//画面をスクロールさせる
	player->OnScroll(moveDistanceX * scrollSpeed, moveDistanceY * scrollSpeed);

	//移動が終わったら座標をセットする
	if (moveCounter == moveFrame)
	{
		player->SetPosX(player->GetPosX() + moveDistanceX );
		player->SetPosY(player->GetPosY() + moveDistanceY);

		player->StopScroll();

		moveCounter = 0;

		return true;
	}
	else
	{
		return false;
	}
}