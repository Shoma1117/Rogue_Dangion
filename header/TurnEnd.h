#pragma once
#include "TurnManager.h"
#include "TurnState.h"
#include "FieldManager.h"
#include "Inventory.h"

/// <summary>
/// ƒ^[ƒ“I—¹ˆ—
/// </summary>
class TurnEnd : public TurnState
{
public:
	TurnEnd(std::shared_ptr<Player> player
		, std::weak_ptr<TurnManager> turnManager);
	~TurnEnd() = default;

public:
	void Update() override;

private:
	std::weak_ptr<TurnManager> turnManager;
	std::shared_ptr<Player> player;
};