#pragma once
#include <deque>
#include <string>
#include "UiBase.h"

class _MessageBox : public UIBase
{
public:
	_MessageBox();
	~_MessageBox() = default;

public:
	//メッセージボックス描画
	void Draw() override;

	//ボックスにメッセージを追加
	void AddMessage(std::string message);

	/// <summary>
	/// ダメージを与えた際に追加するメッセージ
	/// </summary>
	/// <param name="attackrName">攻撃した人の名前</param>
	/// <param name="targetName">攻撃を受けた人の名前</param>
	/// <param name="damegeValue">ダメージ量</param>
	void AddDamegeMessage(std::string attackrName, std::string targetName, int damegeValue);

	/// <summary>
	/// 倒れた際に追加するメッセージ
	/// </summary>
	/// <param name="destroyCharacterName">倒れたキャラ</param>
	void AddDestroyMessage(std::string destroyCharacterName);

	/// <summary>
	/// アイテムを拾った際に追加するメッセージ
	/// </summary>
	/// <param name="itemName"></param>
	void AddGetItemMessage(std::string itemName);

	/// <summary>
	/// インベントリがいっぱいの際に追加するメッセージ
	/// </summary>
	void AddFullInventoryMessage();

	/// <summary>
	/// キャラがアイテムを使用する際に追加するメッセージ
	/// </summary>
	/// <param name="characterName"></param>
	/// <param name="itemName"></param>
	void AddUseItemMessage(std::string characterName, std::string itemName);

	/// <summary>
	/// キャラが回復する際に追加するメッセージ
	/// </summary>
	/// <param name="characterName"></param>
	/// <param name="heelValue"></param>
	void AddHeelMessage(std::string characterName, std::string heelValue);

private:
	const int messageMax;
	std::deque<std::string> messageBox;
};