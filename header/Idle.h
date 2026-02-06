#pragma once
#include "Character.h"
#include "ICharacterState.h"

namespace CharacterState
{
	/// <summary>
	/// ‘Ò‹@ó‘Ô
	/// </summary>
	class Idle : public ICharacterState
	{
	public:
		Idle() = default;
		~Idle() = default;

		void Update(std::shared_ptr<Character> obj) override;
	};
}