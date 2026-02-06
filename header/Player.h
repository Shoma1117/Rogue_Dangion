#pragma once
#include <memory>
#include "Character.h"
#include "CharacterData.h"
#include "Animation.h"
#include "Map.h"
#include "InputManager.h"
#include "IDamegable.h"
#include "SoundManager.h"
#include "FieldManager.h"
#include "FieldItem.h"
#include "Inventory.h"
#include "_MessageBox.h"

class Player : public Character, public std::enable_shared_from_this<Player>
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="data"></param>
	/// <param name="map"></param>
	Player(CharacterData data
		, std::weak_ptr<Map> map
		, std::shared_ptr<IInputable> input
		, std::shared_ptr<ISoundManagerable> soundManager
		, std::shared_ptr<FieldManager> fieldManager
		, std::shared_ptr<Inventory> inventory
		, std::shared_ptr<_MessageBox> messageBox);

	~Player() = default;

	/// <summary>
	/// 初期化
	/// </summary>
	void Init() override;

	/// <summary>
	/// 状態遷移
	/// </summary>
	void StateSelect() override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update() override;

	/// <summary>
	/// 描画
	/// </summary>
	void Draw() override;

	/// <summary>
	/// ダメージを受ける処理
	/// </summary>
	/// <param name="damege"></param>
	void GetDamege(int damege) override;

	/// <summary>
	/// 画面スクロール
	/// </summary>
	/// <param name="scrollX">横軸のスクロール量</param>
	/// <param name="scrollY"縦軸のスクロー量></param>
	void OnScroll(int scrollX, int scrollY);

	/// <summary>
	/// スクロール終了
	/// </summary>
	void StopScroll();

	/// <summary>
	/// 足元のアイテムを入手
	/// </summary>
	void GetItem();

	/// <summary>
	/// 足元に階段があるかチェックする
	/// </summary>
	/// <returns></returns>
	bool IsThisPosStairs();

	/// <summary>
	/// 回復する
	/// </summary>
	void GetHeel(int value);

	/// <summary>
	/// スポーン位置決定
	/// </summary>
	void Spawn() override;

	//ゲッター
	inline int GetScrollX() const
	{
		return scrollX;
	}

	inline int GetScrollY() const
	{
		return scrollY;
	}

	inline int GetMaxHp() const
	{
		return maxHp;
	}

private:
	/// <summary>
	/// アニメーション初期化
	/// </summary>
	void AnimationInit();

	/// <summary>
	/// 状態を登録する
	/// </summary>
	void RegisterState() override;

	/// <summary>
	/// 死亡処理
	/// </summary>
	void Death() override;
	
private:
	//アニメーション管理クラス
	std::unique_ptr<Animation> anim;

	//マップ管理クラス
	std::weak_ptr<Map> map;

	//入力管理クラス
	std::shared_ptr<IInputable> input;

	/// <summary>
	/// サウンド管理クラス
	/// </summary>
	std::shared_ptr<ISoundManagerable> soundManager;

	/// <summary>
	/// フィールド管理クラス
	/// </summary>
	std::shared_ptr<FieldManager> fieldManager;

	/// <summary>
	/// 所持アイテム管理クラス
	/// </summary>
	std::shared_ptr<Inventory> inventory;

	/// <summary>
	/// メッセージボックス管理クラス
	/// </summary>
	std::shared_ptr<_MessageBox> messageBox;

	/// <summary>
	/// 移動した際のスクロール量
	/// </summary>
	int scrollX, scrollY;

	/// <summary>
	/// 体力の最大値
	/// </summary>
	const int maxHp;
};