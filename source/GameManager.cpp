#include <memory>
#include "GameManager.h"

GameManager::GameManager(std::shared_ptr<ISceneManagerable> sceneManager, std::shared_ptr<IInputable> inputManager)
	:sceneManager(sceneManager)
	,inputManager(inputManager)
{

}

void GameManager::Update()
{
	inputManager->Update();

	sceneManager->Update();
}

void GameManager::Draw()
{
	sceneManager->Draw();
}