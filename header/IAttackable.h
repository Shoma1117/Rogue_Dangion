#pragma once

/// <summary>
/// UŒ‚ƒNƒ‰ƒX
/// </summary>
class IAttackable
{
public:
	virtual ~IAttackable() = default;

	/// <summary>
	/// UŒ‚‚·‚é
	/// </summary>
	/// <param name="currentPosX"></param>
	/// <param name="currentPosY"></param>
	/// <param name="currentDirection"></param>
	virtual bool Attack(int currentPosX, int currentPosY) = 0;
};