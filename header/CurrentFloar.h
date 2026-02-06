#pragma once
#include "UiBase.h"

/// <summary>
/// ŠK‘w•\¦ƒNƒ‰ƒX
/// </summary>
class CurrentFloar : public UIBase
{
public:
	CurrentFloar(int& currentFloar);
	~CurrentFloar() = default;

	void Draw() override;

private:
	/// <summary>
	/// Œ»İ‚ÌŠK‘w
	/// </summary>
	int& currentFloar;

	/// <summary>
	/// •`‰æ‚·‚éÀ•W
	/// </summary>
	const int drawPosX;
	const int drawPosY;
};