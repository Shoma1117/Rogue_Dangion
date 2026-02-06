#pragma once
#include <memory>
#include "Texture.h"
#include "InventoryItem.h"
#include "Player.h"
#include "_MessageBox.h"
#include "SoundManager.h"

class InventoryPortion : public InventoryItem
{
public:
	InventoryPortion(ItemData itemData
		, std::shared_ptr<Texture> graphicHandle
		, std::shared_ptr<Player> player
		, std::shared_ptr<_MessageBox> messageBox
		, std::shared_ptr<ISoundManagerable> soundManager);
	~InventoryPortion() = default;

	void Draw(int x1, int y1, int x2, int y2) override;

	virtual void UseItem() override;

private:
	std::shared_ptr<Player> player;
	std::shared_ptr<_MessageBox> messageBox;
	std::shared_ptr<ISoundManagerable> soundManager;
};