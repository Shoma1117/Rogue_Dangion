#include "MoveUp.h"
#include "Character.h"

namespace CharacterState
{
	void MoveUp::Update(std::shared_ptr<Character> obj)
	{
		if (obj->move->Move(0, -1))
		{
			obj->SetActionFinishd(true);
		}
	}
}