#pragma once
#include "IMovable.h"
#include "Map.h"

//前方宣言
class IEnemyActor;

/// <summary>
/// 一マス移動
/// </summary>
class SingleGridMove : public IMovable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	SingleGridMove(std::shared_ptr<IEnemyActor> character, std::shared_ptr<Map> map);

	/// <summary>
	/// 移動する
	/// </summary>
	/// <param name="character">移動するキャラ</param>
	/// <param name="moveDistanceX">x軸の移動距離</param>
	/// <param name="moveDistanceY">y軸の移動距離</param>
	/// <returns>移動が終わったか</returns>
	bool Move(int moveDistanceX, int moveDistanceY) override;

private:
	/// <summary>
	/// 移動を開始してからの経過フレーム
	/// </summary>
	int moveCounter;

	/// <summary>
	/// 移動にかかる時間
	/// </summary>
	const int moveFrame;

	/// <summary>
	/// 移動させるキャラ
	/// </summary>
	std::shared_ptr<IEnemyActor> enemy;

	/// <summary>
	/// マップ情報
	/// </summary>
	std::shared_ptr<Map> map;
};