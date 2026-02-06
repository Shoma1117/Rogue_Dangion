#pragma once

/// <summary>
/// UI‚ÌŠî’êƒNƒ‰ƒX
/// </summary>
class UIBase
{
public:
	~UIBase() = default;

	virtual void Draw() = 0;
};