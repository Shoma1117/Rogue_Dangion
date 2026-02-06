#include "SceneManager.h"
#include "GameCommon.h"
#include "TitleScene.h"
#include "ProjectContext.h"

SceneManager::SceneManager()
{
	ChangeScene(std::make_shared<TitleScene>());
}

void SceneManager::Update()
{
	std::shared_ptr<SceneBase> scene =  currentScene->Update();

	if (scene != currentScene)
	{
		ChangeScene(scene);
	}
}

void SceneManager::Draw()
{
	currentScene->Draw();
}

void SceneManager::ChangeScene(std::shared_ptr<SceneBase> nextScene)
{
	if (currentScene != nullptr)
	{
		currentScene->EndScene();
	}

	currentScene = nextScene;

	currentScene->OnScene();
}