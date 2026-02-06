#pragma once
#include <memory>
#include <unordered_map>
#include "ResourceManager.h"
#include "EnemyId.h"
#include "IEnemyActor.h"
#include "CharacterData.h"
#include "Player.h"
#include "SoundManager.h"

class EnemyFactory
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="resouceManager"></param>
	EnemyFactory(std::shared_ptr<IResouceLoadable> resouceManager
				,std::shared_ptr<Player> player
				,std::shared_ptr<ISoundManagerable> soundManager);

	~EnemyFactory() = default;

	/// <summary>
	/// 敵を生成する
	/// </summary>
	/// <param name="id"></param>
	/// <returns></returns>
	std::shared_ptr<IEnemyActor> CreateEnemy(EnemyId id);

private:
	/// <summary>
	/// エネミーデータ読み込み
	/// </summary>
	void LoadEnemyDate();

private:
	/// <summary>
	/// 敵のデータマップ
	/// </summary>
	std::unordered_map<EnemyId, CharacterData> characterDataMap;

	/// <summary>
	/// リソース読み込み
	/// </summary>
	std::shared_ptr<IResouceLoadable> resouceManager;

	/// <summary>
	/// プレイヤー
	/// </summary>
	std::shared_ptr<Player> player;

	/// <summary>
	/// サウンド管理クラス
	/// </summary>
	std::shared_ptr<ISoundManagerable> soundManager;
};