#include "DxLib.h"
#include "MainScene.h"
#include "MainInstaller.h"
#include "ProjectContext.h"
#include "SceneContext.h"
#include "GameCommon.h"
#include "TitleScene.h"
#include "ResourceManager.h"
#include "TurnManager.h"
#include "PlayerHp.h"
#include "FadeManager.h"
#include "EnemyFactory.h"
#include "FieldPortion.h"
#include "ItemSlot.h"
#include "CurrentFloar.h"
#include "GameOver.h"
#include "GameClear.h"

MainScene::MainScene()
	:currentFloar(0)
	,GoalFloar(6)
{

}

void MainScene::OnScene()
{
	//シーンで使うものをBindする
	MainInstaller mainInstaller;
	mainInstaller.InstallBindings();

	//BGMを鳴らす
	soundManager = ProjectContext::instance().GetClass<ISoundManagerable>();
	soundManager->PlayBGM("./res/Sound/Bgm/DungeonBgm.mp3");

	//プレイヤー生成
	player = std::make_shared<Player>(ProjectContext::instance().GetClass<IResouceLoadable>()->LoadCharacterData("./res/CharacterData.txt", 0)
		, SceneContext::instance().GetClass<Map>()
		, ProjectContext::instance().GetClass<IInputable>()
		, ProjectContext::instance().GetClass<ISoundManagerable>()
		, SceneContext::instance().GetClass<FieldManager>()
		, SceneContext::instance().GetClass<Inventory>()
		, SceneContext::instance().GetClass<_MessageBox>());
	player->Init();

	//マップ生成
	map = SceneContext::instance().GetClass<Map>();
	
	//フィールド管理クラス作成
	SceneContext::instance().GetClass<FieldManager>()->RegisterDamegableObject(player);

	//エネミー生成クラス作成
	enemyFactory = std::make_shared<EnemyFactory>(ProjectContext::instance().GetClass<IResouceLoadable>()
												, player
												, ProjectContext::instance().GetClass<ISoundManagerable>());

	///ターン管理オブジェクト生成
	turnManager = std::make_shared<TurnManager>(player, enemyList, std::bind(&MainScene::ChangeHierarchy, this));
	turnManager->Init();

	//UI追加
	uiList.push_back(SceneContext::instance().GetClass<_MessageBox>());
	uiList.push_back(std::make_shared<PlayerHp>(player));
	uiList.push_back(std::make_shared<ItemSlot>(SceneContext::instance().GetClass<Inventory>()));
	uiList.push_back(std::make_shared<CurrentFloar>(currentFloar));

	ChangeHierarchy();
}

std::shared_ptr<SceneBase> MainScene::Update()
{
	turnManager->Update();

	//死んだらゲームオーバー画面へ
	if (player->GetCahracterData().hp == 0)
	{
		return std::make_shared<GameOver>();
	}
	//ゴールしたらクリア画面へ
	if (currentFloar == GoalFloar)
	{
		return std::make_shared<GameClear>();
	}

	return shared_from_this();
}

void MainScene::Draw()
{
	//マップ描画
	map->Draw(player);

	//アイテム描画
	SceneContext::instance().GetClass<FieldManager>()->DrawItem();

	//プレイヤー描画
	player->Draw();
	
	//敵描画
	for (auto itr : enemyList)
	{
		itr->Draw();
	}

	//UI描画
	for (auto itr : uiList)
	{
		itr->Draw();
	}
}

void MainScene::EndScene()
{
	//BGM停止
	soundManager->StopBGM();

	//Bindしたものを削除する
	SceneContext::instance().Disable();
}

void MainScene::ChangeHierarchy()
{
	//フェードアウトする
	ProjectContext::instance().GetClass<FadeManager>()->FadeOut();

	//現在の階層を進める
	++currentFloar;

	//ゴールしていたら処理しない
	if (currentFloar != GoalFloar)
	{
		//階段の効果音を鳴らす
		soundManager->PlaySe("stairs");

		//フィールド初期化
		SceneContext::instance().GetClass<FieldManager>()->Init();
		SceneContext::instance().GetClass<FieldManager>()->RegisterDamegableObject(player);
		enemyList.clear();

		//マップ生成
		map->CreateMap();

		//プレイヤースポーン
		player->Spawn();

		//エネミー生成
		for (int i = 0; i < currentFloar * 7; ++i)
		{
			int id = GetRand(static_cast<int>(EnemyId::EnemyNum) - 1) + 1;
			std::shared_ptr<IEnemyActor> enemy = enemyFactory->CreateEnemy(static_cast<EnemyId>(id));

			SceneContext::instance().GetClass<FieldManager>()->RegisterDamegableObject(enemy);
			enemyList.push_back(enemy);
		}

		//アイテム生成
		for (int i = 0; i < 7; ++i)
		{
			std::shared_ptr<FieldItem> item = std::make_shared<FieldPortion>(map, player, ProjectContext::instance().GetClass<IResouceLoadable>()->LoadItemData("./res/ItemData.txt", 0));
			SceneContext::instance().GetClass<FieldManager>()->RegisterItem(item);
		}
	}

	//フェードインする
	ProjectContext::instance().GetClass<FadeManager>()->FadeIn();
}