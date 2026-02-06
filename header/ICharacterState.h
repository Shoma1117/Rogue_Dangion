#pragma once
#include <memory>

//前方宣言
class Character;

namespace CharacterState
{
	/// <summary>
	/// キャラクターの更新
	/// </summary>
	class ICharacterState : public std::enable_shared_from_this<ICharacterState>
	{
	public:
		virtual ~ICharacterState() = default;

		/// <summary>
		/// 状態に応じた更新
		/// </summary>
		virtual void Update(std::shared_ptr<Character> character) = 0;
	};
}