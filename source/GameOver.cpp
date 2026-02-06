#include "GameOver.h"
#include "GameCommon.h"
#include "ProjectContext.h"
#include "TitleScene.h"

void GameOver::OnScene()
{
	inputManager = ProjectContext::instance().GetClass<IInputable>();
	soundManager = ProjectContext::instance().GetClass<ISoundManagerable>();

	soundManager->PlaySe("gameOver");
}

std::shared_ptr<SceneBase> GameOver::Update()
{
	//ボタンが押されたらタイトルへ
	if (inputManager->IsPressedThisFrame("decision"))
	{
		return std::make_shared<TitleScene>();
	}

	return shared_from_this();
}

void GameOver::Draw()
{
	DrawStringCenter(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, "Game Over", colorWhite);
}

void GameOver::EndScene()
{

}