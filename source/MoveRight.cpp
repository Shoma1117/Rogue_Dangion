#include "MoveRight.h"
#include "Character.h"

namespace CharacterState
{
	void MoveRight::Update(std::shared_ptr<Character> obj)
	{
		if (obj->move->Move(1, 0))
		{
			obj->SetActionFinishd(true);
		}
	}
}