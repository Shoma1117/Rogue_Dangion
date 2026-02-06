#include "TitleScene.h"
#include "TitleInstaller.h"
#include "ProjectContext.h"
#include "SceneContext.h"
#include "GameCommon.h"
#include "SceneManager.h"
#include "MainScene.h"
#include "FadeManager.h"
#include "SceneContext.h"

void TitleScene::OnScene()
{
	//シーンで使うものをBindする
	TitleInstaller titleInstaller;
	titleInstaller.InstallBindings();

	input = ProjectContext::instance().GetClass<IInputable>();

	ProjectContext::instance().GetClass<FadeManager>()->FadeIn();

	textureManager = SceneContext::instance().GetClass<ITextureManager>();

	titleLogo = textureManager->GetTexture("./res/TitleLogo.png");
}

std::shared_ptr<SceneBase> TitleScene::Update()
{
	if (input->IsPressedThisFrame("decision"))
	{
		return std::make_shared<MainScene>();
	}

	return shared_from_this();
}

void TitleScene::Draw()
{
	//タイトルロゴ描画
	DrawGraph(SCREEN_WIDTH / 2 - titleLogo->GetWidth() / 2, SCREEN_HEIGHT / 2 - titleLogo->GetHeight(), titleLogo->GetHandle(), true);

	//テキスト表示
	DrawStringCenter(SCREEN_WIDTH / 2, static_cast<int>(SCREEN_HEIGHT / 1.5), "Prees Button Z", colorWhite);
}

void TitleScene::EndScene()
{
	ProjectContext::instance().GetClass<FadeManager>()->FadeOut();

	//Bindしたものを削除する
	SceneContext::instance().Disable();
}