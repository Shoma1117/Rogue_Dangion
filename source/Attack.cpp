#include "Attack.h"
#include "Character.h"

using namespace CharacterState;

void Attack::Update(std::shared_ptr<Character> character)
{
    int currentPosX = character->GetPosX();
    int currentPosY = character->GetPosY();

	switch (character->GetDirection())
	{
    case Direction::up:
        if (character->attack->Attack(currentPosX, currentPosY - 1))
        {
            character->SetActionFinishd(true);
        }
        break;

    case Direction::down:
        if (character->attack->Attack(currentPosX, currentPosY + 1))
        {
            character->SetActionFinishd(true);
        }
        break;

    case Direction::right:
        if (character->attack->Attack(currentPosX + 1, currentPosY))
        {
            character->SetActionFinishd(true);
        }
        break;

    case Direction::left:
        if (character->attack->Attack(currentPosX - 1, currentPosY))
        {
            character->SetActionFinishd(true);
        }
        break;

    default:
        throw "currentDirection Not Found";
        break;
	}
}