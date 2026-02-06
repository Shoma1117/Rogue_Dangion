#pragma once
#include "ICharacterState.h"

namespace CharacterState
{
	/// <summary>
	/// キャラクターを上へ移動させる
	/// </summary>
	class MoveRight : public ICharacterState
	{
	public:
		MoveRight() = default;
		~MoveRight() = default;

	public:
		void Update(std::shared_ptr<Character> obj) override;
	};
}