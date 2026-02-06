#pragma once
#include <list>
#include <memory>
#include <string>
#include "FieldItem.h"

//前方宣言
class Character;
class IDamegable;

/// <summary>
/// 敵の位置やアイテムの位置を監視するクラス
/// </summary>
class FieldManager
{
public:
	FieldManager() = default;
	~FieldManager() = default;

	/// <summary>
	/// 初期化
	/// </summary>
	void Init();

	/// <summary>
	/// キャラを登録する
	/// </summary>
	/// <param name="damegable"></param>
	void RegisterDamegableObject(std::shared_ptr<Character> damegable);

	/// <summary>
	/// アイテムをリストに登録する
	/// </summary>
	/// <param name="item"></param>
	void RegisterItem(std::shared_ptr<FieldItem> item);

	/// <summary>
	/// 引数の座標にダメージを受けるオブジェクトがあるかどうか
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns>
	/// ダメージを受けるオブジェクト。
	/// ただし、見つからなかった場合nullptrが返ってくるのでnullチェック必須
	/// </returns>
	std::shared_ptr<IDamegable> IsThisPosInDamege(int x, int y);

	/// <summary>
	/// 引数の座標にアイテムがあるか
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns>
	/// アイテム。
	/// ただし、見つからなかった場合nullptrが返ってくるのでnullチェック必須
	/// </returns>
	std::shared_ptr<FieldItem> IsThisPosInItem(int x, int y);

	/// <summary>
	/// 引数のアイテムをリストから削除する
	/// </summary>
	/// <param name="item"></param>
	void DeleteItem(std::shared_ptr<FieldItem> item);

	/// <summary>
	/// 引数の座標のキャラクターの名前取得
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns></returns>
	std::string GetTargetName(int x, int y);

	/// <summary>
	/// アイテム描画
	/// </summary>
	void DrawItem();

private:
	/// <summary>
	/// キャラのリスト
	/// </summary>
	std::list<std::shared_ptr<Character>> characterList;

	/// <summary>
	/// フィールドに落ちているアイテムのリスト
	/// </summary>
	std::list<std::shared_ptr<FieldItem>> itemList;
};