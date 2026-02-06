#pragma once
#include "ICharacterState.h"

namespace CharacterState
{
	class Attack : public ICharacterState
	{
	public:
		~Attack() = default;

		void Update(std::shared_ptr<Character> character) override;
	};
}