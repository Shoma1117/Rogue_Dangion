#pragma once

/// <summary>
/// ダメージを受けるクラス
/// </summary>
class IDamegable
{
public:
	~IDamegable() = default;

	virtual void GetDamege(int damege) = 0;
};