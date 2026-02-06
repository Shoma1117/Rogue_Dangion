#pragma once
#include "ICharacterState.h"

namespace CharacterState
{
	/// <summary>
	/// キャラクターを上へ移動させる
	/// </summary>
	class MoveUp : public ICharacterState
	{
	public:
		MoveUp() = default;
		~MoveUp() = default;

	public:
		void Update(std::shared_ptr<Character> obj) override;
	};
}