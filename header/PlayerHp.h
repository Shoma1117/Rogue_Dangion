#pragma once
#include <memory>
#include "Player.h"
#include "UiBase.h"

class PlayerHp : public UIBase
{
public:
	PlayerHp(std::shared_ptr<Player> player);
	~PlayerHp() = default;

	void Draw() override;

private:
	/// <summary>
	/// プレイヤー
	/// </summary>
	std::shared_ptr<Player> player;

	/// <summary>
	/// ゲージの描画位置
	/// </summary>
	const int baseY;
	const int baseX;

	/// <summary>
	/// ゲージの幅
	/// </summary>
	const int gaugeHeight;
	const int gaugeWidth;

	/// <summary>
	/// 色
	/// </summary>
	int color;
};