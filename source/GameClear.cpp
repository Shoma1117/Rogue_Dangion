#include "GameClear.h"
#include "GameCommon.h"
#include "ProjectContext.h"
#include "TitleScene.h"

void GameClear::OnScene()
{
	inputManager = ProjectContext::instance().GetClass<IInputable>();
	soundManager = ProjectContext::instance().GetClass<ISoundManagerable>();

	soundManager->PlaySe("gameClear");
}

std::shared_ptr<SceneBase> GameClear::Update()
{
	//ボタンが押されたらタイトルへ
	if (inputManager->IsPressedThisFrame("decision"))
	{
		return std::make_shared<TitleScene>();
	}

	return shared_from_this();
}

void GameClear::Draw()
{
	DrawStringCenter(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, "Game Clear!", colorWhite);
}

void GameClear::EndScene()
{

}