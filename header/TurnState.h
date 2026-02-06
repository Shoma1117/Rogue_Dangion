#pragma once

/// <summary>
/// ターン基底クラス
/// </summary>
class TurnState
{
public:
	TurnState() = default;
	virtual ~TurnState() = default;

public:
	virtual void Update() = 0;
};