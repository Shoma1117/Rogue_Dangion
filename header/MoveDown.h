#pragma once
#include "ICharacterState.h"

namespace CharacterState
{
	/// <summary>
	/// キャラクターを下へ移動させる
	/// </summary>
	class MoveDown : public ICharacterState
	{
	public:
		MoveDown() = default;
		~MoveDown() = default;

	public:
		void Update(std::shared_ptr<Character> obj) override;
	};
}