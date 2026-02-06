#pragma once
#include <memory>
#include <unordered_map>
#include <string>
#include "GameObject.h"
#include "ReactiveProperty.h"
#include "IMovable.h"
#include "ICharacterState.h"
#include "CharacterData.h"
#include "Direction.h"
#include "IDamegable.h"
#include "IAttackable.h"
#include "Character.h"
#include "_MessageBox.h"
#include "IItemUsable.h"

/// <summary>
/// キャラクター基底クラス
/// </summary>
class Character : public GameObject, public IDamegable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Character()
		:move(nullptr)
		,actionFinished(false)
		,currentDirection(Direction::down)
		,isValid(true)
		,inventoryIndex(0)
	{

	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~Character() = default;

	/// <summary>
	/// 初期化処理
	/// </summary>
	virtual void Init() = 0;

	/// <summary>
	/// 行動決定
	/// </summary>
	virtual void StateSelect() = 0;

	/// <summary>
	/// 更新
	/// </summary>
	virtual void Update() = 0;

	/// <summary>
	/// 描画
	/// </summary>
	virtual void Draw() = 0;

	/// <summary>
	/// 死亡
	/// </summary>
	virtual void Death() = 0;

	/// <summary>
	/// スポーン
	/// </summary>
	virtual void Spawn() = 0;

	/// <summary>
	/// アクセッサー
	/// </summary>
	/// <returns></returns>
	inline bool GetActionFinishd()
	{
		return actionFinished.GetValue();
	}

	inline void SetActionFinishd(bool value)
	{
		actionFinished = value;
	}

	inline CharacterData GetCahracterData() const
	{
		return parametor;
	}

	inline Direction GetDirection() const
	{
		return currentDirection;
	}

	inline int GetInventoryIndex() const
	{
		return inventoryIndex;
	}

public:
	/// <summary>
	/// 移動
	/// </summary>
	std::shared_ptr<IMovable> move;

	/// <summary>
	/// 攻撃
	/// </summary>
	std::shared_ptr<IAttackable> attack;

	/// <summary>
	/// アイテム使用
	/// </summary>
	std::shared_ptr<IItemUsable> useItem;

protected:
	/// <summary>
	/// 状態遷移する
	/// </summary>
	/// <param name="nextState">次の状態</param>
	void ChangeState(std::string nextState)
	{
		currentState = stateMap[nextState];
	}

	/// <summary>
	/// 状態を登録する
	/// </summary>
	virtual void RegisterState() = 0;

protected:
	/// <summary>
	/// 現在の状態
	/// </summary>
	std::shared_ptr<CharacterState::ICharacterState> currentState;

	/// <summary>
	/// 状態の一覧
	/// </summary>
	std::unordered_map<std::string, std::shared_ptr<CharacterState::ICharacterState>> stateMap;

	/// <summary>
	/// メッセージ出力
	/// </summary>
	std::shared_ptr<_MessageBox> messageBox;

	/// <summary>
	/// キャラクターのパラメーター
	/// </summary>
	CharacterData parametor;

	/// <summary>
	/// 行動完了したか
	/// </summary>
	ReactiveProperty<bool> actionFinished;

	/// <summary>
	/// 現在向いている向き
	/// </summary>
	Direction currentDirection;

	///生存しているかどうか
	bool isValid;

	/// <summary>
	/// 選択中のインベントリのアイテム
	/// </summary>
	int inventoryIndex;
};