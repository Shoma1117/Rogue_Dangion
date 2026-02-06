#include <string>
#include "EnemyFactory.h"
#include "ProjectContext.h"
#include "SceneContext.h"
#include "Slime.h"
#include "Snake.h"
#include "Mokomoko.h"

EnemyFactory::EnemyFactory(std::shared_ptr<IResouceLoadable> resouceManager
	, std::shared_ptr<Player> player
	, std::shared_ptr<ISoundManagerable> soundManager)
	:resouceManager(resouceManager)
	,player(player)
	,soundManager(soundManager)
{
	LoadEnemyDate();
}

std::shared_ptr<IEnemyActor> EnemyFactory::CreateEnemy(EnemyId id)
{
	switch (id)
	{
	case EnemyId::Slime:
	{
		std::shared_ptr<IEnemyActor> enemy = std::make_shared<Slime>(characterDataMap[id]
			, SceneContext::instance().GetClass<Map>()
			, player
			, SceneContext::instance().GetClass<_MessageBox>()
			, soundManager);

		enemy->Init();

		return enemy;
	}
	case EnemyId::Snake:
	{
		std::shared_ptr<IEnemyActor> enemy = std::make_shared<Snake>(characterDataMap[id]
			, SceneContext::instance().GetClass<Map>()
			, player
			, SceneContext::instance().GetClass<_MessageBox>()
			, soundManager);

		enemy->Init();

		return enemy;
	}
	case EnemyId::Mokomoko:
	{
		std::shared_ptr<IEnemyActor> enemy = std::make_shared<Mokomoko>(characterDataMap[id]
			, SceneContext::instance().GetClass<Map>()
			, player
			, SceneContext::instance().GetClass<_MessageBox>()
			, soundManager);

		enemy->Init();

		return enemy;
	}
	}

	return nullptr;
}

void EnemyFactory::LoadEnemyDate()
{
	std::string path = "./res/CharacterData.txt";
	characterDataMap[EnemyId::Slime] = resouceManager->LoadCharacterData(path, static_cast<int>(EnemyId::Slime));
	characterDataMap[EnemyId::Snake] = resouceManager->LoadCharacterData(path, static_cast<int>(EnemyId::Snake));
	characterDataMap[EnemyId::Mokomoko] = resouceManager->LoadCharacterData(path, static_cast<int>(EnemyId::Mokomoko));
}