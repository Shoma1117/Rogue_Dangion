#include "Character.h"
#include "Use.h"

using namespace CharacterState;

void Use::Update(std::shared_ptr<Character> character)
{
	if (character->useItem->Use(character->GetInventoryIndex()))
	{
		character->SetActionFinishd(true);
	}
}