#include "MoveDown.h"
#include "Character.h"

namespace CharacterState
{
	void MoveDown::Update(std::shared_ptr<Character> obj)
	{
		if (obj->move->Move(0, 1))
		{
			obj->SetActionFinishd(true);
		}
	}
}