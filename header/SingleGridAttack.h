#pragma once
#include <memory>
#include "IAttackable.h"
#include "FieldManager.h"
#include "_MessageBox.h"

//前方宣言
class Character;

class SingleGridAttack : public IAttackable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	SingleGridAttack(std::weak_ptr<Character> character, std::shared_ptr<_MessageBox> messageBox);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~SingleGridAttack() = default;

	/// <summary>
	/// 攻撃する
	/// </summary>
	/// <param name="currentPosX">攻撃するX座標</param>
	/// <param name="currentPosY">攻撃するY座標</param>
	/// <param name="currentDirection">現在向いている方向</param>
	/// <returns></returns>
	bool Attack(int posX, int posY) override;

private:
	/// <summary>
	/// 攻撃を開始してからの経過フレーム
	/// </summary>
	int attackCounter;

	/// <summary>
	/// 攻撃にかかるフレーム
	/// </summary>
	int attackFrame;

	/// <summary>
	/// 攻撃するキャラ
	/// </summary>
	std::weak_ptr<Character> character;

	/// <summary>
	/// フィールド管理オブジェクト
	/// </summary>
	std::shared_ptr<FieldManager> fieldManager;

	/// <summary>
	/// メッセージ管理クラス
	/// </summary>
	std::shared_ptr<_MessageBox> messageBox;
};