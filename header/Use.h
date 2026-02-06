#pragma once
#include "ICharacterState.h"

namespace CharacterState
{
	class Use : public ICharacterState
	{
	public:
		~Use() = default;

		void Update(std::shared_ptr<Character> character) override;
	};
}