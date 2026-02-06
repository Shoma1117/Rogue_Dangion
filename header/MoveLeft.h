#pragma once
#include "ICharacterState.h"

namespace CharacterState
{
	/// <summary>
	/// キャラクターを上へ移動させる
	/// </summary>
	class MoveLeft : public ICharacterState
	{
	public:
		MoveLeft() = default;
		~MoveLeft() = default;

	public:
		void Update(std::shared_ptr<Character> obj) override;
	};
}